// EmbeddedDHT - DHT11 temperature/humidity on a 20x4 LCD, for a breadboard ATmega328 "embedded Arduino"
// Steve Spence (KK4HFJ) - https://kk4hfj.com/
// 2026 cleanup of the Instructable "The Embedded Arduino (smart Appliances)", step 7,
// with the step 8 thermostat (setpoint pot + heat/cool outputs) built in as an option.
// DHT example code originally by Adafruit (public domain).
//
//   Arduino pin (ATmega328 chip pin)
//   DHT11 S -> D2 (pin 4)
//   LCD RS D7 (13), E D8 (14), D4..D7 -> D9..D12 (15-18), RW -> GND
//   Optional thermostat: 10k pot wiper -> A0 (23), HEAT out D3 (5), COOL out D4 (6) to relay/SSR inputs

#include <LiquidCrystal.h>
#include <DHT.h>

// ---- user settings ----------------------------------------------------
#define DHTTYPE DHT11            // DHT11, DHT22 or DHT21
#define USE_THERMOSTAT 0         // 1 = read the setpoint pot and drive HEAT/COOL outputs
const float SET_MIN_F = 50, SET_MAX_F = 90;   // pot range
const float BAND_F = 2.0;        // starts this far from the setpoint, stops at it (a DHT11 step is 1.8 F)
const uint32_t READ_MS = 2000;   // DHT11 needs >= 1 s between reads
// -------------------------------------------------------------------------

const uint8_t DHTPIN = 2, POT_PIN = A0, HEAT_PIN = 3, COOL_PIN = 4;
DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal lcd(7, 8, 9, 10, 11, 12);
bool heating = false, cooling = false;

void showValue(uint8_t row, float v, const __FlashStringHelper *unit) {
  char buf[10];
  lcd.setCursor(0, row);
  if (isnan(v)) lcd.print(F("--      "));
  else { lcd.print(dtostrf(v, 5, 1, buf)); lcd.print(unit); lcd.print(F("  ")); }
}

void setup() {
  Serial.begin(9600);
  dht.begin();
  lcd.begin(20, 4);            // once, here - the original re-initialised every pass
  lcd.setCursor(0, 0); lcd.print(F("Humidity"));
  lcd.setCursor(0, 2); lcd.print(F("Temperature"));
#if USE_THERMOSTAT
  digitalWrite(HEAT_PIN, LOW); pinMode(HEAT_PIN, OUTPUT);
  digitalWrite(COOL_PIN, LOW); pinMode(COOL_PIN, OUTPUT);
#endif
}

void loop() {
  float h = dht.readHumidity();
  float f = dht.readTemperature(true);
  if (isnan(h) || isnan(f)) Serial.println(F("Failed to read from DHT"));
  else { Serial.print(h, 0); Serial.print(F(" %, ")); Serial.print(f, 1); Serial.println(F(" F")); }

  showValue(1, h, F(" %"));
  showValue(3, f, F(" \xDF" "F"));   // 0xDF is the degree sign in the HD44780 character set

#if USE_THERMOSTAT
  float set = SET_MIN_F + (SET_MAX_F - SET_MIN_F) * analogRead(POT_PIN) / 1023.0;
  if (isnan(f)) { heating = cooling = false; }
  else {
    // Stop at the setpoint, not beyond it: running on to the far side of the band would
    // start the other output, and heat and cool would take turns.
    heating = heating ? f < set : f < set - BAND_F;
    cooling = cooling ? f > set : f > set + BAND_F;
  }
  digitalWrite(HEAT_PIN, heating);
  digitalWrite(COOL_PIN, cooling);
  lcd.setCursor(12, 2); lcd.print(F("Set "));
  lcd.print((int)(set + 0.5)); lcd.print(' ');
  lcd.setCursor(12, 3); lcd.print(heating ? F("HEAT") : cooling ? F("COOL") : F("    "));
#endif

  delay(READ_MS);
}
