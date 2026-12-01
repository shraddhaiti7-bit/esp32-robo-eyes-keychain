# ESP32-C3 Robot Eyes Keychain

An animated robot eyes display for the **ESP32-C3** simulated in Wokwi. Pressing the pushbutton cycles through 6 expressive moods (**Normal, Happy, Angry, Sad, Surprised, and Love**) with smooth idle eye movement and automatic blinking.

## Project Files
- **`sketch.ino`** — The main Arduino/C++ code that controls the OLED graphics, animations, and button presses.
- **`diagram.json`** — The Wokwi circuit layout, component positions, and wiring connections.
- **`libraries.txt`** — The required external libraries (`Adafruit GFX Library` and `Adafruit SSD1306`).

## Wiring (ESP32-C3 DevKitM-1)
- **OLED `SDA`** → `GPIO 8`
- **OLED `SCL`** → `GPIO 9`
- **OLED `VCC` / `GND`** → `3V3` / `GND`
- **Pushbutton** → `GPIO 3` and `GND`

link to wokwi: https://wokwi.com/projects/482220003629488129
