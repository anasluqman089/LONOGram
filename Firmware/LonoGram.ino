#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include "esp_camera.h"
#include "esp_wifi.h"
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <Adafruit_MAX1704X.h>
#include <TJpg_Decoder.h>

#define CAM_PWDN_GPIO    2
#define CAM_RESET_GPIO   1
#define CAM_XCLK_GPIO    15
#define CAM_SIOD_GPIO    8
#define CAM_SIOC_GPIO    9
#define CAM_Y9_GPIO      16
#define CAM_Y8_GPIO      17
#define CAM_Y7_GPIO      18
#define CAM_Y6_GPIO      38
#define CAM_Y5_GPIO      39
#define CAM_Y4_GPIO      40
#define CAM_Y3_GPIO      41
#define CAM_Y2_GPIO      42
#define CAM_VSYNC_GPIO   6
#define CAM_HREF_GPIO    7
#define CAM_PCLK_GPIO    48

#define SPI_MOSI_PIN     11
#define SPI_MISO_PIN     12
#define SPI_SCLK_PIN     13
#define CS_SD_PIN        3
#define CS_SLAVE1_PIN    14
#define CS_SLAVE2_PIN    21
#define CS_SLAVE3_PIN    47

#define SYNC_TRIG_PIN    10
#define UI_SDA_PIN       4
#define UI_SCL_PIN       5

#define SLAVE_TX_PIN     43
#define SLAVE_RX_PIN     44

#define GIF_W            400
#define GIF_H            300

Adafruit_SH1106G display(128, 64, &Wire, -1);
Adafruit_MAX17048 maxlipo;

int shotCount = 0;
int flashMode = 0;
bool sdReady = false;
bool gaugeReady = false;

uint8_t* gifFrames[4] = {nullptr, nullptr, nullptr, nullptr};
uint8_t* activeDecodeBuf = nullptr;

// Decode 800x600 JPEG into 400x300 RGB332 (216-color web-safe palette)
bool jpgToGifPaletteCallback(int16_t x, int16_t y, uint16_t w, uint16_t h, uint16_t* bitmap) {
  if (!activeDecodeBuf) return false;
  for (int16_t j = 0; j < h; j++) {
    int16_t py = y + j;
    if (py >= GIF_H) break;
    for (int16_t i = 0; i < w; i++) {
      int16_t px = x + i;
      if (px >= GIF_W) break;
      uint16_t c = bitmap[j * w + i];
      uint8_t r = ((c >> 11) & 0x1F) * 6 / 32;
      uint8_t g = ((c >> 5)  & 0x3F) * 6 / 64;
      uint8_t b = (c & 0x1F) * 6 / 32;
      activeDecodeBuf[py * GIF_W + px] = (r * 36) + (g * 6) + b;
    }
  }
  return true;
}

void writeGif16(File& f, uint16_t v) {
  f.write(v & 0xFF);
  f.write((v >> 8) & 0xFF);
}

