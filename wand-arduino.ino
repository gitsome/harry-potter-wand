/*
  XIAO MG24 Sense Wand – NeoPixel Edition
  Gestures → Animations:
    TWIST  -> Sparkle (random twinkles)
    SLASH  -> Comet chase (bounces)
    THRUST -> Breathing pulse (all pixels)

  Libraries:
    - LSM6DS3 (Seeed / SparkFun)
    - Adafruit_NeoPixel

  Wiring tips:
    - Add 330–470Ω on DIN, big cap across strip power, common GND.
*/

#include <Arduino.h>
#include <Wire.h>
#include <LSM6DS3.h>
#include <Adafruit_NeoPixel.h>
#include <math.h>

#define SERIAL_BAUD 9600

// IMU I2C address can be 0x6A or 0x6B depending on SA0 pin / board.
LSM6DS3 imu(I2C_MODE, 0x6A);

// Sampling
const float TARGET_HZ = 200.0f;          // works well between 100–200 Hz
const uint32_t LOOP_US = (uint32_t)(1e6 / TARGET_HZ);

// Filters
const float G_LPF_TAU_S = 0.6f;          // gravity low-pass time constant (~0.4–1.0 s is typical)
const float TWO_PI_F = 6.28318530718f;
const float PI_F = 3.14159265359f;
const float RAD2DEG = 57.2957795131f;

// Thresholds (start conservative; tune on real hardware)
// Thrust
float THRUST_MIN_MPS2 = 7.0f;            // ~0.5 g linear accel along +X
uint32_t GESTURE_COOLDOWN_MS = 2000;

// Slash (vertical -> horizontal)
float SLASH_START_DEG     = 20.0f;       // consider “vertical” if angle_to_gravity < 25°
float SLASH_END_DEG       = 48.0f;       // consider “horizontal-ish” if > 65°
float SLASH_MIN_RATE_DPS  = 50.0f;      // speed requirement
uint32_t SLASH_MAX_WINDOW_MS = 1500;
uint32_t SLASH_REFRACT_MS = 400;

// ===================== STATE =====================
struct IMUState {
  // Raw (accel in g, gyro in dps)
  float ax_g, ay_g, az_g;
  float gx_dps, gy_dps, gz_dps;

  // Calibrated (gyro biases removed)
  float gx_c_dps, gy_c_dps, gz_c_dps;

  // Gravity estimate in g (LPF) and dynamic accel in m/s^2
  float gX_g, gY_g, gZ_g;
  float linAx_mps2, linAy_mps2, linAz_mps2;

  // Time
  uint32_t lastMicros;
} S;

// Gyro biases (determined at startup)
float gbx_dps = 0, gby_dps = 0, gbz_dps = 0;

// Gesture states
bool thrustLatched = false;
uint32_t lastGestureMs = 0;




// Jiggle (wand flat + small, lively shakes)
float JIGGLE_FLAT_MIN_DEG     = 80.0f;   // flat ≈ 90°, allow some tilt
float JIGGLE_FLAT_MAX_DEG     = 120.0f;

float JIGGLE_ACC_MIN_MPS2     = 1.0f;    // ignore micro-vibrations (deadband)
float JIGGLE_ENERGY_DECAY_HZ  = 1.8f;    // energy leaks away at ~e^(-1.8 t)
float JIGGLE_ENERGY_GAIN      = 15.0f;   // accel→energy gain (scaling)
float JIGGLE_GYRO_GAIN        = 0.08f;   // small boost from rotation

float JIGGLE_TRIGGER_EN       = 35.0f;   // fire when energy exceeds this
float JIGGLE_TRIGGER_LOW      = 3.0f;
float JIGGLE_TRIGGER_MED      = 25.0f;

float JIGGLE_GYRO_MIN_DPS = 40.0f; 

float jiggleEnergy = 0.0f;
bool  jiggleActive = false;
uint32_t lastJiggleMs = 0;





bool slashArmed = false;
uint32_t slashArmedStartMs = 0;
float prevAngleToGrav_deg = 0.0f;
uint32_t slashLastMs = 0;

