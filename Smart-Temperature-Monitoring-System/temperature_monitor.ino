
#include <LiquidCrystal.h>

// LCD pin configuration
// RS, EN, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// Hardware pin configuration
const int temperaturePin = A0;
const int buzzerPin = 8;

// Temperature alert threshold
const float temperatureLimit = 30.0;

// Variables
float temperatureCelsius = 0.0;
int sensorValue = 0;
float voltage = 0.0;

void setup() {

  // Initialize LCD
  lcd.begin(16, 2);

  // Configure buzzer as output
  pinMode(buzzerPin, OUTPUT);

  // Initialize serial communication
  Serial.begin(9600);

  // Startup message
  lcd.setCursor(0, 0);
  lcd.print("Temperature");
  lcd.setCursor(0, 1);
  lcd.print("Monitoring Sys");

  delay(2000);
  lcd.clear();

  Serial.println("Temperature Monitoring System");
  Serial.println("------------------------------");
}

void loop() {

  // Read analog value from LM35
  sensorValue = analogRead(temperaturePin);

  // Convert ADC reading into voltage
  voltage = sensorValue * (5.0 / 1023.0);

  // Convert voltage into temperature
  // LM35 output: 10mV per degree Celsius
  temperatureCelsius = voltage * 100.0;

  // Display temperature on LCD
  lcd.setCursor(0, 0);
  lcd.print("Temperature:");

  lcd.setCursor(0, 1);
  lcd.print(temperatureCelsius, 1);
  lcd.print((char)223);
  lcd.print("C       ");

  // Display reading on Serial Monitor
  Serial.print("Temperature: ");
  Serial.print(temperatureCelsius, 1);
  Serial.println(" C");

  // Check temperature threshold
  if (temperatureCelsius >= temperatureLimit) {

    digitalWrite(buzzerPin, HIGH);

    Serial.println("WARNING: High Temperature!");

  } else {

    digitalWrite(buzzerPin, LOW);

  }

  // Wait before next reading
  delay(1000);
}
