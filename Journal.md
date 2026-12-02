---
title: "LonoGram"
github: ""
description: "LonoGram is a custom wigglegram camera made using 4x ESP32 S3 Wroom-1u module. It uses 4x OV5640 camera. It have an usb-c connector and a micro sd card. It have two button (one for for capturing and one to turn on flash), an adressable led and a led indicator if charging. It has flsh and a oled screen. When captured it will turned the 4 image to a .gif"
created_at: "2026-11-28"
total_time: "9h"
---

# November 28, 2026: Entry 1 - Designing the Schematics

Hello everyone!

![](https://fabricate.hackclub-assets.com/38a76bf2c6886af393ad013529df5b896b366196504a6ced884fe9ab9c1c6c1d/image-png/image.png)

Today I have designed the schematic for the wigglegram

1. Power
![](https://fabricate.hackclub-assets.com/12170c1faf396b3c8e4a72571d164719750c6820afc405ec8f6ee077aef83f2c/image-png/image.png)
The power area contained the usb-c connector, battery charging and monitoring and LDO. It uses BQ24075RGT for battery charging and MAX17048G_T10 for battery monitoring. The TPS63061 is the main LDO for 5v to 3v3. There is also 4x AP2127K-2.8 which provide 2v8 each for one camera and 2x AP7361C-15E which provide 1v5 for two camera

2. MCU
![](https://fabricate.hackclub-assets.com/48345096854cb9838dd0b66751bfe69af77ad585117cedccbda03990db0b3a30/image-png/image.png)
There are 4x ESP32 S3 Wroom-1u module each controlling 1 camera. All the camera is conneced by UART and SPI. UART is for uploading the code while high speed SPI is for communicating and etc.

3. Camera
![](https://fabricate.hackclub-assets.com/0a8e26e77edf8b6439c8132c9f4c8513029c672293bb854fe44a7072a31fe58f/image-png/image.png)
There are 4x fpc connector which will be connected to an OV5640 camera (the bare one, not the module). It will be controlled buy one mcu each.

4. Perpherals
![](https://fabricate.hackclub-assets.com/f9e1cd2a280613b61ee51dca1378586a9854b535e05736dad271db7b291d6e6b/image-png/image.png)
There is an MicroSD card reader and writer, 4x header pin connecting to the oled screen. 1x adressable LED and 2x button. There is also a flash function

**Total time spent: 3h**

# November 29, 2026: Entry 2 - Routed the PCB

_Hello everyone!_

![](https://fabricate.hackclub-assets.com/c50a367c52d48967c1660549dda4780fc9185ba100a27dbbb861aaf186a916a6/image-png/image.png)
I have finished with the PCB. There is actually 3 design and this is the third. The first desing is teribble and so ugly. The space on the bottom of the PCB is for the Li-Po battery.

**First Layer**
![](https://fabricate.hackclub-assets.com/f26a01642db0cc3c2b1e38fb0e2c8a0cdfe4e0cc7c0a221683a95f053d7c5d2d/image-png/image.png)
The first is mostly where all the parts are and the signal trace. There is also a GND plane.

**Second Layer**
![](https://fabricate.hackclub-assets.com/fc56ba304d07e1d5734a91708c03409a6aebc9cb21b9bf381765e130b4a4d941/image-png/image.png)
The second layer is where the ground plane are.

**Third Layer**
![](https://fabricate.hackclub-assets.com/2532e6841b3e586f2e76fbdac71aa221fae511958b082453e2fd7f5a37f7f285/image-png/image.png)
The third layer is where the 5V and 3V3 plane are. The 5V plane is on the Power area. There is also two trace, the thin one is for VCC while the thick one is for BAT+

**Fourth Layer**
![](https://fabricate.hackclub-assets.com/23f8a6da2ef035ee9b750567c3c7f507cbed907d0931a78b9d62539300d8fcd8/image-png/image.png)
The Fourth layer is where capcitor for the 1V5 and 2V8 are and there is alos the charging led indicator, an adresabble led and two button. There is also GND plane on the upper side and 3v3 plane

That is all for me today, if you have any feedback plese pm me in slack _anasluqman089_

**Total time spent: 5h**

# November 30, 2026: Entry 3 - Done with the case

_Hello everyone!_

![](https://fabricate.hackclub-assets.com/ef9dd60b65681174d0173ec7570101baf7eb302a3cb6388fb1c8b82afd258ecf/image-png/image.png)

I have finished with the camera case! As you can see from the picture it have 4 rectangular hole and 1 circular hole. The rectangular hole is for the camera whila the circular is for a high brightness led.

![](https://fabricate.hackclub-assets.com/e4fb4b4af71564addea4597bb2c9f3dc4c8c4713f8a8cbca83cebf5f605682ff/image-png/image.png)

The back have a hole for the oled screen and 2 buttons.

I want to make it from PETG filament. Also I want the camera have two modes, one will be taking a single picture while the second will take 4 picture and turned it into a .gif

**Total time spent: 1h**
