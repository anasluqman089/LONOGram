# LONOGram
_Hello everyone!_

LonoGram is a custom wigglegram camera that uses 4x ESP32 S3 Wroom-1u RF module and 4x OV5640 camera.

## Power
LonoGram have an inbuilt battery management. t uses BQ24075RGT for battery charging and MAX17048G for battery monitoring. TPS63061 is use to step down 5V to 3.3V. There are 4x 4x AP2127K-2.8 which provide 2v8 each for one camera and 2x AP7361C-15E which provide 1v5 for two camera each.

## Microcontroller
There are 4x ESP32 S3 Wroom-1u module each controlling 1 camera. All the camera is conneced by UART and SPI. UART is for uploading the code while the high speed SPI is for communicating and etc. Some also control the LED, button and etc.

## Camera
There are 4x fpc connector which will be connected to an OV5640 camera (the bare one, not the module). It will be controlled by one mcu each.

## Peripherals
There are a SD card writer, 4x header pin for the OLED connection, 1x adressable LED and 2x button.

Button 1 - Take the 4 photos

Button 2 - Turned on/off Flash

OLED screen - Show battery perecentage, whether are flash on or off and show if the SD cardreader is okay or error.