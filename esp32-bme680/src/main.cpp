#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME680.h>

#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>

#define SEALEVELPRESSURE_HPA (1013.25)

#define TFT_CS   5
#define TFT_DC   16
#define TFT_RST  23
#define TFT_MOSI 19
#define TFT_SCLK 18
#define TFT_BL   4

Adafruit_BME680 bme; // Create BME680 object
/**
 * @brief TFT display instance using ST7789 driver
 * 
 * Initializes ST7789 TFT display with SPI interface using specified pins:
 * @param TFT_CS - Chip Select pin
 * @param TFT_DC - Data/Command pin
 * @param TFT_MOSI - SPI MOSI pin
 * @param TFT_SCLK - SPI Clock pin 
 * @param TFT_RST - Reset pin
 */
Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_MOSI, TFT_SCLK, TFT_RST);

void setup() {
  Serial.begin(115200);
  while(!Serial) delay(100);   // Wait for serial console to open

  Serial.println(F("BME680 test"));

  // Initialize display
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH); // Turn on backlight
  tft.init(135, 240); // 1.14" IPS LCD: 240x135 pixels
  tft.setRotation(3); // Landscape mode
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextWrap(true);
  tft.setTextSize(2);
  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(0, 0);
  tft.println("BME680 Sensor");

  if (!bme.begin()) {
    Serial.println("Could not find a valid BME680 sensor, check wiring!");
    tft.setTextColor(ST77XX_RED);
    tft.setCursor(0, 30);
    tft.println("Sensor not found!");
    while (1);
  }

  // Set up oversampling and filter initialization
  bme.setTemperatureOversampling(BME680_OS_8X);
  bme.setHumidityOversampling(BME680_OS_2X);
  bme.setPressureOversampling(BME680_OS_4X);
  bme.setIIRFilterSize(BME680_FILTER_SIZE_3);
  bme.setGasHeater(320, 150); // 320*C for 150 ms
}

void loop() {
  if (!bme.performReading()) {
    Serial.println("Failed to perform reading :(");
    tft.setTextColor(ST77XX_RED);
    tft.setCursor(0, 30);
    tft.println("Read error!");
    return;
  }

  Serial.print("Temperature = ");
  Serial.print(bme.temperature);
  Serial.println(" *C");

  Serial.print("Pressure = ");
  Serial.print(bme.pressure / 100.0);
  Serial.println(" hPa");

  Serial.print("Humidity = ");
  Serial.print(bme.humidity);
  Serial.println(" %");

  Serial.print("Gas = ");
  Serial.print(bme.gas_resistance / 1000.0);
  Serial.println(" KOhms");

  Serial.println();

  // Display sensor readings on LCD
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(0, 0);
  tft.println("BME680 Sensor");
  tft.setTextColor(ST77XX_CYAN);
  tft.setCursor(0, 30);
  tft.printf("Temp: %.2f C\n", bme.temperature);
  tft.setTextColor(ST77XX_YELLOW);
  tft.printf("Press: %.2f hPa\n", bme.pressure / 100.0);
  tft.setTextColor(ST77XX_GREEN);
  tft.printf("Hum: %.2f %%\n", bme.humidity);
  tft.setTextColor(ST77XX_MAGENTA);
  tft.printf("Gas: %.2f kOhms\n", bme.gas_resistance / 1000.0);

  delay(5000);
}