const int bluePin  = 5;
const int greenPin = 4;
const int redPin  = 6;
uint32_t showColorStartMs = 0;

// Set to true if you have a common anode LED
bool commonAnode = false;

// Core function to set color
void setColor(int red, int green, int blue) {
  if (commonAnode) {
    red   = 255 - red;
    green = 255 - green;
    blue  = 255 - blue;
  }
  analogWrite(redPin, red);
  analogWrite(greenPin, green);
  analogWrite(bluePin, blue);
}

// Helper functions for specific colors
void setRed(uint32_t nowMs) {
  setColor(255, 0, 0);
  showColorStartMs = nowMs;
}

void setGreen(uint32_t nowMs) {
  setColor(0, 255, 0);
  showColorStartMs = nowMs;
}

void setBlue(uint32_t nowMs) {
  setColor(0, 0, 255);
  showColorStartMs = nowMs;
}

void setWhite(uint32_t nowMs) {
  setColor(255, 255, 255);
  showColorStartMs = nowMs;
}

void setBlueLow(uint32_t nowMs) {
  setColor(50, 50, 50);
}

void setBlueMed(uint32_t nowMs) {
  setColor(100, 100, 100);
}

void setWhiteness(int whiteness) {
  setColor(whiteness, whiteness, whiteness);
}

void setOff() {
  setColor(0, 0, 0);
}


//=========================== LIGHTING ===========================

static inline float clampf(float x, float a, float b) {
  return x < a ? a : (x > b ? b : x);
}

static inline float g_to_mps2(float g) {
  return g * 9.80665f;
}

// ====================== GYRO

// Axis mapping: if your physical orientation differs, adjust here.
static inline void mapAxes(float ax_in, float ay_in, float az_in,
                           float gx_in, float gy_in, float gz_in,
                           float& ax_out, float& ay_out, float& az_out,
                           float& gx_out, float& gy_out, float& gz_out) {
  // Default: identity mapping
  ax_out = ax_in; ay_out = ay_in; az_out = az_in;
  gx_out = gx_in; gy_out = gy_in; gz_out = gz_in;

  // Example remap (commented): if your board's +X is actually library's +Y:
  // ax_out = ay_in; ay_out = -ax_in; az_out = az_in;
  // gx_out = gy_in; gy_out = -gx_in; gz_out = gz_in;
}

void calibrateGyro(uint16_t samples = 400, uint16_t delayMs = 3) {
  Serial.println(F("Hold still: calibrating gyro..."));
  float sx=0, sy=0, sz=0;
  for (uint16_t i=0; i<samples; ++i) {
    sx += imu.readFloatGyroX();
    sy += imu.readFloatGyroY();
    sz += imu.readFloatGyroZ();
    delay(delayMs);
  }
  gbx_dps = sx / samples;
  gby_dps = sy / samples;
  gbz_dps = sz / samples;
  Serial.print(F("Gyro biases (dps): "));
  Serial.print(gbx_dps, 3); Serial.print(F(", "));
  Serial.print(gby_dps, 3); Serial.print(F(", "));
  Serial.println(gbz_dps, 3);
}

void readIMU(IMUState& s, float dt) {
  // Raw from library (accel in g, gyro in dps)
  float ax = imu.readFloatAccelX();
  float ay = imu.readFloatAccelY();
  float az = imu.readFloatAccelZ();
  float gx = imu.readFloatGyroX();
  float gy = imu.readFloatGyroY();
  float gz = imu.readFloatGyroZ();

  // Optional axis remap
  mapAxes(ax, ay, az, gx, gy, gz, s.ax_g, s.ay_g, s.az_g, s.gx_dps, s.gy_dps, s.gz_dps);

  // Remove gyro bias
  s.gx_c_dps = s.gx_dps - gbx_dps;
  s.gy_c_dps = s.gy_dps - gby_dps;
  s.gz_c_dps = s.gz_dps - gbz_dps;

  // Gravity LPF (exponential smoothing by time constant)
  float alpha = expf(-dt / G_LPF_TAU_S);
  s.gX_g = alpha * s.gX_g + (1.0f - alpha) * s.ax_g;
  s.gY_g = alpha * s.gY_g + (1.0f - alpha) * s.ay_g;
  s.gZ_g = alpha * s.gZ_g + (1.0f - alpha) * s.az_g;

  // Linear (dynamic) acceleration (in m/s^2)
  s.linAx_mps2 = g_to_mps2(s.ax_g - s.gX_g);
  s.linAy_mps2 = g_to_mps2(s.ay_g - s.gY_g);
  s.linAz_mps2 = g_to_mps2(s.az_g - s.gZ_g);
}

