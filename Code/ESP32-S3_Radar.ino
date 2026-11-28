

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <math.h>

// ================= PIN CONFIGURATION =================

// OLED
#define OLED_SDA 8
#define OLED_SCL 9

// LD2450 UART
#define RADAR_RX 17
#define RADAR_TX 18

// ================= DISPLAY =================

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);

HardwareSerial Radar(2);

// ================= RADAR DATA =================

struct Target {
  int16_t x;
  int16_t y;
  int16_t speed;
  int16_t resolution;
  bool active;
};

Target targets[3];

uint8_t frame[30];
int frameIndex = 0;

unsigned long lastRadarUpdate = 0;
unsigned long lastDisplayUpdate = 0;

int targetCount = 0;

// ================= DATA DECODING =================

int16_t decodeValue(uint8_t *data) {

  uint16_t raw =
    data[0] | ((uint16_t)data[1] << 8);

  int16_t value = raw & 0x7FFF;

  if (raw & 0x8000) {
    value = -value;
  }

  return value;
}

// ================= RADAR FRAME =================

void processRadarFrame() {

  if (frame[0] != 0xAA ||
      frame[1] != 0xFF ||
      frame[2] != 0x03 ||
      frame[3] != 0x00 ||
      frame[28] != 0x55 ||
      frame[29] != 0xCC) {
    return;
  }

  targetCount = 0;

  for (int i = 0; i < 3; i++) {

    uint8_t *p = &frame[4 + i * 8];

    targets[i].x = decodeValue(&p[0]);
    targets[i].y = decodeValue(&p[2]);
    targets[i].speed = decodeValue(&p[4]);
    targets[i].resolution = decodeValue(&p[6]);

    targets[i].active =
      (targets[i].x != 0 ||
       targets[i].y != 0 ||
       targets[i].speed != 0 ||
       targets[i].resolution != 0);

    if (targets[i].active) {
      targetCount++;

      float distance = sqrt(
        (float)targets[i].x * targets[i].x +
        (float)targets[i].y * targets[i].y
      ) / 1000.0;

      Serial.printf(
        "Target %d | X:%d mm | Y:%d mm | Distance:%.2f m | Speed:%d cm/s\n",
        i + 1,
        targets[i].x,
        targets[i].y,
        distance,
        targets[i].speed
      );
    }
  }

  lastRadarUpdate = millis();
}

// ================= UART READER =================

void readRadar() {

  while (Radar.available()) {

    uint8_t b = Radar.read();

    if (frameIndex < 30) {
      frame[frameIndex++] = b;
    }

    if (frameIndex == 30) {

      if (frame[0] == 0xAA &&
          frame[1] == 0xFF &&
          frame[2] == 0x03 &&
          frame[3] == 0x00 &&
          frame[28] == 0x55 &&
          frame[29] == 0xCC) {

        processRadarFrame();
        frameIndex = 0;

      } else {

        memmove(frame, frame + 1, 29);
        frameIndex = 29;
      }
    }
  }
}

// ================= RADAR GRAPHICS =================

void drawRadarGrid() {

  int cx = 64;
  int cy = 62;

  display.drawCircle(cx, cy, 16, WHITE);
  display.drawCircle(cx, cy, 32, WHITE);
  display.drawCircle(cx, cy, 48, WHITE);

  display.drawLine(cx, 14, cx, cy, WHITE);
  display.drawLine(16, cy, 112, cy, WHITE);
}

// ================= TARGET DISPLAY =================

void drawTargets() {

  for (int i = 0; i < 3; i++) {

    if (!targets[i].active) continue;

    int x = targets[i].x;
    int y = targets[i].y;

    // Only show targets in front of radar
    if (y <= 0 || y > 6000) continue;

    // Convert coordinates into screen positions
    int screenX = 64 + (x * 48L / 3000);
    int screenY = 62 - (y * 48L / 6000);

    screenX = constrain(screenX, 16, 112);
    screenY = constrain(screenY, 14, 62);

    display.fillCircle(
      screenX,
      screenY,
      2,
      WHITE
    );

    display.setTextSize(1);
    display.setCursor(screenX + 3, screenY - 4);
    display.print(i + 1);
  }
}

// ================= OLED UPDATE =================

void updateDisplay() {

  display.clearDisplay();

  // Header
  display.setTextSize(1);
  display.setTextColor(WHITE);

  display.setCursor(0, 0);
  display.print("HUMAN RADAR");

  display.setCursor(94, 0);
  display.print("T:");
  display.print(targetCount);

  display.drawLine(0, 10, 127, 10, WHITE);

  // Radar grid
  drawRadarGrid();

  if (millis() - lastRadarUpdate > 1000) {

    display.setCursor(42, 35);
    display.print("WAITING");

  } else if (targetCount == 0) {

    display.setCursor(43, 35);
    display.print("NO TARGET");

  } else {

    drawTargets();
  }

  display.display();
}

// ================= SETUP =================

void setup() {

  Serial.begin(115200);

  // OLED initialization
  Wire.begin(OLED_SDA, OLED_SCL);

  if (!display.begin(
        SSD1306_SWITCHCAPVCC,
        0x3C)) {

    Serial.println("OLED initialization failed!");

    while (true);
  }

  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextSize(2);
  display.setCursor(15, 20);
  display.println("RADAR");
  display.display();

  // Radar initialization
  Radar.begin(
    256000,
    SERIAL_8N1,
    RADAR_RX,
    RADAR_TX
  );

  Serial.println("======================");
  Serial.println("ESP32 HUMAN RADAR");
  Serial.println("LD2450 Initialized");
  Serial.println("======================");

  lastRadarUpdate = 0;
}

// ================= MAIN LOOP =================

void loop() {

  readRadar();

  if (millis() - lastDisplayUpdate >= 100) {

    lastDisplayUpdate = millis();

    updateDisplay();
  }
}
