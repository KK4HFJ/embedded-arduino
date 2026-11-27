// As published on Instructables (step 7). Include target restored (Instructables strips <...>).
// Does not compile: unbalanced parenthesis in lcd.print((" %\t"); - see README.

// Example testing sketch for various DHT humidity/temperature sensors
// Written by ladyada, public domain
// Fahrenheit conversion and LCD code added by Steve Spence, http://arduinotronics.blogspot.com

#include <LiquidCrystal.h>

// Connections:
// rs (LCD pin 4) to Arduino pin 7
// rw (LCD pin 5) to Arduino - Rail
// enable (LCD pin 6) to Arduino pin 8
// LCD pins d4, d5, d6, d7 to Arduino pins 9, 10, 11, 12

LiquidCrystal lcd(7, 8, 9, 10, 11, 12);



#include "DHT.h"

#define DHTPIN 2     // what pin we're connected to

// Uncomment whatever type you're using!
#define DHTTYPE DHT11   // DHT 11
//#define DHTTYPE DHT22   // DHT 22  (AM2302)
//#define DHTTYPE DHT21   // DHT 21 (AM2301)

// Connect pin + (middle) of the sensor to +5V
// Connect pin S  (on the right) of the sensor to whatever your DHTPIN is
// Connect pin - (on the left) of the sensor to GROUND

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  Serial.println("DHTxx test!");

  dht.begin();
}

void loop() {
  // Reading temperature or humidity takes about 250 milliseconds!
  // Sensor readings may also be up to 2 seconds 'old' (its a very slow sensor)
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  // check if returns are valid, if they are NaN (not a number) then something went wrong!
  if (isnan(t) || isnan(h)) {
    Serial.println("Failed to read from DHT");
  } else {
    Serial.print("Humidity: ");
    Serial.print(h);
    Serial.print(" %\t");
    Serial.print("Temperature: ");
    Serial.print(t*1.8+32);
    Serial.println(" *F");

// lcd code

lcd.begin(20,4);              // columns, rows.  use 16,2 for a 16x2 LCD; 20,4 for a 20x4 LCD.
  lcd.clear();                  // start with a blank screen
  lcd.setCursor(0,0);           // set cursor to column 0, row 0 (the first row)
  lcd.print("Humidity");    // change this text to whatever you like. keep it clean.
  lcd.setCursor(0,1);           // set cursor to column 0, row 1
  lcd.print(h);
  lcd.print((" %\t");
 
  lcd.setCursor(0,2);         // set cursor to column 0, row 2
  lcd.print("Temperature:");
  lcd.setCursor(0,3);         // set cursor to column 0, row 3
  lcd.print(t*1.8+32);
  lcd.print(" *F");
  }
}
