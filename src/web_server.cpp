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

extern byte flag_on_off_led;
extern byte flag_delay_leds;
extern int flash_delay, dark_delay;
extern unsigned long flash_delay_timer, dark_delay_timer;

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

// Name of device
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

// LEDs
void led_handler(void)
{
    brightness = web_server.arg("brig").toInt();
    setBrightness(brightness);
    hue = web_server.arg("h").toInt();
    saturation = web_server.arg("s").toInt();
    show_color(hue, saturation);
    show_all_settings();

    save_leds_params_eeprom();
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

void set_turn_led(void)
{
    byte res = web_server.arg("state").toInt();
    if (res == 1)
        setBrightness(brightness);
    else if (res == 0)
        setBrightness(0);

    web_server.send(200, "text/text", "OK");
}

void get_state_leds_handler(void)
{
    StaticJsonDocument<50> doc;
    doc["state"] = flag_on_off_led;
    String output;
    serializeJson(doc, output);

    web_server.send(200, "text/json", output);
}

void get_delay_leds_handler(void)
{
    StaticJsonDocument<50> doc;
    doc["flash_delay"] = flash_delay;
    doc["dark_delay"] = dark_delay;
    doc["state"] = flag_delay_leds;
    String output;
    serializeJson(doc, output);

    web_server.send(200, "text/json", output);
}

void set_delay_leds_handler(void)
{
    if (web_server.hasArg("state"))
    {
        flag_delay_leds = web_server.arg("state").toInt();

        setBrightness(brightness);

        flash_delay_timer = millis();
        dark_delay_timer = millis();
    }

    if (web_server.hasArg("flash_delay") && web_server.hasArg("dark_delay"))
    {
        flash_delay = web_server.arg("flash_delay").toInt();
        dark_delay = web_server.arg("dark_delay").toInt();
    }

    save_delay_leds_params();

    web_server.send(200, "text/text", "OK");
}

// Camera
void get_image_handler(void)
{
    if (!flag_on_off_led)
    {
        web_server.send(200, "image/jpeg", "");
        return;
    }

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

    // web_server.setContentLength(fb->len);
    // web_server.send(200, "image/jpeg", "");
    // web_server.sendContent((const char *)fb->buf, fb->len);
    web_server.send_P(200, "image/jpeg", (const char *)fb->buf, fb->len);

    esp_camera_fb_return(fb);
}

void set_resolution_handler(void)
{
    int id_resolution = web_server.arg("id").toInt();
    sensor_t *s = esp_camera_sensor_get();
    s->set_framesize(s, (framesize_t)id_resolution);

    show_all_settings();
    web_server.send(200, "text/text", "OK");
}

// Sensors
void get_sensors_handler(void)
{
    float temp = get_temperature();
    StaticJsonDocument<200> doc;
    doc["temp"] = temp;
    String output;
    serializeJson(doc, output);
    web_server.send(200, "text/json", output);
}

// Device
void reset_wifi_handler(void)
{
    wm.resetSettings();
    delay(1000);
    ESP.restart();
}

void restart_device_handler(void)
{
    delay(1000);
    web_server.send(200, "text/text", "OK");
    ESP.restart();
}

void registers(void)
{
    web_server.on("/", handle_root);
    web_server.on("/styles.css", handle_styles);
    web_server.on("/script.js", handle_script);

    web_server.on("/get_name", get_name_handler);
    web_server.on("/set_name", set_name_handler);

    web_server.on("/led", led_handler);
    web_server.on("/get_led_params", get_led_params_handler);
    web_server.on("/turn_leds", set_turn_led);
    web_server.on("/get_state_leds", get_state_leds_handler);
    web_server.on("/delay_leds", set_delay_leds_handler);
    web_server.on("/get_delay_leds", get_delay_leds_handler);

    web_server.on("/get_sensors", get_sensors_handler);

    web_server.on("/get_image", get_image_handler);
    web_server.on("/set_resolution", set_resolution_handler);

    web_server.on("/reset_wifi", reset_wifi_handler);
    web_server.on("/restart_device", restart_device_handler);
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
