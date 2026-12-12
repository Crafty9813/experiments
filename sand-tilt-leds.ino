#include <Wire.h>
#include <FastLED.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

#define WIDTH 8
#define HEIGHT 8
#define NUM_LEDS (WIDTH * HEIGHT)
#define LED_PIN 6
#define BRIGHTNESS 40

CRGB leds[NUM_LEDS];
Adafruit_MPU6050 mpu;
uint8_t sand[HEIGHT][WIDTH];

int gravityX = 0;
int gravityY = 1;

unsigned long lastUpdate = 0;
#define UPDATE_SPEED 45

int XY(int x, int y) {
  if (y % 2 == 0) {
    return y * WIDTH + x;
  } else {
    return y * WIDTH + (WIDTH - 1 - x);
  }
}

void setup() {
  Serial.begin(115200);
  Wire.begin();

  FastLED.addLeds<WS2812B, LED_PIN, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(BRIGHTNESS);
  FastLED.clear();
  FastLED.show();

  if (!mpu.begin()) {
    Serial.println("MPU6050 not found!");
    while (1) {
      delay(10);
    }
  }

  mpu.setAccelerometerRange(MPU6050_RANGE_4_G);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

  randomSeed(analogRead(A0));

  for (int y = HEIGHT - 3; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (random(100) < 75) {
        sand[y][x] = random(25, 45);
      }
    }
  }

  Serial.println("Digital sand simulator started!");
}

void readGravity() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  float gx = a.acceleration.x;
  float gy = -a.acceleration.y;

  if (abs(gx) < 1.5) gx = 0;
  if (abs(gy) < 1.5) gy = 0;

  gravityX = (gx > 0) ? 1 : (gx < 0 ? -1 : 0);
  gravityY = (gy > 0) ? 1 : (gy < 0 ? -1 : 0);
}

bool emptyCell(int x, int y) {
  if (x < 0 || x >= WIDTH) return false;
  if (y < 0 || y >= HEIGHT) return false;
  return sand[y][x] == 0;
}

void moveSand(int x, int y) {
  if (sand[y][x] == 0) return;

  int dx = gravityX;
  int dy = gravityY;

  if (dx == 0 && dy == 0) return;

  uint8_t grain = sand[y][x];

  if (dx != 0 && dy != 0) {
    if (emptyCell(x + dx, y + dy)) {
      sand[y + dy][x + dx] = grain;
      sand[y][x] = 0;
      return;
    }
  }

  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  float ax = abs(a.acceleration.x);
  float ay = abs(a.acceleration.y);

  bool horizontal = ax > ay;

  int nx = x;
  int ny = y;

  if (horizontal) {
    nx += dx;
  } else {
    ny += dy;
  }

  if (emptyCell(nx, ny)) {
    sand[ny][nx] = grain;
    sand[y][x] = 0;
    return;
  }

  if (horizontal) {
    ny = y + dy;
    nx = x;
  } else {
    nx = x + dx;
    ny = y;
  }

  if (emptyCell(nx, ny)) {
    sand[ny][nx] = grain;
    sand[y][x] = 0;
  }
}

void updateSand() {
  int startX = gravityX > 0 ? WIDTH - 1 : 0;
  int endX = gravityX > 0 ? -1 : WIDTH;
  int stepX = gravityX > 0 ? -1 : 1;

  int startY = gravityY > 0 ? HEIGHT - 1 : 0;
  int endY = gravityY > 0 ? -1 : HEIGHT;
  int stepY = gravityY > 0 ? -1 : 1;

  for (int y = startY; y != endY; y += stepY) {
    for (int x = startX; x != endX; x += stepX) {
      moveSand(x, y);
    }
  }
}

void drawSand() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      int index = XY(x, y);

      if (sand[y][x] != 0) {
        leds[index] = CHSV(sand[y][x], 255, 255);
      } else {
        leds[index] = CRGB::Black;
      }
    }
  }

  FastLED.show();
}

void loop() {
  readGravity();

  if (millis() - lastUpdate >= UPDATE_SPEED) {
    lastUpdate = millis();
    updateSand();
    drawSand();
  }
}
