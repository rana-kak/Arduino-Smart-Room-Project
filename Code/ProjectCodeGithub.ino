#include <Wire.h>
#include <IRremote.h>
#include <DHT.h>
#include <LiquidCrystal_I2C.h>

// ---------------- LCD ----------------
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ---------------- DHT ----------------
#define DHTPIN 4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

// ---------------- Thresholds ----------------
float tempThreshold = 28.0;
int lightThreshold = 100;

float temp = 0;
int lightValue = 0;

// ---------------- Pins ----------------
const int flamePin = 12;
const int irPin = 2;
const int fanPin = 7;
const int heaterPin = 9;
const int lightPin = 3;      
const int pumpPin = 8;
const int buzzerPin = 11;

const int ldrPin = A4;

const int redPin = 5;        
const int greenPin = 6;
const int bluePin = 10;

// ---------------- Remote Buttons ----------------
#define BTN_AUTO   0xFF6897
#define BTN_ECO    0xFF9867
#define BTN_MANUAL 0xFFB04F

#define BTN_UP     0xFF629D
#define BTN_DOWN   0xFFA857
#define BTN_LEFT   0xFF22DD
#define BTN_RIGHT  0xFFC23D

#define BTN_FAN     0xFF30CF
#define BTN_HEATER  0xFF18E7
#define BTN_RGB     0xFF7A85
#define BTN_LED     0xFF10EF

#define BTN_OK      0xFF02FD

// ---------------- IR ----------------
IRrecv irrecv(irPin);
decode_results results;

// ---------------- Manual States ----------------
bool lightState = false;
bool rgbState = false;
bool heaterState = false;

int mode = 1;
unsigned long command = 0;

// =================================================
// SETUP
// =================================================
void setup() {

  Serial.begin(9600);

  pinMode(flamePin, INPUT);

  pinMode(pumpPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  pinMode(fanPin, OUTPUT);
  pinMode(heaterPin, OUTPUT);
  pinMode(lightPin, OUTPUT);

  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);

  digitalWrite(pumpPin, LOW);
  digitalWrite(buzzerPin, LOW);

  dht.begin();

  irrecv.enableIRIn();

  lcd.init();
  lcd.backlight();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("System Ready");

  Serial.println("System Ready");

  delay(2000);
  lcd.clear();
}

// =================================================
// LOOP
// =================================================
void loop() {

  checkFire();
  checkTemperature();
  checkLight();

  // Read IR remote
  if (irrecv.decode(&results)) {
    command = results.value;
    Serial.println(command, HEX);
    irrecv.resume();
  }

  readMode();

  switch (mode) {

    case 1:
      autoMode();
      break;

    case 2:
      ecoMode();
      break;

    case 3:
      manualMode();
      break;
  }

  delay(50);
}

// =================================================
// FIRE SENSOR
// =================================================
void checkFire() {

  int flame = digitalRead(flamePin);

  if (flame == LOW) {

    Serial.println("FIRE ALERT!");

    digitalWrite(pumpPin, HIGH);
    digitalWrite(buzzerPin, HIGH);

  } else {

    digitalWrite(pumpPin, LOW);
    digitalWrite(buzzerPin, LOW);
  }
}

// =================================================
// TEMPERATURE
// =================================================
void checkTemperature() {

  temp = dht.readTemperature();

  // Check if reading failed
  if (isnan(temp)) {
    Serial.println("DHT Error");
    return;
  }

  Serial.print("Temp: ");
  Serial.println(temp);

  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(temp);
  lcd.print((char)223); // degree symbol
  lcd.print("C   ");
}

// =================================================
// LIGHT SENSOR
// =================================================
void checkLight() {

  lightValue = analogRead(ldrPin);

  Serial.print("LDR: ");
  Serial.println(lightValue);

  lcd.setCursor(0, 1);
  lcd.print("L:");
  lcd.print(lightValue);
  lcd.print("     ");
}

// =================================================
// MODE READING
// =================================================
void readMode() {

  if (command == BTN_AUTO) {

    mode = 1;

    lcd.clear();
    lcd.print("AUTO MODE");

    delay(600);

    command = 0;
  }

  else if (command == BTN_ECO) {

    mode = 2;

    lcd.clear();
    lcd.print("ECO MODE");

    delay(600);

    command = 0;
  }

  else if (command == BTN_MANUAL) {

    mode = 3;

    lcd.clear();
    lcd.print("MANUAL MODE");

    delay(600);

    command = 0;
  }
}

