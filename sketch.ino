
#include <OneWire.h>
#include <DallasTemperature.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// 1. Define ESP32 pins
#define ONE_WIRE_BUS 15
#define LED_PIN 5
#define BUZZER_PIN 16

// 2. Set OLED display dimensions
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

// 3. Create sensor and display objects
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

// 4. Set temperature threshold
const float TEMP_LIMIT = 35.0;

void setup() {

  // Start Serial Monitor
  Serial.begin(115200);

  // Set LED and buzzer as outputs
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  // Initially switch OFF LED and buzzer
  digitalWrite(LED_PIN, LOW);
  noTone(BUZZER_PIN);

  // Start temperature sensor
  sensors.begin();

  // Start I2C communication
  Wire.begin(21, 22);

  // Initialize OLED display
  if (!display.begin(
        SSD1306_SWITCHCAPVCC, 0x3C)) {

    Serial.println("OLED not found!");
    while (true) {
      delay(100);
    }
  }

  // Display startup message
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(10, 20);
  display.println("Smart Temperature");
  display.setCursor(30, 35);
  display.println("Monitoring");
  display.display();

  delay(2000);
}

void loop() {

  // 1. Request temperature reading
  sensors.requestTemperatures();

  // 2. Read temperature in Celsius
  float temperature =
    sensors.getTempCByIndex(0);

  // 3. Check whether sensor is connected
  if (temperature == DEVICE_DISCONNECTED_C) {

    Serial.println("Sensor error!");

    display.clearDisplay();
    display.setCursor(10, 25);
    display.println("Sensor Error!");
    display.display();

    digitalWrite(LED_PIN, LOW);
    noTone(BUZZER_PIN);

    delay(1000);
    return;
  }

  // 4. Print temperature in Serial Monitor
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  // 5. Display temperature on OLED
  display.clearDisplay();

  display.setTextSize(1);
  display.setCursor(0, 5);
  display.println("TEMPERATURE MONITOR");

  display.setTextSize(2);
  display.setCursor(10, 25);
  display.print(temperature, 1);
  display.println(" C");

  // 6. Check temperature limit
  if (temperature > TEMP_LIMIT) {

    digitalWrite(LED_PIN, HIGH);

    tone(BUZZER_PIN, 2000);

    display.setTextSize(1);
    display.setCursor(10, 50);
    display.println("WARNING: HIGH TEMP!");

    Serial.println("ALERT: Temperature HIGH!");

  } else {

    digitalWrite(LED_PIN, LOW);

    noTone(BUZZER_PIN);

    display.setTextSize(1);
    display.setCursor(25, 50);
    display.println("Temperature Normal");

  }

  // 7. Update OLED display
  display.display();

  // Wait for one second
  delay(1000);
}
