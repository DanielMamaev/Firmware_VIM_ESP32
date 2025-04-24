#include <WebServer.h>
#include <FS.h>
#include <SPIFFS.h>
#include <ArduinoJson.h>
#include "WiFiManager.h"
#include "esp_camera.h"
#include "MyHTTPUpdateServer.h"

#include "eeprom_func.hpp"
#include "serial.hpp"
#include "sensors.hpp"
#include "camera.hpp"

#include "leds.hpp"

WebServer web_server(80);
extern WiFiManager wm;

HTTPUpdateServer httpUpdater;

extern byte hue;
extern byte saturation;
extern byte brightness;

extern String deviceName;

extern char chipid[13];

void handle_root(void)
{
    File file = SPIFFS.open("/index.html", "r");
    if (!file)
    {
        web_server.send(404, "text/plain", "File not found");
        return;
    }

    web_server.streamFile(file, "text/html");
    file.close();
}

void handle_styles(void)
{
    File file = SPIFFS.open("/styles.css", "r");
    if (!file)
    {
        web_server.send(404, "text/plain", "File not found");
        return;
    }

    web_server.streamFile(file, "text/css");
    file.close();
}

void handle_script(void)
{
    File file = SPIFFS.open("/script.js", "r");
    if (!file)
    {
        web_server.send(404, "text/plain", "File not found");
        return;
    }

    web_server.streamFile(file, "text/plain");
    file.close();
}

void reset_wifi_handler(void)
{
    wm.resetSettings();
    delay(1000);
    ESP.restart();
}

void led_handler(void)
{
    brightness = web_server.arg("brig").toInt();
    FastLED.setBrightness(brightness);
    hue = web_server.arg("h").toInt();
    saturation = web_server.arg("s").toInt();
    show_color(hue, saturation);
    show_all_settings();

    save_settings_eeprom();
    show_all_settings();

    web_server.send(200, "text/text", "OK");
}

void get_name_handler(void)
{
    StaticJsonDocument<200> doc;
    doc["name"] = deviceName;
    doc["type"] = "VIM";
    doc["chip_id"] = String(chipid);
    String output;
    serializeJson(doc, output);

    web_server.send(200, "text/json", output);
}

void set_name_handler(void)
{
    deviceName = web_server.arg("name");
    saveDeviceNameToEEPROM(deviceName);
    show_all_settings();
    web_server.send(200, "text/text", "OK");
}

void set_resolution_handler(void)
{
    int id_resolution = web_server.arg("id").toInt();
    sensor_t *s = esp_camera_sensor_get();
    s->set_framesize(s, (framesize_t)id_resolution);

    show_all_settings();
    web_server.send(200, "text/text", "OK");
}

void get_led_params_handler(void)
{
    StaticJsonDocument<200> doc;
    doc["brightness"] = brightness;
    doc["hue"] = hue;
    doc["saturation"] = saturation;
    String output;
    serializeJson(doc, output);

    web_server.send(200, "text/json", output);
}

void get_sensors_handler(void)
{
    float temp = get_temperature();
    StaticJsonDocument<200> doc;
    doc["temp"] = temp;
    String output;
    serializeJson(doc, output);
    web_server.send(200, "text/json", output);
}

void get_image_handler(void)
{
    camera_fb_t *fb = esp_camera_fb_get();
    if (!fb)
    {
        Serial.println("Camera capture failed");

        esp_camera_fb_return(fb);

        camera_reinit();

        fb = esp_camera_fb_get();
        if (!fb)
        {
            Serial.println("Camera capture failed x2");
            web_server.send(500, "text/plain", "Camera capture failed");
            return;
        }
    }

    web_server.setContentLength(fb->len);
    web_server.send(200, "image/jpeg", "");
    web_server.sendContent((const char*)fb->buf, fb->len);
    // web_server.send_P(200, "image/jpeg", (const char *)fb->buf, fb->len);
    esp_camera_fb_return(fb);
}

void registers(void)
{
    web_server.on("/", handle_root);
    web_server.on("/styles.css", handle_styles);
    web_server.on("/script.js", handle_script);

    web_server.on("/reset_wifi", reset_wifi_handler);
    web_server.on("/led", led_handler);
    web_server.on("/get_name", get_name_handler);
    web_server.on("/set_name", set_name_handler);
    web_server.on("/get_led_params", get_led_params_handler);
    web_server.on("/get_sensors", get_sensors_handler);
    web_server.on("/get_image", get_image_handler);
    web_server.on("/set_resolution", set_resolution_handler);
}

void web_server_init(void)
{
    if (!SPIFFS.begin(true))
    {
        Serial.println("An error has occurred while mounting SPIFFS");
        return;
    }
    registers();

    httpUpdater.setup(&web_server);
    
    web_server.begin();
}

void web_server_loop(void)
{
    web_server.handleClient();
}