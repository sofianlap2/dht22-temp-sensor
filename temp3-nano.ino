#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// =====================
// OLED
// =====================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);

// =====================
// DHT22
// =====================
#define DHTPIN 4
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

// =====================
// FAN DRIVER
// =====================
#define INA_PIN 6
#define INB_PIN 7

// =====================
// SETTINGS
// =====================
const float TEMP_THRESHOLD = 30.0;

void setup()
{
  Serial.begin(9600);

  Serial.println("RF-NANO Climate Monitor");

  pinMode(INA_PIN, OUTPUT);
  pinMode(INB_PIN, OUTPUT);

  digitalWrite(INA_PIN, LOW);
  digitalWrite(INB_PIN, LOW);

  dht.begin();

  delay(500);

  Wire.begin();
  Wire.setClock(100000);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C))
  {
    Serial.println("OLED FAILED");

    while (1);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(2);
  display.setCursor(0, 20);
  display.println("OLED OK");
  display.display();

  delay(1000);
}

void loop()
{
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  if (isnan(humidity) || isnan(temperature))
  {
    Serial.println("DHT22 ERROR");

    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(0, 25);
    display.println("DHT22 Read Error");
    display.display();

    delay(2000);
    return;
  }

  bool fanOn = false;

  // =====================
  // FAN CONTROL
  // =====================
  if (temperature >= TEMP_THRESHOLD)
  {
    digitalWrite(INA_PIN, HIGH);
    digitalWrite(INB_PIN, LOW);

    fanOn = true;
  }
  else
  {
    digitalWrite(INA_PIN, LOW);
    digitalWrite(INB_PIN, LOW);

    fanOn = false;
  }

  // =====================
  // SERIAL OUTPUT
  // =====================
  Serial.print("Temp: ");
  Serial.print(temperature);
  Serial.print(" C  ");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.print("%  ");

  Serial.print("Fan: ");
  Serial.println(fanOn ? "ON" : "OFF");

  // =====================
  // OLED DISPLAY
  // =====================
  display.clearDisplay();

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("RF-NANO Climate");

  display.setTextSize(2);
  display.setCursor(0, 15);
  display.print(temperature, 1);
  display.print(" C");

  display.setTextSize(1);
  display.setCursor(0, 42);
  display.print("Humidity: ");
  display.print(humidity, 1);
  display.print("%");

  display.setCursor(0, 55);
  display.print("Fan: ");

  if (fanOn)
    display.print("ON");
  else
    display.print("OFF");

  display.display();

  delay(2000);
}