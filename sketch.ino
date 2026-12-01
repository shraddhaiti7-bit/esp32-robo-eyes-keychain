
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
#define OLED_ADDR     0x3C

// ESP32-C3 Pins (Adjust these if your Wokwi wires use different GPIOs)
#define I2C_SDA 8
#define I2C_SCL 9
#define BTN_PIN 3

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Emotion states
enum Emotion {
  NORMAL = 0,
  HAPPY,
  ANGRY,
  SAD,
  SURPRISED,
  LOVE,
  EMOTION_COUNT
};

int currentEmotion = NORMAL;

// Animation & timing variables
int lookX = 0, lookY = 0;
int targetX = 0, targetY = 0;
unsigned long lastLookTime = 0;
unsigned long lastBlinkTime = 0;
bool isBlinking = false;

// Button debounce variables
bool lastBtnState = HIGH;
unsigned long lastDebounceTime = 0;

void setup() {
  Serial.begin(115200);
  pinMode(BTN_PIN, INPUT_PULLUP);

  // Initialize I2C on ESP32-C3 pins
  Wire.begin(I2C_SDA, I2C_SCL);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println(F("SSD1306 allocation failed! Check SDA/SCL pins."));
    for (;;); // Halt if display isn't wired properly
  }

  display.clearDisplay();
  display.display();
}

void loop() {
  unsigned long now = millis();

  // 1. Handle Pushbutton (Cycle Emotions)
  bool reading = digitalRead(BTN_PIN);
  if (reading != lastBtnState) {
    lastDebounceTime = now;
  }
  if ((now - lastDebounceTime) > 50) {
    static bool buttonPressed = false;
    if (reading == LOW && !buttonPressed) {
      buttonPressed = true;
      currentEmotion = (currentEmotion + 1) % EMOTION_COUNT;
      targetX = 0;
      targetY = 0;
      Serial.print("Emotion switched to: ");
      Serial.println(currentEmotion);
    } else if (reading == HIGH) {
      buttonPressed = false;
    }
  }
  lastBtnState = reading;

  // 2. Idle Eye Looking Movement (Every 1.5 - 3 seconds)
  if (now - lastLookTime > random(1500, 3000)) {
    lastLookTime = now;
    if (currentEmotion == NORMAL || currentEmotion == ANGRY || currentEmotion == SAD) {
      targetX = random(-8, 9);
      targetY = random(-4, 5);
    } else {
      targetX = 0;
      targetY = 0;
    }
  }

  // Smoothly interpolate eye position
  lookX += (targetX - lookX) / 3;
  lookY += (targetY - lookY) / 3;

  // 3. Natural Blinking Logic
  if (!isBlinking && (now - lastBlinkTime > random(2500, 5000))) {
    isBlinking = true;
    lastBlinkTime = now;
  } else if (isBlinking && (now - lastBlinkTime > 120)) {
    isBlinking = false;
    lastBlinkTime = now;
  }

  // 4. Render Eyes
  drawEyes(currentEmotion, lookX, lookY, isBlinking);
  delay(25); // ~40 FPS smooth animation
}

void drawHeart(int cx, int cy, int size) {
  int r = size / 2;
  display.fillCircle(cx - r / 2, cy - r / 3, r / 2 + 1, SSD1306_WHITE);
  display.fillCircle(cx + r / 2, cy - r / 3, r / 2 + 1, SSD1306_WHITE);
  display.fillTriangle(
    cx - size / 2 - 1, cy - r / 6,
    cx + size / 2 + 1, cy - r / 6,
    cx, cy + size / 2 + 2,
    SSD1306_WHITE
  );
}

void drawEyes(int emotion, int ox, int oy, bool blink) {
  display.clearDisplay();

  int leftX = 38 + ox;
  int rightX = 90 + ox;
  int baseY = 32 + oy;
  int eyeW = 28;
  int eyeH = 34;

  // Closed eye line during blink (except for Love/Happy)
  if (blink && emotion != HAPPY && emotion != LOVE) {
    display.fillRoundRect(leftX - eyeW / 2, baseY - 2, eyeW, 5, 2, SSD1306_WHITE);
    display.fillRoundRect(rightX - eyeW / 2, baseY - 2, eyeW, 5, 2, SSD1306_WHITE);
    display.display();
    return;
  }

  switch (emotion) {
    case NORMAL:
      display.fillRoundRect(leftX - eyeW / 2, baseY - eyeH / 2, eyeW, eyeH, 8, SSD1306_WHITE);
      display.fillRoundRect(rightX - eyeW / 2, baseY - eyeH / 2, eyeW, eyeH, 8, SSD1306_WHITE);
      break;

    case HAPPY:
      // Cheerful curved arches
      display.fillCircle(leftX, baseY + 4, 15, SSD1306_WHITE);
      display.fillCircle(leftX, baseY + 11, 14, SSD1306_BLACK);
      display.fillCircle(rightX, baseY + 4, 15, SSD1306_WHITE);
      display.fillCircle(rightX, baseY + 11, 14, SSD1306_BLACK);
      break;

    case ANGRY:
      display.fillRoundRect(leftX - eyeW / 2, baseY - eyeH / 2 + 4, eyeW, eyeH - 4, 6, SSD1306_WHITE);
      display.fillRoundRect(rightX - eyeW / 2, baseY - eyeH / 2 + 4, eyeW, eyeH - 4, 6, SSD1306_WHITE);
      // Slanted angry eyebrows cut out in black
      display.fillTriangle(leftX - 18, baseY - 20, leftX + 18, baseY - 20, leftX + 18, baseY - 4, SSD1306_BLACK);
      display.fillTriangle(rightX - 18, baseY - 20, rightX + 18, baseY - 20, rightX - 18, baseY - 4, SSD1306_BLACK);
      break;

    case SAD:
      display.fillRoundRect(leftX - eyeW / 2, baseY - eyeH / 2 + 4, eyeW, eyeH - 4, 6, SSD1306_WHITE);
      display.fillRoundRect(rightX - eyeW / 2, baseY - eyeH / 2 + 4, eyeW, eyeH - 4, 6, SSD1306_WHITE);
      // Drooping sad outer corners cut out in black
      display.fillTriangle(leftX - 18, baseY - 20, leftX + 18, baseY - 20, leftX - 18, baseY - 4, SSD1306_BLACK);
      display.fillTriangle(rightX - 18, baseY - 20, rightX + 18, baseY - 20, rightX + 18, baseY - 4, SSD1306_BLACK);
      break;

    case SURPRISED:
      // Wide circular eyes with small pupils
      display.fillCircle(leftX, baseY, 16, SSD1306_WHITE);
      display.fillCircle(leftX + ox / 2, baseY + oy / 2, 5, SSD1306_BLACK);
      display.fillCircle(rightX, baseY, 16, SSD1306_WHITE);
      display.fillCircle(rightX + ox / 2, baseY + oy / 2, 5, SSD1306_BLACK);
      break;

    case LOVE: {
      // Gentle heartbeat pulse
      int pulse = (millis() / 250) % 2 == 0 ? 2 : 0;
      drawHeart(leftX, baseY, 26 + pulse);
      drawHeart(rightX, baseY, 26 + pulse);
      break;
    }
  }

  display.display();
}