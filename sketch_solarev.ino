#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Initialize LCD (address, columns, rows)
LiquidCrystal_I2C lcd(0x27, 16, 2);  // Verify I2C address with scanner

// Relay Pins (using IN1 and IN3 only)
const int RELAY_WIRELESS = 8;   // IN1 - Wireless Charger
const int RELAY_BUCK = 10;      // IN3 - DC-DC Buck Converter

// Sensor Pins
const int VOLTAGE_PIN = A0;
const int CURRENT_PIN = A1;

// Safety Thresholds (adjust for your battery)
const float MIN_VOLTAGE = 10.0;     // Buck converter cutoff
const float MAX_VOLTAGE = 14.4;      // Overcharge protection
const float MIN_CHARGE_LEVEL = 20.0; // Wireless charger enable threshold

void setup() {
  // Initialize serial monitor
  Serial.begin(9600);

  // Initialize LCD
  lcd.init();
  lcd.backlight();
  lcd.print("Solar EV Charger");

  // Configure relay pins
  pinMode(8, OUTPUT);
  pinMode(10, OUTPUT);
  
  // Explicitly disable unused relays (IN2 and IN4)
  pinMode(9, OUTPUT);   // IN2
  pinMode(11, OUTPUT);  // IN4
  digitalWrite(9, LOW);
  digitalWrite(11, LOW);

  // Start with relays OFF
  digitalWrite(RELAY_WIRELESS, LOW);
  digitalWrite(RELAY_BUCK, LOW);
}

  void loop() {
  // Read sensors
  float voltage = analogRead(VOLTAGE_PIN) * (5.0 / 1023.0) * 4;  // Scale factor
  float current = analogRead(CURRENT_PIN) * (5.0 / 1023.0);       // Scale factor
  float batteryLevel = (voltage / 12.6) * 100;  // 12.6V = 100% charge

  // Update LCD
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("V:"); lcd.print(voltage, 1); lcd.print("V ");
  lcd.print(batteryLevel, 0); lcd.print("%");

  lcd.setCursor(0, 1);
  lcd.print("I:"); lcd.print(current, 2); lcd.print("A ");

  // Control Wireless Charger (IN1)
  if (batteryLevel > MIN_CHARGE_LEVEL && voltage < MAX_VOLTAGE) {
    digitalWrite(RELAY_WIRELESS, HIGH);
    lcd.setCursor(12, 0);
    lcd.print("W:ON");
  } else {
    digitalWrite(RELAY_WIRELESS, LOW);
    lcd.setCursor(12, 0);
    lcd.print("W:OFF");
  }

  // Control Buck Converter (IN3)
  if (voltage > MIN_VOLTAGE) {
    digitalWrite(RELAY_BUCK, HIGH);
    lcd.setCursor(12, 1);
    lcd.print("B:ON");
  } else {
    digitalWrite(RELAY_BUCK, LOW);
    lcd.setCursor(12, 1);
    lcd.print("B:OFF");
  }

  // Serial logging for debugging
  Serial.print("Voltage: "); Serial.print(voltage); Serial.print("V | ");
  Serial.print("Current: "); Serial.print(current); Serial.print("A | ");
  Serial.print("Wireless: "); Serial.print(digitalRead(RELAY_WIRELESS) ? "ON" : "OFF");
  Serial.print(" | Buck: "); Serial.println(digitalRead(RELAY_BUCK) ? "ON" : "OFF");

  delay(1000);  // Update every second
  
}