// ===================== GESTURE DETECTORS =====================

float scaled_whiteness = 0.0f;
int jiggle_int = 0;

void updateJiggle(const IMUState& s, uint32_t nowMs, float dt) {
  // Respect a short jiggle refractory so one burst doesn't instantly re-trigger
  // if ((nowMs - lastGestureMs) < JIGGLE_REFRACT_MS) return;

  if (slashArmed) {

    jiggleEnergy = 0;

  } else {

    // Angle between wand +X and gravity; 0°=vertical, 90°=flat
    float gmag = sqrtf(s.gX_g*s.gX_g + s.gY_g*s.gY_g + s.gZ_g*s.gZ_g);
    if (gmag < 0.1f) return; // crazy motion; skip this sample

    float cosTheta  = clampf(-s.gX_g / gmag, -1.0f, 1.0f);
    float angle_deg = acosf(cosTheta) * RAD2DEG;
    bool  isFlat    = (angle_deg > JIGGLE_FLAT_MIN_DEG && angle_deg < JIGGLE_FLAT_MAX_DEG);

    // Exponential decay of accumulated energy
    float decay = expf(-JIGGLE_ENERGY_DECAY_HZ * dt);
    jiggleEnergy *= decay;

    if (isFlat) {
      // Lateral shaking: since the IMU sits at the grip end, jiggles show up primarily on Y/Z.
      float lateral_mps2 = sqrtf(s.linAy_mps2*s.linAy_mps2 + s.linAz_mps2*s.linAz_mps2);

      // Deadband to ignore tiny noise, then accumulate energy
      float sample = 0.0f;
      if (lateral_mps2 > JIGGLE_ACC_MIN_MPS2) {
        sample += (lateral_mps2 - JIGGLE_ACC_MIN_MPS2);
      }

      // Small contribution from rotation helps detect tiny circular jiggles
      float gyroNormDps = sqrtf(s.gx_c_dps*s.gx_c_dps +
                            s.gy_c_dps*s.gy_c_dps +
                            s.gz_c_dps*s.gz_c_dps);

      if (gyroNormDps > JIGGLE_GYRO_MIN_DPS) {
        // Only count the part above the threshold
        sample += JIGGLE_GYRO_GAIN * (gyroNormDps - JIGGLE_GYRO_MIN_DPS);
      }
      // Integrate into "energy"
      jiggleEnergy += sample * dt * JIGGLE_ENERGY_GAIN;
    
    // extra decay if not flat
    } else {
      jiggleEnergy *= (decay * decay);
    }
  } 

  // Trigger!
  if (jiggleEnergy >= JIGGLE_TRIGGER_LOW) {

    scaled_whiteness = (jiggleEnergy / JIGGLE_TRIGGER_EN) * 255.0f;
    if (scaled_whiteness < 0)   scaled_whiteness = 0;
    if (scaled_whiteness > 255) scaled_whiteness = 255;
    jiggle_int = (int)lroundf(scaled_whiteness);

    setWhiteness(jiggle_int);
  } else {
    setOff();
  }
}

// 1) Forward thrust: large +X linear acceleration impulse
void updateThrust(const IMUState& s, uint32_t nowMs) {

  if (slashArmed) return;

  if (s.linAx_mps2 > THRUST_MIN_MPS2) {
    // Optional: also require that |gyro| isn't huge to avoid false positives from swings
    float gyroNorm = fabsf(s.gx_c_dps) + fabsf(s.gy_c_dps) + fabsf(s.gz_c_dps);
    if (gyroNorm < 300.0f) { // permissive
      lastGestureMs = nowMs;
      jiggleActive = false;
      Serial.println(F("EXPELLIARMUS"));
      setGreen(nowMs);
    }
  }
}