// =================================================
// AUTO MODE
// =================================================
void autoMode() {

  Serial.println("AUTO MODE");

  // RGB blinking
  blinkRGB();

  // Fan / Heater control
  if (temp > tempThreshold) {

    digitalWrite(heaterPin, LOW);
    digitalWrite(fanPin, HIGH);

  } else {

    digitalWrite(heaterPin, HIGH);
    digitalWrite(fanPin, LOW);
  }

  // Light control
  if (lightValue < lightThreshold) {
    analogWrite(lightPin, 255);
  } else {
    analogWrite(lightPin, 0);
  }

  // Temperature threshold UP
  if (command == BTN_UP) {

    tempThreshold += 1;

    lcd.clear();
    lcd.print("Temp Thr:");
    lcd.setCursor(0, 1);
    lcd.print(tempThreshold);

    delay(800);

    command = 0;
  }

  // Temperature threshold DOWN
  else if (command == BTN_DOWN) {

    tempThreshold -= 1;

    lcd.clear();
    lcd.print("Temp Thr:");
    lcd.setCursor(0, 1);
    lcd.print(tempThreshold);

    delay(800);

    command = 0;
  }

  // Light threshold UP
  else if (command == BTN_RIGHT) {

    lightThreshold += 50;

    lcd.clear();
    lcd.print("Light Thr:");
    lcd.setCursor(0, 1);
    lcd.print(lightThreshold);

    delay(800);

    command = 0;
  }

  // Light threshold DOWN
  else if (command == BTN_LEFT) {

    lightThreshold -= 50;

    lcd.clear();
    lcd.print("Light Thr:");
    lcd.setCursor(0, 1);
    lcd.print(lightThreshold);

    delay(800);

    command = 0;
  }
}

// =================================================
// ECO MODE
// =================================================
void ecoMode() {

  setColor(0, 0, 0);

  // Fan control
  if (temp > tempThreshold + 2) {

    digitalWrite(fanPin, HIGH);
    delay(3000);
    digitalWrite(fanPin, LOW);
  }

  // Heater control
  else if (temp < tempThreshold - 2) {

    digitalWrite(heaterPin, HIGH);
    delay(3000);
    digitalWrite(heaterPin, LOW);
  }

  // Dim light
  if (lightValue < (lightThreshold - 50)) {

    analogWrite(lightPin, 70);

  } else {

    analogWrite(lightPin, 0);
  }
}

// =================================================
// MANUAL MODE
// =================================================
void manualMode() {

  switch (command) {

    // FAN
    case BTN_FAN:

      digitalWrite(fanPin, HIGH);

      lcd.clear();
      lcd.print("Fan ON");

      delay(2000);

      digitalWrite(fanPin, LOW);

      command = 0;

      break;

    // HEATER
    case BTN_HEATER:

      heaterState = !heaterState;

      digitalWrite(heaterPin, heaterState);

      lcd.clear();

      if (heaterState) {
        lcd.print("Heater ON");
      } else {
        lcd.print("Heater OFF");
      }

      delay(800);

      command = 0;

      break;

    // LED
    case BTN_LED:

      lightState = !lightState;

      digitalWrite(lightPin, lightState);

      lcd.clear();

      if (lightState) {
        lcd.print("Light ON");
      } else {
        lcd.print("Light OFF");
      }

      delay(800);

      command = 0;

      break;

    // RGB
    case BTN_RGB:

      rgbState = !rgbState;

      if (!rgbState) {
        setColor(0, 0, 0);

        lcd.clear();
        lcd.print("RGB OFF");
      }

      delay(800);

      command = 0;

      break;
  }

 
  if (rgbState) {

    blinkRGB();

    lcd.setCursor(0, 0);
    lcd.print("RGB ON       ");
  }
}

// =================================================
// RGB FUNCTIONS
// =================================================
void setColor(int redValue, int greenValue, int blueValue) {

  analogWrite(redPin, redValue);
  analogWrite(greenPin, greenValue);
  analogWrite(bluePin, blueValue);
}

void blinkRGB() {

  setColor(255, 255, 0); // Yellow
  delay(100);

  setColor(255, 0, 255); // Magenta
  delay(100);

  setColor(255, 255, 255); // White
  delay(100);
}