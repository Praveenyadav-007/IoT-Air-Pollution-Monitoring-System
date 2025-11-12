/***************************************************
 * Project  : IoT Air Pollution Monitoring System
 * Board    : NodeMCU ESP8266
 * Sensors  : DHT11 (Temperature & Humidity), Gas Sensor (MQ-135 / MQ-2)
 * Display  : 16x2 I2C LCD
 * Cloud    : Blynk IoT Platform
 * Author   : [Your Name]
 * Version  : 1.0
 ***************************************************/

#define BLYNK_TEMPLATE_ID "TMPL3dcSPxefB"
#define BLYNK_TEMPLATE_NAME "air pollution"
#define BLYNK_AUTH_TOKEN "TrNoKsEKhJ9YS2KJNlNphDBuf4yFhuhj"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "ABCDE";
char pass[] = "123456789";

#define DHTPIN D4
#define DHTTYPE DHT11
#define GAS_SENSOR D5
#define RELAY D7

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);
BlynkTimer timer;

void readSensors();
void displayMessage(String line1, String line2);

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  displayMessage("AIR POLLUTION", "MONITORING SYSTEM");
  delay(2000);

  dht.begin();
  pinMode(GAS_SENSOR, INPUT);
  pinMode(RELAY, OUTPUT);
  digitalWrite(RELAY, HIGH);

  Blynk.begin(auth, ssid, pass);
  timer.setInterval(2000L, readSensors);

  displayMessage("Connecting WiFi", "");
  while (Blynk.connect() == false) {
    delay(100);
  }
  displayMessage("Connected!", "Monitoring...");
  delay(1500);
}

void loop() {
  Blynk.run();
  timer.run();
}

void readSensors() {
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  int gasState = digitalRead(GAS_SENSOR);

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println("°C");
  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println("%");
  Serial.print("Gas Sensor: ");
  Serial.println(gasState);

  Blynk.virtualWrite(V0, temperature);
  Blynk.virtualWrite(V1, gasState);
  Blynk.virtualWrite(V2, humidity);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Temp:");
  lcd.print(temperature);
  lcd.print("C");
  lcd.setCursor(0, 1);
  lcd.print("Hum:");
  lcd.print(humidity);
  lcd.print("%");
  delay(500);

  if (temperature > 34 || gasState == 0) {
    digitalWrite(RELAY, LOW);
    if (gasState == 0)
      displayMessage("GAS DETECTED!", "");
    else
      displayMessage("TEMP HIGH!", "");
  } else {
    digitalWrite(RELAY, HIGH);
  }
}

void displayMessage(String line1, String line2) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(line1);
  lcd.setCursor(0, 1);
  lcd.print(line2);
}
