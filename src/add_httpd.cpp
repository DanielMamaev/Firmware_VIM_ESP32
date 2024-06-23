#include "esp_http_server.h"
#include "Arduino.h"
#include <SPIFFS.h>
#include "WiFiManager.h"

#include "eeprom_func.hpp"
#include "serial.hpp"
#include "sensors.hpp"

#include "FastLED.h"
#include <ArduinoJson.h>

extern byte hue;
extern byte saturation;
extern byte brightness;

extern String deviceName;

extern char chipid[13];

extern WiFiManager wm;

extern esp_err_t parse_get(httpd_req_t *req, char **obuf);
extern int parse_get_var(char *buf, const char *key, int def);

static esp_err_t led_handler(httpd_req_t *req)
{
    char *buf = NULL;

    if (parse_get(req, &buf) != ESP_OK)
    {
        return ESP_FAIL;
    }

    brightness = parse_get_var(buf, "brig", 0);
    FastLED.setBrightness(brightness);
    hue = parse_get_var(buf, "h", 0);
    saturation = parse_get_var(buf, "s", 0);
    show_all_settings();
    free(buf);

    save_settings_eeprom();
    show_all_settings();

    return httpd_resp_send(req, NULL, 0);
}

static esp_err_t get_led_params_handler(httpd_req_t *req)
{

    String response = "{\"brightness\": " + String(brightness) + "," +
                      "\"hue\": " + String(hue) + "," +
                      "\"saturation\": " + String(saturation) +
                      "}";
    Serial.println(response);
    httpd_resp_set_type(req, "text/json");
    return httpd_resp_send(req, response.c_str(), response.length());
}

static esp_err_t get_sensors_handler(httpd_req_t *req)
{
    float temp = get_temperature();

    String response = "{\"temp\": " + String(temp) + "}";

    httpd_resp_set_type(req, "text/json");
    return httpd_resp_send(req, response.c_str(), response.length());
}

static esp_err_t get_name_handler(httpd_req_t *req)
{   
    StaticJsonDocument<200> doc;
    doc["name"] = deviceName;
    doc["type"] = "VIM";
    doc["chip_id"] = String(chipid);
    String output;
    serializeJson(doc, output);
    
    return httpd_resp_send(req, output.c_str(), output.length());
}

static esp_err_t reset_wifi_handler(httpd_req_t *req)
{
    wm.resetSettings();
    delay(1000);
    ESP.restart();
}

static esp_err_t set_name_handler(httpd_req_t *req)
{
    char *buf = NULL;

    if (parse_get(req, &buf) != ESP_OK)
    {
        return ESP_FAIL;
    }

    String temp_name = String(buf);
    temp_name.replace("name=", "");
    deviceName = temp_name;

    saveDeviceNameToEEPROM(deviceName);
    free(buf);
    show_all_settings();

    return httpd_resp_send(req, NULL, 0);
}

static esp_err_t index_html_handler(httpd_req_t *req)
{
    // Open the requested file
    File file = SPIFFS.open("/index.html", "r");
    if (!file)
    {
        httpd_resp_send_404(req);
        return ESP_FAIL;
    }

    // Set the content type
    httpd_resp_set_type(req, "text/html");

    // Read the file and send its content
    char buffer[1024];
    while (file.available())
    {
        int len = file.readBytes(buffer, sizeof(buffer));
        httpd_resp_send_chunk(req, buffer, len);
    }
    httpd_resp_send_chunk(req, NULL, 0); // Signal end of response

    file.close();
    return ESP_OK;
}

static esp_err_t styles_css_handler(httpd_req_t *req)
{
    File file = SPIFFS.open("/styles.css", "r");
    if (!file)
    {
        httpd_resp_send_404(req);
        return ESP_FAIL;
    }

    httpd_resp_set_type(req, "text/css");

    char buffer[1024];
    while (file.available())
    {
        int len = file.readBytes(buffer, sizeof(buffer));
        httpd_resp_send_chunk(req, buffer, len);
    }
    httpd_resp_send_chunk(req, NULL, 0);

    file.close();
    return ESP_OK;
}

