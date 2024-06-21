#include "Arduino.h"
#include <SPIFFS.h>

#include "esp_camera.h"
#include <WiFi.h>

#include "FastLED.h"
#define NUM_LEDS 16
#define CURRENT_LIMIT 500
#define LED_PIN 14
CRGB leds[NUM_LEDS];

#include "WiFiManager.h"
WiFiManager wm;

#include "EEPROM.h"
#define EEPROM_SIZE 64

byte h = 0;
byte s = 0;
byte v = 255;
byte brightness = 100;

#include "OneWire.h"
#include "DallasTemperature.h"
#define OW_PIN 15
OneWire oneWire(OW_PIN);
DallasTemperature sensors(&oneWire);

float temp = 0.0f;

String deviceName;

#define CAMERA_MODEL_AI_THINKER // Has PSRAM
#include "camera_pins.h"

// -------------- init functions
void startCameraServer();
void setupLedFlash(int pin);

void show_color(void);

void read_settings_eeprom(void);
void save_settings_eeprom(void);

void serial_cmd(void);
void show_all_settings(void);

void measure_sensors(void);

String readDeviceNameFromEEPROM();
void saveDeviceNameToEEPROM(String);

// --------------

void setup()
{
  Serial.begin(115200);
  Serial.setDebugOutput(true);
  Serial.println();

  if (!EEPROM.begin(EEPROM_SIZE))
  {
    Serial.println("Failed to initialise EEPROM");
    delay(2000);
    ESP.restart();
  }

  read_settings_eeprom();

  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sccb_sda = SIOD_GPIO_NUM;
  config.pin_sccb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.frame_size = FRAMESIZE_UXGA;
  config.pixel_format = PIXFORMAT_JPEG; // for streaming
  config.grab_mode = CAMERA_GRAB_WHEN_EMPTY;
  config.fb_location = CAMERA_FB_IN_PSRAM;
  config.jpeg_quality = 12;
  config.fb_count = 1;

  if (config.pixel_format == PIXFORMAT_JPEG)
  {
    if (psramFound())
    {
      config.jpeg_quality = 10;
      config.fb_count = 2;
      config.grab_mode = CAMERA_GRAB_LATEST;
    }
  }

  // camera init
  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK)
  {
    Serial.printf("Camera init failed with error 0x%x", err);
    return;
  }

  sensor_t *s = esp_camera_sensor_get();
  // initial sensors are flipped vertically and colors are a bit saturated
  if (s->id.PID == OV3660_PID)
  {
    s->set_vflip(s, 1);       // flip it back
    s->set_brightness(s, 1);  // up the brightness just a bit
    s->set_saturation(s, -2); // lower the saturation
  }

  // Setup LED FLash if LED pin is defined in camera_pins.h
#if defined(LED_GPIO_NUM)
  setupLedFlash(LED_GPIO_NUM);
#endif

  wm.autoConnect("ESP_INCLI", "password");

  startCameraServer();

  Serial.print("Camera Ready! Use 'http://");
  Serial.print(WiFi.localIP());
  Serial.println("' to connect");

  FastLED.addLeds<WS2812, LED_PIN, GRB>(leds, NUM_LEDS);
  FastLED.setCorrection(TypicalLEDStrip);
  if (CURRENT_LIMIT > 0)
    FastLED.setMaxPowerInVoltsAndMilliamps(5, CURRENT_LIMIT);
  FastLED.setBrightness(brightness);
  FastLED.clear();
  show_color();
  FastLED.show();

  sensors.begin();

  deviceName = readDeviceNameFromEEPROM();
  Serial.print("Device Name: ");
  Serial.println(deviceName);

   if (!SPIFFS.begin(true)) {
        Serial.println("An error has occurred while mounting SPIFFS");
        return;
    }
}

void loop()
{
  serial_cmd();

  show_color();
}

// -------------- functions LEDS
void show_color(void)
{
  for (int i = 0; i < NUM_LEDS; i++)
  {
    leds[i] = CHSV(h, s, v);
  }
  FastLED.show();
}

// -------------- function SERIAL
void serial_cmd(void)
{
  String help = "\
  ip - show ip address\n\
  show_all - show all settings\n\
  reset_wifi - reset wifi settings\n\
  name [name] - set name device. For example - name qwerty\n\
  b[num] - set brightness 0-255. For example b100\n\
  h[num] - set hue 0-255. For example b100\n\
  s[num] - set saturation 0-255. For example s100\n\
  ";

  if (Serial.available())
  {
    String data = Serial.readString();
    Serial.println(data);

    if (data.equals("help"))
    {
      Serial.println(help);
    }
    else if (data.startsWith("name "))
    {
      data.replace("name ", "");
      deviceName = data;
      saveDeviceNameToEEPROM(deviceName);
    }
    else if (data.equals("show_all"))
    {
      show_all_settings();
    }
    else if (data.equals("ip"))
    {
      Serial.println(WiFi.localIP());
    }
    else if (data.equals("reset_wifi"))
    {
      wm.resetSettings();
      ESP.restart();
    }
    else if (data.startsWith("b"))
    {
      data.replace("b", "");
      brightness = data.toInt();
      FastLED.setBrightness(brightness);
    }
    else if (data.startsWith("h"))
    {
      data.replace("h", "");
      h = data.toInt();
      FastLED.clear();
    }
    else if (data.startsWith("s"))
    {
      data.replace("s", "");
      s = data.toInt();
      FastLED.clear();
    }
    else {
      Serial.println("Invalid command");
    }

    save_settings_eeprom();
  }
}

void show_all_settings(void){
  Serial.print("IP - ");
  Serial.println(WiFi.localIP());
  Serial.println("Name - " + deviceName);
  Serial.printf("Color: Hue - %d, Saturation - %d, Brightness - %d\n", h, s, brightness);
  Serial.println("Temperature - " + String(temp));
}
// -------------- functions EEPROM
void save_settings_eeprom(void)
{
  EEPROM.write(0, h);
  EEPROM.write(1, s);
  EEPROM.write(2, brightness);
  EEPROM.commit();
  delay(100);
}

void read_settings_eeprom(void)
{
  h = EEPROM.read(0);
  s = EEPROM.read(1);
  brightness = EEPROM.read(2);
}

void saveDeviceNameToEEPROM(String deviceName)
{
  // Сохраняем строку посимвольно.
  for (int i = 0; i < 10; i++)
  {
    if (i < deviceName.length())
    {
      EEPROM.write(10 + i, deviceName[i]);
    }
    else
    {
      EEPROM.write(10 + i, 0); // Записываем нулевые символы для окончания строки.
    }
  }

  // Коммитим изменения.
  EEPROM.commit();
  delay(100);
}

String readDeviceNameFromEEPROM()
{
  char deviceName[11];
  for (int i = 0; i < 10; i++)
  {
    deviceName[i] = EEPROM.read(10 + i);
  }
  deviceName[10] = '\0'; // Завершаем строку нулевым символом.

  return String(deviceName);
}

// -------------- functions SENSORS
void measure_sensors(void)
{
  sensors.requestTemperatures();
  temp = sensors.getTempCByIndex(0);
  // Serial.print("Temperature: ");
  // Serial.println(temp);
}
