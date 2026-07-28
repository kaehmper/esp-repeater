#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <DNSServer.h>
#include <ESP8266HTTPUpdateServer.h>
#include <EEPROM.h>
#include <lwip/napt.h>
#include <lwip/dns.h>

#include "web_ui.h"

// --- Configuration Constants ---
#define EEPROM_SIZE 512
#define EEPROM_MAGIC_NUMBER 0xA5
#define DNS_PORT 53
#define NAPT_PORT 1024

// Default AP Settings (Fallback / Setup Mode)
const char* DEFAULT_AP_SSID = "ESP-Repeater-Setup";
const char* DEFAULT_AP_PASS = ""; // Open network for easy setup

// --- Global Objects ---
ESP8266WebServer server(80);
DNSServer dnsServer;
ESP8266HTTPUpdateServer httpUpdater;

// --- State Variables ---
bool captivePortalMode = false;
bool naptEnabled = false;
unsigned long lastStatusUpdate = 0;

// --- Config Structure ---
struct AppConfig {
  uint8_t magic;
  char staSsid[32];
  char staPass[64];
  char apSsid[32];
  char apPass[64];
} config;

// --- Helper Functions ---
void loadConfig() {
  EEPROM.begin(EEPROM_SIZE);
  EEPROM.get(0, config);
  if (config.magic != EEPROM_MAGIC_NUMBER) {
    // Reset to defaults
    Serial.println("EEPROM not initialized, using defaults.");
    config.magic = EEPROM_MAGIC_NUMBER;
    strcpy(config.staSsid, "");
    strcpy(config.staPass, "");
    strcpy(config.apSsid, DEFAULT_AP_SSID);
    strcpy(config.apPass, DEFAULT_AP_PASS);
    EEPROM.put(0, config);
    EEPROM.commit();
  }
}

void saveConfig() {
  config.magic = EEPROM_MAGIC_NUMBER;
  EEPROM.put(0, config);
  EEPROM.commit();
}

void resetFactory() {
  config.magic = 0x00; // Invalidate
  EEPROM.put(0, config);
  EEPROM.commit();
  ESP.restart();
}

String formatUptime() {
  unsigned long seconds = millis() / 1000;
  int d = seconds / 86400;
  int h = (seconds % 86400) / 3600;
  int m = (seconds % 3600) / 60;
  int s = seconds % 60;
  char buf[32];
  snprintf(buf, sizeof(buf), "%dd %dh %dm %ds", d, h, m, s);
  return String(buf);
}

// --- Web Server Handlers ---
void handleRoot() {
  if (captivePortalMode && server.hostHeader() != "192.168.4.1") {
    // Redirect to captive portal IP if in setup mode
    server.sendHeader("Location", String("http://192.168.4.1/"), true);
    server.send(302, "text/plain", "");
    return;
  }
  server.send_P(200, "text/html", WEB_PAGE_HTML);
}

// Helper to escape double quotes for manual JSON creation
String escapeJsonString(const String& input) {
  String output = input;
  output.replace("\\", "\\\\");
  output.replace("\"", "\\\"");
  return output;
}

void handleApiStatus() {
  String json = "{";
  json += "\"uptime\":\"" + formatUptime() + "\",";
  json += "\"ram_free\":" + String(ESP.getFreeHeap() / 1024) + ",";

  json += "\"sta_connected\":" + String(WiFi.status() == WL_CONNECTED ? "true" : "false") + ",";
  json += "\"sta_ssid\":\"" + escapeJsonString(String(config.staSsid)) + "\",";
  json += "\"sta_ip\":\"" + WiFi.localIP().toString() + "\",";
  json += "\"sta_rssi\":" + String(WiFi.RSSI()) + ",";

  json += "\"ap_ssid\":\"" + escapeJsonString(String(config.apSsid)) + "\",";
  json += "\"ap_ip\":\"" + WiFi.softAPIP().toString() + "\",";
  json += "\"ap_clients\":" + String(WiFi.softAPgetStationNum()) + ",";
  json += "\"napt_enabled\":" + String(naptEnabled ? "true" : "false");
  json += "}";
  server.send(200, "application/json", json);
}

void handleApiConfig() {
  String json = "{";
  json += "\"sta_ssid\":\"" + escapeJsonString(String(config.staSsid)) + "\",";
  json += "\"ap_ssid\":\"" + escapeJsonString(String(config.apSsid)) + "\"";
  // Don't send passwords over API
  json += "}";
  server.send(200, "application/json", json);
}

void handleApiScan() {
  int n = WiFi.scanNetworks();
  String json = "[";
  for (int i = 0; i < n; ++i) {
    if (i > 0) json += ",";
    json += "{";
    json += "\"ssid\":\"" + escapeJsonString(WiFi.SSID(i)) + "\",";
    json += "\"rssi\":" + String(WiFi.RSSI(i)) + ",";
    json += "\"enc\":" + String(WiFi.encryptionType(i) == ENC_TYPE_NONE ? "false" : "true");
    json += "}";
  }
  json += "]";
  server.send(200, "application/json", json);
}

