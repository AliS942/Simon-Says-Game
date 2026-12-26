# Arduino Simon Says

A memory game on an Arduino Uno R3. The board plays a random color and tone sequence, you repeat it on four buttons, and it grows by one each round.

![Full build](photos/build.jpg)
![Breadboard close-up](photos/breadboard.jpg)

## Parts
- Elegoo Uno R3 and USB cable
- 4 LEDs (green, yellow, red, blue) with resistors
- 4 push buttons
- 1 passive buzzer
- Breadboard and jumper wires

## Pins
| Index | Button | LED | Tone (Hz) |
|---|---|---|---|
| 0 | 12 | 13 | 2620 |
| 1 | 8 | 9 | 3300 |
| 2 | 7 | 2 | 3920 |
| 3 | 5 | 4 | 5230 |

Buzzer: pin 3. Each button connects its pin to GND (internal pull-up). Each LED goes from its pin through a resistor to GND.

## Run it
Open `simon-says.ino` in the Arduino IDE, select Arduino Uno, upload, and open the Serial Monitor at 9600 baud to see the level and score.

## Next improvements
- Replace `delay()` with `millis()` timing
- Save the high score in EEPROM
- Stop safely at `MAX_LEVEL`

*Built earlier and documented afterward.*