// Writes an uncompressed LZW-compatible GIF89a ping-pong loop (1-2-3-4-3-2)
bool buildWiggleGif(const char* gifPath) {
  File f = SD.open(gifPath, FILE_WRITE);
  if (!f) return false;

  // GIF89a Header & Logical Screen Descriptor (256-color global palette)
  f.write((const uint8_t*)"GIF89a", 6);
  writeGif16(f, GIF_W);
  writeGif16(f, GIF_H);
  f.write(0xF7); // Global Color Table flag + 8-bit color
  f.write(0x00);
  f.write(0x00);

  // 216-entry RGB666 palette + 40 padding entries = 256 colors
  for (int r = 0; r < 6; r++) {
    for (int g = 0; g < 6; g++) {
      for (int b = 0; b < 6; b++) {
        f.write(r * 51);
        f.write(g * 51);
        f.write(b * 51);
      }
    }
  }
  for (int i = 216; i < 256; i++) {
    f.write((uint8_t)0);
    f.write((uint8_t)0);
    f.write((uint8_t)0);
  }

  // Netscape 2.0 Infinite Loop Application Extension
  const uint8_t loopExt[] = {
    0x21, 0xFF, 0x0B, 'N','E','T','S','C','A','P','E','2','.','0',
    0x03, 0x01, 0x00, 0x00, 0x00
  };
  f.write(loopExt, sizeof(loopExt));

  // Ping-pong sequence: Cam 1 -> 2 -> 3 -> 4 -> 3 -> 2
  const int seq[6] = {0, 1, 2, 3, 2, 1};
  for (int s = 0; s < 6; s++) {
    uint8_t* frame = gifFrames[seq[s]];
    if (!frame) continue;

    // Graphic Control Extension (110ms delay = ~9 FPS)
    const uint8_t gce[] = {0x21, 0xF9, 0x04, 0x00, 0x0B, 0x00, 0x00, 0x00};
    f.write(gce, sizeof(gce));

    // Image Descriptor
    f.write(0x2C);
    writeGif16(f, 0);
    writeGif16(f, 0);
    writeGif16(f, GIF_W);
    writeGif16(f, GIF_H);
    f.write(0x00);

    // LZW Minimum Code Size = 8 (using clear codes every 126 pixels for fast lossless encoding)
    f.write(0x08);
    uint8_t subBlock[255];
    size_t totalPixels = GIF_W * GIF_H;
    size_t idx = 0;

    while (idx < totalPixels) {
      size_t chunk = min((size_t)126, totalPixels - idx);
      // Pack 9-bit codes (Clear=0x100, pixels, End=0x101)
      uint32_t bitBuf = 0;
      int bitCnt = 0;
      int outLen = 0;

      auto pushCode = [&](uint16_t code) {
        bitBuf |= ((uint32_t)code << bitCnt);
        bitCnt += 9;
        while (bitCnt >= 8) {
          subBlock[outLen++] = bitBuf & 0xFF;
          bitBuf >>= 8;
          bitCnt -= 8;
        }
      };

      pushCode(0x100); // Clear code
      for (size_t k = 0; k < chunk; k++) {
        pushCode(frame[idx++]);
      }
      if (idx == totalPixels) pushCode(0x101); // EOI on final chunk
      if (bitCnt > 0) subBlock[outLen++] = bitBuf & 0xFF;

      f.write((uint8_t)outLen);
      f.write(subBlock, outLen);
    }
    f.write((uint8_t)0x00); // End of image data
  }

  f.write(0x3B); // GIF Trailer
  f.close();
  return true;
}

void updateOLED(const char* statusMsg) {
  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("LONOGRAM 3D");

  display.setCursor(88, 0);
  if (gaugeReady) {
    int pct = constrain((int)maxlipo.cellPercent(), 0, 100);
    display.printf("%3d%%", pct);
  } else {
    display.print("BAT?");
  }
  display.drawLine(0, 10, 127, 10, SH110X_WHITE);

  display.setTextSize(2);
  display.setCursor(0, 18);
  display.printf("SHOT #%03d", shotCount);

  display.setTextSize(1);
  display.setCursor(0, 40);
  display.printf("FLASH: %s | SD: %s", flashMode ? "ON " : "OFF", sdReady ? "OK" : "ERR");

  display.setCursor(0, 54);
  display.print(statusMsg);
  display.display();
}

bool initCamera() {
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = CAM_Y2_GPIO;
  config.pin_d1 = CAM_Y3_GPIO;
  config.pin_d2 = CAM_Y4_GPIO;
  config.pin_d3 = CAM_Y5_GPIO;
  config.pin_d4 = CAM_Y6_GPIO;
  config.pin_d5 = CAM_Y7_GPIO;
  config.pin_d6 = CAM_Y8_GPIO;
  config.pin_d7 = CAM_Y9_GPIO;
  config.pin_xclk = CAM_XCLK_GPIO;
  config.pin_pclk = CAM_PCLK_GPIO;
  config.pin_vsync = CAM_VSYNC_GPIO;
  config.pin_href = CAM_HREF_GPIO;
  config.pin_sccb_sda = CAM_SIOD_GPIO;
  config.pin_sccb_scl = CAM_SIOC_GPIO;
  config.pin_pwdn = CAM_PWDN_GPIO;
  config.pin_reset = CAM_RESET_GPIO;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;
  config.frame_size = FRAMESIZE_SVGA;
  config.jpeg_quality = 12;
  config.fb_count = 2;
  config.fb_location = CAMERA_FB_IN_PSRAM;
  config.grab_mode = CAMERA_GRAB_LATEST;

  return (esp_camera_init(&config) == ESP_OK);
}