void handleApiSave() {
  if (server.hasArg("sta_ssid")) {
    strncpy(config.staSsid, server.arg("sta_ssid").c_str(), sizeof(config.staSsid) - 1);
    config.staSsid[sizeof(config.staSsid) - 1] = '\0';
  }
  if (server.hasArg("sta_pass")) {
    strncpy(config.staPass, server.arg("sta_pass").c_str(), sizeof(config.staPass) - 1);
    config.staPass[sizeof(config.staPass) - 1] = '\0';
  }
  if (server.hasArg("ap_ssid")) {
    strncpy(config.apSsid, server.arg("ap_ssid").c_str(), sizeof(config.apSsid) - 1);
    config.apSsid[sizeof(config.apSsid) - 1] = '\0';
  }
  if (server.hasArg("ap_pass")) {
    strncpy(config.apPass, server.arg("ap_pass").c_str(), sizeof(config.apPass) - 1);
    config.apPass[sizeof(config.apPass) - 1] = '\0';
  }

  saveConfig();
  server.send(200, "text/plain", "OK");

  delay(1000);
  ESP.restart();
}

void handleApiReboot() {
  server.send(200, "text/plain", "OK");
  delay(1000);
  ESP.restart();
}

void handleApiReset() {
  server.send(200, "text/plain", "OK");
  delay(500);
  resetFactory();
}

void handleNotFound() {
  if (captivePortalMode) {
    server.sendHeader("Location", String("http://192.168.4.1/"), true);
    server.send(302, "text/plain", "");
    return;
  }
  server.send(404, "text/plain", "404: Not found");
}


// --- Main Setup ---
void setup() {
  Serial.begin(115200);
  Serial.println("\n\n--- ESP8266 NAT Repeater Starting ---");

  loadConfig();

  // Try to connect to STA if configured
  if (strlen(config.staSsid) > 0) {
    Serial.printf("Connecting to STA: %s\n", config.staSsid);
    WiFi.mode(WIFI_AP_STA);
    WiFi.begin(config.staSsid, config.staPass);

    // Wait for connection with timeout
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 20) { // 10 seconds timeout
      delay(500);
      Serial.print(".");
      attempts++;
    }
    Serial.println();

    if (WiFi.status() == WL_CONNECTED) {
      Serial.println("STA Connected!");
      Serial.print("IP Address: ");
      Serial.println(WiFi.localIP());
      captivePortalMode = false;
    } else {
      Serial.println("STA Connection Failed. Entering Setup/Captive Portal mode.");
      captivePortalMode = true;
    }
  } else {
    Serial.println("No STA configured. Entering Setup/Captive Portal mode.");
    WiFi.mode(WIFI_AP_STA); // Still AP_STA to allow scanning
    captivePortalMode = true;
  }

  // Configure SoftAP
  Serial.printf("Configuring SoftAP: %s\n", config.apSsid);
  if (strlen(config.apPass) > 0) {
    WiFi.softAP(config.apSsid, config.apPass);
  } else {
    WiFi.softAP(config.apSsid); // Open network
  }

  Serial.print("SoftAP IP: ");
  Serial.println(WiFi.softAPIP());

  // Setup DNS Server for Captive Portal (Only redirects if in captive mode, otherwise normal DNS)
  if (captivePortalMode) {
    dnsServer.start(DNS_PORT, "*", WiFi.softAPIP());
    Serial.println("Captive Portal DNS Server started.");
  }

  // Setup Web Server Routes
  server.on("/", handleRoot);
  server.on("/api/status", handleApiStatus);
  server.on("/api/config", handleApiConfig);
  server.on("/api/scan", handleApiScan);
  server.on("/api/save", HTTP_POST, handleApiSave);
  server.on("/api/reboot", HTTP_POST, handleApiReboot);
  server.on("/api/reset", HTTP_POST, handleApiReset);

  server.onNotFound(handleNotFound);

  // Setup OTA Updater
  httpUpdater.setup(&server);

  server.begin();
  Serial.println("Web server started.");

  // Enable LwIP NAPT if STA connected
  if (WiFi.status() == WL_CONNECTED) {
    err_t ret = ip_napt_init(NAPT_PORT, 64);
    if (ret == ERR_OK) {
      ret = ip_napt_enable_no(SOFTAP_IF, 1);
      if (ret == ERR_OK) {
        naptEnabled = true;
        Serial.println("NAPT routing enabled successfully.");
      } else {
        Serial.printf("Failed to enable NAPT: %d\n", ret);
      }
    } else {
      Serial.printf("Failed to init NAPT: %d\n", ret);
    }
  }
}

// --- Main Loop ---
void loop() {
  if (captivePortalMode) {
    dnsServer.processNextRequest();
  }
  server.handleClient();

  // Non-blocking status reporting (every 60s)
  if (millis() - lastStatusUpdate > 60000) {
    lastStatusUpdate = millis();
    if (WiFi.status() != WL_CONNECTED && !captivePortalMode && strlen(config.staSsid) > 0) {
      // Basic auto-reconnect handling handled by ESP8266 core usually, but good to log
      Serial.println("STA connection lost...");
    }
  }
}
