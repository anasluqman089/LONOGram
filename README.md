# LONOGram
_Hello everyone!_

<img width="683" height="488" alt="image" src="https://github.com/user-attachments/assets/fb5049ed-2dc9-4df9-9214-7af88ade0756" />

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

## CAD

https://cad.onshape.com/documents/fed1358b8b056f82d4b21579/w/3a78db7bc155e531446ca772/e/7459b35e35b0f799b0880876?renderMode=0&uiState=6b1118bf431e12604a397f37

## Bill of Materials

| Parts Name | Quantity | Market Price (USD) | Link to Buy |
| :--- | :---: | :---: | :--- |
| 4-Layer PCB + Non-Framework Top Stencil (JLCPCB) | 1 | $38.52 | [JLCPCB Online Quote](https://jlcpcb.com) |
| 3D Printed Camera Enclosure (PETG) | 1 | $7.00 | - |
| ESP32-S3-WROOM-1U-N16R8 Module | 4 | $14.80 | [AliExpress Search](https://aliexpress.com) |
| OV5640 24-Pin 5MP Camera Module (Fixed-Focus) | 4 | $16.00 | [AliExpress Search](https://aliexpress.com) |
| 1.3-inch I2C OLED Display (128x64, SH1106, 4-Pin) | 1 | $2.80 | [AliExpress Search](https://aliexpress.com) |
| 3.7V 1S LiPo Pouch Battery (1000–1500mAh, JST-PH 2.0mm) | 1 | $4.20 | [AliExpress Search](https://aliexpress.com) |
| BQ24075RGTR LiPo Charger IC (VQFN-16) | 1 | $1.85 | [AliExpress Search](https://aliexpress.com) |
| TPS63061DSCR 3.3V Buck-Boost Converter (WSON-10) | 1 | $1.90 | [AliExpress Search](https://aliexpress.com) |
| MAX17048G+T10 LiPo Fuel Gauge IC (TDFN-8) | 1 | $1.65 | [AliExpress Search](https://aliexpress.com) |
| AP2127K-2.8TRG1 2.8V LDO Regulator (SOT-23-5) | 4 | $0.60 | [AliExpress Search](https://aliexpress.com) |
| AP7361C-15E-13 1.5V LDO Regulator (SOT-223-3) | 2 | $0.80 | [AliExpress Search](https://aliexpress.com) |
| USBLC6-2SC6 USB ESD Protection IC (SOT-23-6) | 1 | $0.30 | [AliExpress Search](https://aliexpress.com) |
| AO3400A N-Channel MOSFET (SOT-23) | 1 | $0.15 | [AliExpress Search](https://aliexpress.com) |
| 1µH Shielded Power Inductor (4x4mm, SWPA4020S1R0NT) | 1 | $0.45 | [AliExpress Search](https://aliexpress.com) |
| 24-Pin 0.5mm FPC Bottom-Contact Connector (Flip-Lock) | 4 | $0.80 | [AliExpress Search](https://aliexpress.com) |
| Hirose DM3AT-SF-PEJM5 MicroSD Card Slot | 1 | $0.95 | [AliExpress Search](https://aliexpress.com) |
| USB-C 16-Pin SMD Receptacle (TYPE-C-31-M-12) | 1 | $0.35 | [AliExpress Search](https://aliexpress.com) |
| JST-PH 2.0mm 2-Pin Right-Angle SMD Socket | 1 | $0.25 | [AliExpress Search](https://aliexpress.com) |
| WS2812B Addressable RGB LED (5050) | 1 | $0.20 | [AliExpress Search](https://aliexpress.com) |
| Red SMD Indicator LED (0805) | 1 | $0.10 | [AliExpress Search](https://aliexpress.com) |
| 5mm Super-Bright White LED (Water-Clear, 20mA) | 1 | $0.15 | [AliExpress Search](https://aliexpress.com) |
| B3U-1000P Mini SMD Tactile Switch (3x2.5mm) | 8 | $0.80 | [AliExpress Search](https://aliexpress.com) |
| SKQGABE010 SMD Tactile Switch with Stem (5.2x5.2mm) | 2 | $0.40 | [AliExpress Search](https://aliexpress.com) |
| PCM12SMTR SPDT Side-Actuated SMD Slide Switch | 1 | $0.35 | [AliExpress Search](https://aliexpress.com) |
| 100nF 16V/50V X7R Capacitor (0603) | 10 | $0.25 | [AliExpress Search](https://aliexpress.com) |
| 1µF 16V X5R Capacitor (0603) | 17 | $0.35 | [AliExpress Search](https://aliexpress.com) |
| 4.7µF 10V X5R Capacitor (0603) | 2 | $0.20 | [AliExpress Search](https://aliexpress.com) |
| 10µF 16V X5R Capacitor (0805) | 6 | $0.30 | [AliExpress Search](https://aliexpress.com) |
| 1µF 25V X7R Capacitor (0805) | 8 | $0.30 | [AliExpress Search](https://aliexpress.com) |
| 100nF 50V X7R Capacitor (0805) | 8 | $0.25 | [AliExpress Search](https://aliexpress.com) |
| 22µF 10V X5R Capacitor (0805) | 2 | $0.25 | [AliExpress Search](https://aliexpress.com) |
| 5.1kΩ 1% Resistor (0603) | 2 | $0.10 | [AliExpress Search](https://aliexpress.com) |
| 22Ω 1% Resistor (0603) | 2 | $0.10 | [AliExpress Search](https://aliexpress.com) |
| 10kΩ 1% Resistor (0603) | 16 | $0.20 | [AliExpress Search](https://aliexpress.com) |
| 1.1kΩ 1% Resistor (0603) | 1 | $0.10 | [AliExpress Search](https://aliexpress.com) |
| 1.8kΩ 1% Resistor (0603) | 1 | $0.10 | [AliExpress Search](https://aliexpress.com) |
| 1kΩ 1% Resistor (0603) | 5 | $0.15 | [AliExpress Search](https://aliexpress.com) |
| 4.7kΩ 1% Resistor (0603) | 8 | $0.15 | [AliExpress Search](https://aliexpress.com) |
| 100kΩ 1% Resistor (0603) | 1 | $0.10 | [AliExpress Search](https://aliexpress.com) |
| 33Ω 1% Resistor (0805) | 1 | $0.10 | [AliExpress Search](https://aliexpress.com) |
| 32GB MicroSD Card (Class 10 / UHS-I) | 1 | $4.20 | [AliExpress Search](https://aliexpress.com) |
| M2 Screws & Brass Heat-Set Inserts Kit | 1 | $1.50 | [AliExpress Search](https://aliexpress.com) |

**Estimated Total Cost:** **~$104.07**

## Assembly

1. For PCB assembly, you have two choices

    1. **PCB Assembly services**
        You can PCBA services like JLCPCB. For the BOM and CPL please use the one that is given on Production/PCB Assembly. I do **not really recommend** it due to the cost (estimated ~$200) but to reduce cost you can assembled the PCB on the top side because I make the bottom side to be easy to hand soldered.

    2. **Use Hotplate**
        You can buy the PCB and the stencil and use the schematics as a guide. I **really recommend** this because the price will be below ~$110 so you can save ~$90.

2. Firmware Flashing Guide (`U1`, `U4`, `U6`, `U7`)

Because **U4**, **U6**, and **U7** do not have USB connectors and share a UART bus with **U1**, you can program all three slave modules directly through **U1** using your regular USB-C cable (`J1`) and the onboard `Boot`/`Reset` buttons (`SW3`–`SW8`).

    ---

    ### Arduino IDE Settings (Apply to All 4 Modules)
    * **Board:** `ESP32S3 Dev Module`
    * **PSRAM:** `OPI PSRAM` *(Required for OV5640 frame buffers)*
    * **USB CDC On Boot:** `Enabled`
    * **Upload Speed:** `115200`

    ---

    1. Upload the UART Bridge Sketch to `U1`
        1. Connect your PC to the camera's USB-C port (`J1`) and turn **`SW15` (Power Switch)** **ON**.
        2. If `U1` does not immediately appear as a COM port, hold **`SW2` (`U1` Boot)**, tap **`SW1` (`U1` Reset)**, and release **`SW2`**.
        3. Upload this temporary passthrough sketch onto **`U1`**:

        ```cpp
        #include <Arduino.h>

        #define SLAVE_TX_PIN 43
        #define SLAVE_RX_PIN 44

        void setup() {
        Serial.begin(115200);
        Serial1.begin(115200, SERIAL_8N1, SLAVE_RX_PIN, SLAVE_TX_PIN);
        }

        void loop() {
        while (Serial.available()) {
            Serial1.write(Serial.read());
        }
        while (Serial1.available()) {
            Serial.write(Serial1.read());
        }
        }
        ```

    ---

    2. Flash Each Slave Module One at a Time
    > **Important:** Put only **one** slave chip into Download Mode at a time so the other two stay idle on the shared UART bus.

        | Target Chip | `SLAVE_ID` in `lonogram_slave.ino` | Enter Download Mode | Upload & Finish |
        | :--- | :---: | :--- | :--- |
        | **`U4`** *(Buttons + Status LED)* | `1` | Hold **`SW4`** → tap **`SW3`** → release **`SW4`** | Click **Upload** → tap **`SW3`** when done |
        | **`U6`** *(Flash LED Driver)* | `2` | Hold **`SW6`** → tap **`SW5`** → release **`SW6`** | Click **Upload** → tap **`SW5`** when done |
        | **`U7`** *(Camera 4)* | `3` | Hold **`SW8`** → tap **`SW7`** → release **`SW8`** | Click **Upload** → tap **`SW7`** when done |

    ---

    3. Flash the Main Firmware onto `U1`
        1. Open **`lonogram.ino`** in Arduino IDE.
        2. Put **`U1`** into Download Mode: hold **`SW2`** → tap **`SW1`** → release **`SW2`**.
        3. Click **Upload**.
        4. Once finished, tap **`SW1` (`U1` Reset)**—the 1.3-inch OLED will boot up and display `LONOGRAM 3D — READY`.

3. Assemble The Casing
    Print the case and use heat insert for the screw hole 4x M2.5 5mm heat insert. Use M2.5 6 - 7mm screw.

## Schematics
<img width="617" height="538" alt="image" src="https://github.com/user-attachments/assets/feb35b11-86e1-402d-a0a2-74d646f35471" />

<img width="573" height="593" alt="image" src="https://github.com/user-attachments/assets/5813bb1f-ddc4-4606-a0f8-32f92c10f3a7" />

<img width="713" height="584" alt="image" src="https://github.com/user-attachments/assets/41ab4607-1b12-468e-afc9-c644a51c8980" />

<img width="596" height="471" alt="image" src="https://github.com/user-attachments/assets/277c6a39-c9f7-4056-a0ad-0844c8e99cf3" />

<img width="802" height="507" alt="image" src="https://github.com/user-attachments/assets/c94676fc-78aa-4513-8930-aa17ecd1aaef" />

## PCB
<img width="1013" height="606" alt="image" src="https://github.com/user-attachments/assets/d5c4b0d2-906e-4775-9ebd-4793ec4ae0e9" />

<img width="782" height="418" alt="image" src="https://github.com/user-attachments/assets/38c8639a-6d28-41b2-81b6-c180c75da94d" />

<img width="776" height="419" alt="image" src="https://github.com/user-attachments/assets/393926a3-3794-4cc4-b34a-168e4138d094" />

<img width="791" height="426" alt="image" src="https://github.com/user-attachments/assets/6dda9e2b-7687-4424-9d59-1cbc798dddee" />

<img width="782" height="431" alt="image" src="https://github.com/user-attachments/assets/d3f42445-7ead-4337-9482-9c74d62f669b" />

## CAD

<img width="683" height="488" alt="image" src="https://github.com/user-attachments/assets/d60c1b00-8b3b-48f4-84ee-4cf69dc492ec" />

<img width="563" height="422" alt="image" src="https://github.com/user-attachments/assets/16d06531-dda5-4bb1-9ef6-8ad7bb6caed0" />
