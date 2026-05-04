#define BLYNK_TEMPLATE_ID "TMPL3vtBLMcnM"
#define BLYNK_TEMPLATE_NAME "Smart IOT Energy Optimization System"
#define BLYNK_PRINT Serial

#include <EEPROM.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD setup (I2C address 0x27, 16x2 display)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Calibration constants (tune these with multimeter)
float vCalibration = 0.00335;   // volts per ADC step (adjust until ~12.0 V)
float currCalibration = 0.00031; // amps per ADC step (adjust with bulb load)

// Blynk credentials
char auth[] = "3SLSpG5l9U4ATb9CSa3RT_WEAgvzGKZn";
char ssid[] = "NIET_Hackathon_2.4";
char pass[] = "88888888";

// GPIO pins
const int voltagePin = 35;   // ADC pin for voltage sensor OUT
const int currentPin = 34;   // ADC pin for current sensor OUT
const int relayPin   = 26;   // Relay control pin

void setup() {
  Serial.begin(115200);

  // LCD init
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("Smart IOT System");

  // Connect to WiFi + Blynk
  Blynk.begin(auth, ssid, pass);

  // Relay setup
  pinMode(relayPin, OUTPUT);
  digitalWrite(relayPin, LOW); // Relay OFF initially
}

void loop() {
  Blynk.run();

  // Read raw ADC values
  int rawV = analogRead(voltagePin);
  int rawI = analogRead(currentPin);

  // Convert to real values using calibration
  float Vrms = rawV * vCalibration;   // Battery voltage
  float Irms = rawI * currCalibration; // Load current
  float Power = Vrms * Irms;          // Power calculation

  // Print to Serial
  Serial.print("Voltage: "); Serial.print(Vrms); Serial.println(" V");
  Serial.print("Current: "); Serial.print(Irms); Serial.println(" A");
  Serial.print("Power: ");   Serial.print(Power); Serial.println(" W");
  Serial.println("----------------------");

  // Show on LCD
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("V:"); lcd.print(Vrms,1);
  lcd.setCursor(9,0);
  lcd.print("I:"); lcd.print(Irms,2);
  lcd.setCursor(0,1);
  lcd.print("P:"); lcd.print(Power,1); lcd.print("W");

  // Push to Blynk (datastreams V1, V2, V3)
  Blynk.virtualWrite(V0, Vrms);
  Blynk.virtualWrite(V1, Irms);
  Blynk.virtualWrite(V2, Power);

  // Auto cutoff example: if power > 20W, turn relay OFF
  if (Power > 20) {
    digitalWrite(relayPin, LOW);
  } else {
    digitalWrite(relayPin, HIGH);
  }

  delay(500);
}

// Manual control from Blynk (Button widget on V4)
BLYNK_WRITE(V4) {
  int relayState = param.asInt();
  digitalWrite(relayPin, relayState);
}