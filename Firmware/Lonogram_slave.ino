#include <Arduino.h>
#include "esp_camera.h"
#include "esp_wifi.h"
#include "driver/spi_slave.h"
#include <Adafruit_NeoPixel.h>

// 1 = U4, 2 = U6, 3 = U7
#define SLAVE_ID         1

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
#define SPI_CS_PIN       14

#define SYNC_TRIG_PIN    10
#define MASTER_RX_PIN    36
#define MASTER_TX_PIN    37

#define BTN_SHUTTER_PIN  4
#define BTN_MODE_PIN     5
#define WS2812_PIN       3
#define FLASH_EN_PIN     45

Adafruit_NeoPixel statusLed(1, WS2812_PIN, NEO_GRB + NEO_KHZ800);
volatile bool captureRequested = false;
uint8_t* spiTxBuf = nullptr;
const size_t MAX_SPI_BUF = 120000;

void IRAM_ATTR onSyncTrigger() {
  captureRequested = true;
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

void setupSPISlave() {
  spiTxBuf = (uint8_t*)heap_caps_malloc(MAX_SPI_BUF, MALLOC_CAP_DMA);

  spi_bus_config_t buscfg = {};
  buscfg.mosi_io_num = SPI_MOSI_PIN;
  buscfg.miso_io_num = SPI_MISO_PIN;
  buscfg.sclk_io_num = SPI_SCLK_PIN;
  buscfg.quadwp_io_num = -1;
  buscfg.quadhd_io_num = -1;
  buscfg.max_transfer_sz = MAX_SPI_BUF;

  spi_slave_interface_config_t slvcfg = {};
  slvcfg.mode = 0;
  slvcfg.spics_io_num = SPI_CS_PIN;
  slvcfg.queue_size = 1;
  slvcfg.flags = 0;

  spi_slave_initialize(SPI2_HOST, &buscfg, &slvcfg, SPI_DMA_CH_AUTO);
}

void prepareFrameForMaster() {
  camera_fb_t* fb = esp_camera_fb_get();
  if (!fb || !spiTxBuf) {
    if (fb) esp_camera_fb_return(fb);
    return;
  }

  size_t len = min(fb->len, MAX_SPI_BUF - 8);
  spiTxBuf = 0xAA;
  spiTxBuf = 0x55;
  spiTxBuf = (len >> 24) & 0xFF;
  spiTxBuf = (len >> 16) & 0xFF;
  spiTxBuf = (len >> 8) & 0xFF;
  spiTxBuf = len & 0xFF;
  spiTxBuf = SLAVE_ID;
  spiTxBuf = 0x00;

  memcpy(spiTxBuf + 8, fb->buf, len);
  esp_camera_fb_return(fb);

  spi_slave_transaction_t trans = {};
  trans.length = (len + 8) * 8;
  trans.tx_buffer = spiTxBuf;
  trans.rx_buffer = nullptr;
  spi_slave_transmit(SPI2_HOST, &trans, pdMS_TO_TICKS(2000));
}

void setup() {
  esp_wifi_stop();
  btStop();

  Serial1.begin(115200, SERIAL_8N1, MASTER_RX_PIN, MASTER_TX_PIN);

  if (SLAVE_ID == 1) {
    pinMode(BTN_SHUTTER_PIN, INPUT_PULLUP);
    pinMode(BTN_MODE_PIN, INPUT_PULLUP);
    statusLed.begin();
    statusLed.setBrightness(40);
    statusLed.setPixelColor(0, statusLed.Color(0, 0, 255));
    statusLed.show();
  } else if (SLAVE_ID == 2) {
    pinMode(FLASH_EN_PIN, OUTPUT);
    digitalWrite(FLASH_EN_PIN, LOW);
  }

  initCamera();
  setupSPISlave();

  pinMode(SYNC_TRIG_PIN, INPUT_PULLDOWN);
  attachInterrupt(digitalPinToInterrupt(SYNC_TRIG_PIN), onSyncTrigger, RISING);
}

void loop() {
  if (captureRequested) {
    captureRequested = false;
    if (SLAVE_ID == 1) {
      statusLed.setPixelColor(0, statusLed.Color(255, 165, 0));
      statusLed.show();
    }
    prepareFrameForMaster();
  }

  if (SLAVE_ID == 1) {
    static uint32_t lastBtnTime = 0;
    if (millis() - lastBtnTime > 250) {
      if (digitalRead(BTN_SHUTTER_PIN) == LOW) {
        lastBtnTime = millis();
        Serial1.println("BTN:SHUTTER");
      } else if (digitalRead(BTN_MODE_PIN) == LOW) {
        lastBtnTime = millis();
        Serial1.println("BTN:MODE");
      }
    }
  }

  if (Serial1.available()) {
    String cmd = Serial1.readStringUntil('\n');
    cmd.trim();
    if (SLAVE_ID == 2) {
      if (cmd == "FLASH:1") digitalWrite(FLASH_EN_PIN, HIGH);
      else if (cmd == "FLASH:0") digitalWrite(FLASH_EN_PIN, LOW);
    } else if (SLAVE_ID == 1) {
      if (cmd == "LED:GREEN") {
        statusLed.setPixelColor(0, statusLed.Color(0, 255, 0));
        statusLed.show();
        delay(400);
        statusLed.setPixelColor(0, statusLed.Color(0, 0, 255));
        statusLed.show();
      }
    }
  }
}