static esp_err_t script_js_handler(httpd_req_t *req)
{
    File file = SPIFFS.open("/script.js", "r");
    if (!file)
    {
        httpd_resp_send_404(req);
        return ESP_FAIL;
    }

    httpd_resp_set_type(req, "application/javascript");

    char buffer[1024];
    while (file.available())
    {
        int len = file.readBytes(buffer, sizeof(buffer));
        httpd_resp_send_chunk(req, buffer, len);
    }
    httpd_resp_send_chunk(req, NULL, 0);

    file.close();
    return ESP_OK;
}

httpd_uri_t index_html_uri = {
    .uri = "/settings",
    .method = HTTP_GET,
    .handler = index_html_handler,
    .user_ctx = NULL};

httpd_uri_t styles_css_uri = {
    .uri = "/styles.css",
    .method = HTTP_GET,
    .handler = styles_css_handler,
    .user_ctx = NULL};

httpd_uri_t script_js_uri = {
    .uri = "/script.js",
    .method = HTTP_GET,
    .handler = script_js_handler,
    .user_ctx = NULL};

httpd_uri_t reset_wifi_uri = {
    .uri = "/reset_wifi",
    .method = HTTP_GET,
    .handler = reset_wifi_handler,
    .user_ctx = NULL
#ifdef CONFIG_HTTPD_WS_SUPPORT
    ,
    .is_websocket = true,
    .handle_ws_control_frames = false,
    .supported_subprotocol = NULL
#endif
};

httpd_uri_t led_uri = {
    .uri = "/led",
    .method = HTTP_GET,
    .handler = led_handler,
    .user_ctx = NULL
#ifdef CONFIG_HTTPD_WS_SUPPORT
    ,
    .is_websocket = true,
    .handle_ws_control_frames = false,
    .supported_subprotocol = NULL
#endif
};

httpd_uri_t get_name_uri = {
    .uri = "/get_name",
    .method = HTTP_GET,
    .handler = get_name_handler,
    .user_ctx = NULL
#ifdef CONFIG_HTTPD_WS_SUPPORT
    ,
    .is_websocket = true,
    .handle_ws_control_frames = false,
    .supported_subprotocol = NULL
#endif
};

httpd_uri_t set_name_uri = {
    .uri = "/set_name",
    .method = HTTP_GET,
    .handler = set_name_handler,
    .user_ctx = NULL
#ifdef CONFIG_HTTPD_WS_SUPPORT
    ,
    .is_websocket = true,
    .handle_ws_control_frames = false,
    .supported_subprotocol = NULL
#endif
};

httpd_uri_t get_led_params_uri = {
    .uri = "/get_led_params",
    .method = HTTP_GET,
    .handler = get_led_params_handler,
    .user_ctx = NULL
#ifdef CONFIG_HTTPD_WS_SUPPORT
    ,
    .is_websocket = true,
    .handle_ws_control_frames = false,
    .supported_subprotocol = NULL
#endif
};

httpd_uri_t get_sensors_uri = {
    .uri = "/get_sensors",
    .method = HTTP_GET,
    .handler = get_sensors_handler,
    .user_ctx = NULL
#ifdef CONFIG_HTTPD_WS_SUPPORT
    ,
    .is_websocket = true,
    .handle_ws_control_frames = false,
    .supported_subprotocol = NULL
#endif
};

void registers(httpd_handle_t camera_httpd)
{
    httpd_register_uri_handler(camera_httpd, &index_html_uri);
    httpd_register_uri_handler(camera_httpd, &styles_css_uri);
    httpd_register_uri_handler(camera_httpd, &script_js_uri);
    httpd_register_uri_handler(camera_httpd, &led_uri);
    httpd_register_uri_handler(camera_httpd, &get_led_params_uri);
    httpd_register_uri_handler(camera_httpd, &get_sensors_uri);
    httpd_register_uri_handler(camera_httpd, &get_name_uri);
    httpd_register_uri_handler(camera_httpd, &set_name_uri);
    httpd_register_uri_handler(camera_httpd, &reset_wifi_uri);
}
