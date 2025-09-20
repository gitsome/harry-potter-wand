# Harry ⚡ Potter Wand

*A humble Muggle-made artifact enchanted with a touch of Hogwarts flair.* A simple DIY project for Halloween, a 3D printed wand that shows three different colors based on three different gestures.

- **Expelliarmus**: A forward horizontal thrust glows green  
- **Lumus**: Gently wiggle the tip of the wand in a horizontal position, the tip will glow white  
- **Bombarda**: Arm first, by raising the wand straight up, then point down, the tip will shine red

> “The wand chooses the wizard,” but this one also chooses from three very particular motions. Master them, and the colors shall obey. ⚡

![wand-stl-preview](wand-stl-preview.png)

A little shout out to J.K. Rowling for her wonderful books!
[Buy the Harry Potter Hardcover Boxed Set](https://www.amazon.com/Harry-Potter-Hardcover-Boxed-Set/dp/1338864289/ref=sr_1_2?crid=2F6U88WHZ0AVK&dib=eyJ2IjoiMSJ9.jeL5AORfIvbSuiYJ1SgoMKL9b6BLt4DDZUvjUINdeHVW81RND6CfCVodum2sHMNBmDaNmc7UwTW1ltUGEHyM5ixNlvykaHGraSCqFqOwYZAzDQPiuXyQT6c-8vy99hp1-ex_J-7Y8uQ5wk2jHKgT12ZQSJYRSwGsaNd7awUt26L01Nv0-eBhQKI3juSc9xND668D3AqtvGr17VFTAWfOEM-vWz0Ixfcu80CQDcYMndR6AWpc1sJsgJfbqFzL6y0Qg6yj4-DG8gNghaMOgVxus6nwySS76meGlLwa21TxO4c.KROjeb1NHp7X5w4DrqfgBq4uKy2B2hpG0CyWEBFwZZY&dib_tag=se&keywords=harry+potter+book+set&qid=1757711344&sprefix=harry+potter+book+se%2Caps%2C178&sr=8-2)

## Overview

By the authority of the Department of Magical Artifice (…and a generous helping of electronics), a single `common-cathode` LED with four pins can be commanded by a small Arduino-compatible `Xiao Seeed MG24 Sense` controller. This compact familiar comes with a built-in accelerometer and gyro (LSM6DS3), letting your wand “sense” motion like a Seeker’s broom.

The controller bears a USB-C connector (for bewitching it with sketches from the Arduino IDE) as well as two pads to solder a 100mAh 3.7v battery to. The USB-C also charges the battery—when charging, the controller blinks an indicator light like a tiny luminescent pixie. Per the MG24 documentation, it is safe to solder the battery and then plug the controller into your computer to upload code (always consult the docs as any responsible witch or wizard would).

**Component links (provision your satchel accordingly):**
- [Xiao Seeed MG24 Sense Documents](https://wiki.seeedstudio.com/xiao_mg24_getting_started/)
- [Xiao Seeed MG24 Sense Amazon Link](https://www.amazon.com/dp/B0F4BTB2NK?ref=ppx_yo2ov_dt_b_fed_asin_title&th=1)
- [Built in LSM6DS3 Spec Sheet](https://www.digikey.com/htmldatasheets/production/1745170/0/0/1/lsm6ds3-datasheet.html?gclsrc=aw.ds&gad_source=1&gad_campaignid=120565755&gbraid=0AAAAADrbLlh4JpH-z9Lu6vzsqlbZULCx7&gclid=CjwKCAjwiY_GBhBEEiwAFaghvqxYM5pEgdIUWttK8CZz0b3XWWndJU8VT9BXPDqDzYETO-t1k-v41BoCtJkQAvD_BwE)
- [100mAh 3.7v Lithium Ion Battery](https://www.amazon.com/dp/B08TTP2X87?ref=ppx_yo2ov_dt_b_fed_asin_title)
- [Common Cathode RGB LED](https://www.amazon.com/EDGELEC-Tri-Color-Multicolor-Diffused-Resistors/dp/B077XGF3YR/ref=sr_1_1?crid=2ZDU05XW8PVCF&dib=eyJ2IjoiMSJ9.BU4S0jVgvYFMaG3YX-8kv78pe-gPFs_oe295-m2W0YIHfmepxLUfHpJXBx40e9nvr6-m0VJvR6Qy8YpKg4yyDtskRKItB1GTtbVboT0ZYXkMZuRKOz9NGV4eGouxQEDUUYC6YU1saPMtxaArcJbaNOxhTfpuuVZ4XjjJqF4fra5lEovIOcMsYdbgjNcJN4yWEtILgkCZSXHOxpoeuyoZUxUcKFrJZjjnELqHVAe1M-tPhmRDQizmk5MIacooZyhh8f4QT3mmkAK2n4JmCQMDK5aj4pWpP3xDxHFjugzo4ew.2FkJNd3GYEas7u2zfNZ52AzZ3TN-KgXe2ADO9EkgDNs&dib_tag=se&keywords=common+cathode+rgb+led&qid=1757707908&s=electronics&sprefix=common+cathode+rgb+le%2Celectronics%2C144&sr=1-1-catcorr)
- [Resistors Kit](https://www.amazon.com/BOJACK-Values-Resistor-Resistors-Assortment/dp/B08FD1XVL6/ref=pd_bxgy_d_sccl_2/146-2778241-3126608?pd_rd_w=UHdwQ&content-id=amzn1.sym.de9a1315-b9df-4c24-863c-7afcb2e4cc0a&pf_rd_p=de9a1315-b9df-4c24-863c-7afcb2e4cc0a&pf_rd_r=PX1S139K22WPPWFMC4CY&pd_rd_wg=aOoKN&pd_rd_r=8c8204fc-c5f6-4b0f-a452-2e42f4e0a0ef&pd_rd_i=B08FD1XVL6&th=1)

**Other required materials (from the Hogwarts Workshop):**
- 3D Printer ( we used Bambu P1P ), with a minimum 250x250 print bed size  
- Somewhat translucent colored PLA ( we used white )  
- Super Glue  
- Soldering iron / solder / flux  
- Heat shrink tubing or electrical tape  
- Wire cutters/strippers  
- At least 40 inches of 28-ish gauge insulated copper wire

> *Ministry Advisory:* Muggle tools can be fickle. Wear eye protection, beware hot ends and soldering irons, and never cross the streams of your LED leads.

## Wiring Diagrams

The [Fritzing file](harry-potter-wand.fzz) is included in the repo. First is the breadboard to visualize the different components:

![Breadboard](breadboard.png)

Next is the schematic:

![schematic](schematic.png)

# Instructions

## 3D Printing

- Take the [wand-3d-print.stl](wand-3d-print.stl) file and open it in your slicer of choice  
- Position it so it fits completely on the print bed ( diagonal on the Bambu P1P )  
- Position it so the face with the edges faces down on the bed  
- Turn on supports ( it might print without supports but I haven't tried it )  
- Print it twice for both halves  

> *Charmcraft tip:* A finely tuned first layer is the difference between a wand fit for the Great Hall and one fit for the bin.

## Software and Code

- Download the [Arduino IDE](https://www.arduino.cc/en/software/)  
- Follow the [Seeed Mg24 Sense instructions](https://wiki.seeedstudio.com/xiao_mg24_getting_started/) to get the right packages and boards installed for the Arduino IDE ( search for "Software Preparation " )  
- Install the [LSM6DS3 Arduino library from Seeed](https://wiki.seeedstudio.com/xiao_mg24_sense_built_in_sensor/)  
- Restart the Arduino IDE  
- Connect the MG24 controller via USB-C to your computer  
- Create a new project and select the MG24 board and port  

![board selection](arduino-board-selection.png)

- Copy the code from [wand-arduino.ino](wand-arduino.ino) into the Arduino IDE  
- Click upload  
- You can wave the chip around and monitor the Serial output to see it working ( with out leds )

> *Incantation rehearsal:* Practice the motions with the bare board first. When your serial monitor sings, you’ll know the spell has taken.

## Electronics

### 🔋 Battery

- Cut off the battery terminal connector from the end of the battery wires  
- Strip the wires from both the positive and negative wires  
- Solder the red to the positive pad and the black to the negative pad on the bottom of the MG24 chip  
- You can test if it is connected by plugging in the USB-C cord, the MG24 will have a blinking light if the battery is detected and charging

> *Healer’s note:* Keep polarity proper. Reverse it and even Madam Pomfrey can’t fix your MG24.

### LED Wiring

You will need to run four wires from the MG24 from the base of the controller up to the tip of the 3D-printed wand.

One of the wires will go from ground of the MG24 to the common-cathode pin of the LED ( usually the longest pin on the LED is the common cathode ).

You will then need to wire each color with the appropriate resistor along the path. Note, the resistors can be thick, so you'll want to stagger them up the path of the wand so they aren't grouped right next to each other. Each wire needs should be about 13 inches in length, you can cut the excess off later.

#### 🔴 Red Wire

- Check the specs of your LED to determine which pin is for RED  
- Find pin 6 on the MG24 controller [use the pin out diagram here](https://wiki.seeedstudio.com/xiao_mg24_getting_started/)  
- Solder the wire for the red LED to pin 6 on the controller  
- Put the controller in the slot within the 3D print and cut the wire about 1.5 inches passed the  rings in the middle of the wand.  
- Solder a 200-220ohm resistor to the wire  
- Solder the rest of the wire you cut off back onto the other side of the resistor  
- Cut the wire to length so it connects with the LED while the LED is at the tip of the wand  
- Solder the red wire to the red pin of the LED  
- Wrap heat shrink or electrical tape to keep the LED leads from touching

> *Fire-tinged glamour:* This channel powers the crimson of **Bombarda**—handle with care.

#### 🔵 Blue Wire

- Repeat the steps from the RED wire but use a 100ohm resistor

> *Oceanic aura:* This path will help your wand keep its cool under pressure.

#### 🟢 Green Wire

- Repeat the steps from the RED wire and like the Blue wire, ALSO use a 100ohm resistor

> *Emerald charm:* The hue of **Expelliarmus**—a proper duelist’s glow.

Once the electronics are wired up, you can loosely tap the components in place within the wand and plug in a USB-C cord and test to make sure the three gestures work and the battery still charges.

## Assembly

- Position all the components in one-half of the wand. Ensure the USB-C port on the MG24 controller fits well in slot at the bottom of the wand, this will be how your charge or tweak the code  
- The position the battery and wires in the rest of the wand and ensure the LED is as close to the tip of the wand as possible  
- Consider using a little super glue on the wires just before the LED to keep the LED near the tip of the wand  
- Set the top half of the wand on top and wrap it with scotch tape in a few place to hold it together  
- Test a lot now to make sure everything fits and the wand is working reliably  
- Then begin to use super glue around the edges bit by bit  
- Take off the tape and add more super glue  
- That's it!!!

![wand_assembly](wand_assembly.jpeg)

You can still update the code and charge the battery from the bottom, but you should have a sturdy wand ready for Halloween! Enjoy and provide feedback and let me know if you need any help!

> When all is set and the glue has cured, give it a confident swish and flick. If it sparkles as commanded—well done, witch or wizard. If not, consult the schematics, whisper a few kind words to your wires, and try again. Mischief managed. 🪄
