# The Embedded Arduino (smart appliances)

Build an Arduino from a bare ATmega328 on a breadboard (then a protoboard) and embed it in a project — here a DHT11 temperature/humidity display on a 20x4 LCD, with an optional setpoint thermostat.

Instructable: [The Embedded Arduino (smart Appliances)](https://www.instructables.com/The-Embedded-Arduino-building-an-Arduino-into-a-p/)
Author: Steve Spence, KK4HFJ — <https://kk4hfj.com/>

## Contents

| Path | What it is |
|---|---|
| `firmware/EmbeddedDHT/EmbeddedDHT.ino` | Step 7 sketch, fixed, plus the step 8 thermostat as an option (`USE_THERMOSTAT 1`). Compiles in CI. |
| `legacy/dht_lcd_2013.ino` | Step 7 sketch as published, `#include` target restored. Does not compile. |

## Pin map (Arduino pin → ATmega328 DIP pin)

| Function | Arduino | Chip pin |
|---|---|---|
| DHT11 signal | D2 | 4 |
| LCD RS / E | D7 / D8 | 13 / 14 |
| LCD D4–D7 | D9–D12 | 15–18 |
| Setpoint pot wiper (optional) | A0 | 23 |
| HEAT / COOL outputs (optional) | D3 / D4 | 5 / 6 |

LCD RW to ground. 16 MHz crystal on pins 9–10 with 22 pF caps, 10 kΩ reset pull-up, 100 nF decoupling on each VCC/AVCC pin, 10 µH + 100 nF on AVCC — as in the Instructable.

## Review findings (published code)

| # | Issue | Effect | Fix |
|---|---|---|---|
| 1 | `lcd.print((" %\t");` | Unbalanced parenthesis — compile error | Fixed |
| 2 | `\t` sent to the LCD | Prints a garbage character (the HD44780 has no tab) | Removed |
| 3 | `lcd.begin()` + `lcd.clear()` every pass | Flicker | Once in `setup()`, labels drawn once, values in fixed fields |
| 4 | No delay between DHT reads | DHT11 needs ≥1 s between reads; back-to-back reads return stale data or fail | 2 s loop |
| 5 | LCD only updated inside the `else` | A failed read leaves the last values on screen with no warning | Shows `--` |
| 6 | First version of this thermostat ran heat on to setpoint + band, where cooling starts | Heat and cool took turns | Each output stops at the setpoint; band widened to 2 °F |
| 7 | Step 8 points to articles on my old blog | No longer my site | Thermostat code included here |

## License

MIT — see [LICENSE](LICENSE). DHT example code originally by Adafruit (public domain).