bool fetchSlaveFrameAndSave(uint8_t slaveCS, const char* filePath, int camIdx) {
  uint8_t header[8] = {0};

  digitalWrite(CS_SD_PIN, HIGH);
  SPI.beginTransaction(SPISettings(10000000, MSBFIRST, SPI_MODE0));
  digitalWrite(slaveCS, LOW);
  delayMicroseconds(50);

  for (int i = 0; i < 8; i++) {
    header[i] = SPI.transfer(0x00);
  }

  if (header[0] != 0xAA || header[1] != 0x55) {
    digitalWrite(slaveCS, HIGH);
    SPI.endTransaction();
    return false;
  }

  uint32_t imgLen = ((uint32_t)header[2] << 24) |
                    ((uint32_t)header[3] << 16) |
                    ((uint32_t)header[4] << 8)  |
                    ((uint32_t)header[5]);

  if (imgLen == 0 || imgLen > 500000) {
    digitalWrite(slaveCS, HIGH);
    SPI.endTransaction();
    return false;
  }

  uint8_t* buf = (uint8_t*)ps_malloc(imgLen);
  if (!buf) {
    digitalWrite(slaveCS, HIGH);
    SPI.endTransaction();
    return false;
  }

  for (uint32_t i = 0; i < imgLen; i++) {
    buf[i] = SPI.transfer(0x00);
  }

  digitalWrite(slaveCS, HIGH);
  SPI.endTransaction();

  File file = SD.open(filePath, FILE_WRITE);
  if (file) {
    file.write(buf, imgLen);
    file.close();
  }

  activeDecodeBuf = gifFrames[camIdx];
  TJpgDec.drawJpg(0, 0, buf, imgLen);

  free(buf);
  return true;
}

void captureWigglegram() {
  if (!sdReady) {
    updateOLED("NO SD CARD!");
    delay(1000);
    updateOLED("READY");
    return;
  }

  updateOLED("CAPTURING...");

  if (flashMode == 1) {
    Serial1.println("FLASH:1");
    delay(60);
  }

  digitalWrite(SYNC_TRIG_PIN, HIGH);
  delay(15);
  digitalWrite(SYNC_TRIG_PIN, LOW);

  camera_fb_t* fb = esp_camera_fb_get();

  if (flashMode == 1) {
    Serial1.println("FLASH:0");
  }

  shotCount++;
  char folderPath[20];
  snprintf(folderPath, sizeof(folderPath), "/SHOT_%03d", shotCount);
  SD.mkdir(folderPath);

  updateOLED("SAVING CAM 1...");
  if (fb) {
    char path1[32];
    snprintf(path1, sizeof(path1), "%s/1.jpg", folderPath);
    File f1 = SD.open(path1, FILE_WRITE);
    if (f1) {
      f1.write(fb->buf, fb->len);
      f1.close();
    }
    activeDecodeBuf = gifFrames[0];
    TJpgDec.drawJpg(0, 0, fb->buf, fb->len);
    esp_camera_fb_return(fb);
  }

  delay(120);

  char path[32];
  updateOLED("SAVING CAM 2...");
  snprintf(path, sizeof(path), "%s/2.jpg", folderPath);
  fetchSlaveFrameAndSave(CS_SLAVE1_PIN, path, 1);

  updateOLED("SAVING CAM 3...");
  snprintf(path, sizeof(path), "%s/3.jpg", folderPath);
  fetchSlaveFrameAndSave(CS_SLAVE2_PIN, path, 2);

  updateOLED("SAVING CAM 4...");
  snprintf(path, sizeof(path), "%s/4.jpg", folderPath);
  fetchSlaveFrameAndSave(CS_SLAVE3_PIN, path, 3);

  updateOLED("BUILDING GIF...");
  snprintf(path, sizeof(path), "%s/wiggle.gif", folderPath);
  buildWiggleGif(path);

  Serial1.println("LED:GREEN");
  updateOLED("SAVED! READY");
}

void setup() {
  esp_wifi_stop();
  btStop();

  Serial.begin(115200);
  Serial1.begin(115200, SERIAL_8N1, SLAVE_RX_PIN, SLAVE_TX_PIN);

  pinMode(CS_SD_PIN, OUTPUT);     digitalWrite(CS_SD_PIN, HIGH);
  pinMode(CS_SLAVE1_PIN, OUTPUT); digitalWrite(CS_SLAVE1_PIN, HIGH);
  pinMode(CS_SLAVE2_PIN, OUTPUT); digitalWrite(CS_SLAVE2_PIN, HIGH);
  pinMode(CS_SLAVE3_PIN, OUTPUT); digitalWrite(CS_SLAVE3_PIN, HIGH);
  pinMode(SYNC_TRIG_PIN, OUTPUT); digitalWrite(SYNC_TRIG_PIN, LOW);

  for (int i = 0; i < 4; i++) {
    gifFrames[i] = (uint8_t*)ps_malloc(GIF_W * GIF_H);
  }

  // Scale 800x600 SVGA down by 1/2 to 400x300 during JPEG decode
  TJpgDec.setJpgScale(2);