// 3) Slash: wand X-axis goes from vertical -> horizontal quickly
// We use angle between wand +X and gravity: angle = acos( -gX / |g| ), in degrees.
// vertical ≈ 0°, horizontal ≈ 90°.
void updateSlash(IMUState& s, uint32_t nowMs, float dt) {
  // Gravity magnitude and angle to gravity
  float gmag = sqrtf(s.gX_g*s.gX_g + s.gY_g*s.gY_g + s.gZ_g*s.gZ_g);
  if (gmag < 0.1f) return; // avoid divide by small during crazy motion

  float cosTheta = clampf(-s.gX_g / gmag, -1.0f, 1.0f);
  float angle_deg = acosf(cosTheta) * RAD2DEG;

  // Angular rate estimate from previous sample
  float rate_dps = (angle_deg - prevAngleToGrav_deg) / dt;
  prevAngleToGrav_deg = angle_deg;

  // Arm when near-vertical
  if (!slashArmed) {
    if (angle_deg < SLASH_START_DEG) {
      slashArmed = true;
      jiggleActive = false;
      slashArmedStartMs = nowMs;
      Serial.println("slash armed");
    }
  } else {
    // Look for fast transition to horizontal
    bool speedOK = fabsf(rate_dps) > SLASH_MIN_RATE_DPS;
    bool endOK = angle_deg > SLASH_END_DEG;
    bool inTime = (nowMs - slashArmedStartMs) < SLASH_MAX_WINDOW_MS;

    Serial.println(F("angle_deg"));
    Serial.println(angle_deg);
    Serial.println(F("endOk"));
    Serial.println(endOK);

    if (speedOK && endOK && inTime) {
      Serial.println(F("BOMBATOS!!!"));
      slashArmed = false;
      lastGestureMs = nowMs;
      // fireball();
      setRed(nowMs);
    }

    // Timeout or reversed movement -> disarm
    if (!inTime && !endOK) {
      slashArmed = false;
    }
  }
}

// ===================== ARDUINO =====================

void setup() {
  Serial.begin(SERIAL_BAUD);
  while (!Serial) { ; }

  if (imu.begin() != 0) {
    Serial.println(F("IMU init failed. Check wiring/address."));
    while (1) delay(1000);
  }
  Serial.println(F("LSM6DS3 ready."));

  // Optionally configure ODR/ranges (SparkFun lib exposes settings in some versions)
  // Default ODR ~104 Hz; higher ODR improves circle detection.
  // This sketch paces itself to TARGET_HZ regardless.

  calibrateGyro();

  // Init gravity estimate with current accel reading (assumes still)
  S.gX_g = imu.readFloatAccelX();
  S.gY_g = imu.readFloatAccelY();
  S.gZ_g = imu.readFloatAccelZ();

  S.lastMicros = micros();

  randomSeed(micros()); // for sparkling randomness

  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
}

void loop() {
  // Pace the loop
  static uint32_t nextTick = micros();
  uint32_t now = micros();
  if ((int32_t)(now - nextTick) < 0) return; // wait until tick
  nextTick += LOOP_US;

  // dt (seconds)
  uint32_t current = micros();
  float dt = (current - S.lastMicros) / 1e6f;
  if (dt <= 0) dt = 1.0f / TARGET_HZ;
  S.lastMicros = current;

  // Read & preprocess
  readIMU(S, dt);

  // Run detectors
  uint32_t nowMs = millis();

  if (nowMs - showColorStartMs < 1500) {
    return;
  }
  setOff();

  if (nowMs - lastGestureMs < GESTURE_COOLDOWN_MS) {
    slashArmed = false;
    return;
  }

  updateJiggle(S, nowMs, dt);
  updateSlash(S, nowMs, dt);
  updateThrust(S, nowMs);
}


