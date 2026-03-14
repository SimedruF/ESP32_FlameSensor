/*
  ESP32 Flame Sensor (KY-026) Monitor
  - WiFiWebManager for WiFi connectivity
  - Web-based real-time monitoring
  - FreeRTOS task for sensor reading
  - heartbeat LED
  - alarm output on GPIO23

  Hardware:
  - KY-026 Flame Sensor A0 -> GPIO34 (ADC1_CH6)
  - KY-026 Flame Sensor D0 -> GPIO32 (digital input)
  - Alarm output (LED/relay) -> GPIO23
  - Heartbeat LED -> GPIO18
*/

#include <Arduino.h>
#include <WiFiWebManager.h>
#include <WebPages.h>
#include <esp_chip_info.h>
#include <esp_system.h>
#include <esp_efuse.h>

// KY-026 Flame Sensor pins
static const int FLAME_A0_PIN = 34;    // A0 analog output (ADC1_CH6, compatible with Wi-Fi)
static const int FLAME_D0_PIN = 32;    // D0 digital output (LOW when flame detected)

// Control pins
static const int ALARM_PIN = 23;       // Alarm output (LED/relay)
static const int HEARTBEAT_PIN = 18;   // Status LED

// WiFiWebManager instance
WiFiWebManager wifiManager("ESP32_FlameSensor", "12345678");

// Shared data between tasks
volatile int g_flameAnalog = 0;        // A0 analog value (0-4095)
volatile bool g_flameDigital = false;  // D0 digital state (true = flame detected)
volatile bool g_alarmActive = false;   // Alarm state
portMUX_TYPE g_mux = portMUX_INITIALIZER_UNLOCKED;

// History buffer for chart (last 50 samples)
#define HISTORY_SIZE 50
int analogHistory[HISTORY_SIZE];
int historyIndex = 0;

// FreeRTOS Tasks

void taskFlameSensor(void* parameter)
{
  (void)parameter;

  const int samples = 16;

  while (true)
  {
    // Read analog value (A0) with averaging
    uint32_t sum = 0;
    for (int i = 0; i < samples; ++i)
    {
      sum += analogRead(FLAME_A0_PIN);
      vTaskDelay(pdMS_TO_TICKS(10));
    }
    int avgAnalog = static_cast<int>(sum / samples);

    // Read digital value (D0) - LOW when flame detected
    bool digitalState = (digitalRead(FLAME_D0_PIN) == LOW);

    // Update history buffer
    analogHistory[historyIndex] = avgAnalog;
    historyIndex = (historyIndex + 1) % HISTORY_SIZE;

    // Update shared variables
    portENTER_CRITICAL(&g_mux);
    g_flameAnalog = avgAnalog;
    g_flameDigital = digitalState;
    portEXIT_CRITICAL(&g_mux);

    vTaskDelay(pdMS_TO_TICKS(200));
  }
}

void taskHeartbeat(void* parameter)
{
  (void)parameter;

  bool state = false;
  while (true)
  {
    state = !state;
    digitalWrite(HEARTBEAT_PIN, state ? HIGH : LOW);
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

// Web Server Handlers

void handleRoot(WebServer& server)
{
  server.send_P(200, "text/html", htmlPage);
}

void handleData(WebServer& server)
{
  int analogValue;
  bool digitalValue;
  bool alarmState;

  portENTER_CRITICAL(&g_mux);
  analogValue = g_flameAnalog;
  digitalValue = g_flameDigital;
  alarmState = g_alarmActive;
  portEXIT_CRITICAL(&g_mux);

  // Build history array for chart
  String historyJson = "[";
  for (int i = 0; i < HISTORY_SIZE; i++) {
    if (i > 0) historyJson += ",";
    historyJson += String(analogHistory[i]);
  }
  historyJson += "]";

  String json = "{";
  json += "\"flame_a0\":" + String(analogValue) + ",";
  json += "\"flame_detected\":" + String(digitalValue ? "true" : "false") + ",";
  json += "\"alarm\":" + String(alarmState ? "true" : "false") + ",";
  json += "\"history\":" + historyJson;
  json += "}";

  server.send(200, "application/json", json);
}

void handleApiStatus(WebServer& server)
{
  int analogValue;
  bool digitalValue;
  bool alarmState;

  portENTER_CRITICAL(&g_mux);
  analogValue = g_flameAnalog;
  digitalValue = g_flameDigital;
  alarmState = g_alarmActive;
  portEXIT_CRITICAL(&g_mux);

  String json = "{";
  json += "\"device\":\"esp32-flame-sensor\",";
  json += "\"ip\":\"" + wifiManager.getIPAddress() + "\",";
  json += "\"flame_a0\":" + String(analogValue) + ",";
  json += "\"flame_d0\":" + String(digitalValue ? "true" : "false") + ",";
  json += "\"flame_detected\":" + String(digitalValue ? "true" : "false") + ",";
  json += "\"alarm\":" + String(alarmState ? "true" : "false") + ",";
  json += "\"uptime_ms\":" + String(millis());
  json += "}";

  server.send(200, "application/json", json);
}

void handleApiAlarm(WebServer& server)
{
  if (!server.hasArg("state"))
  {
    server.send(400, "application/json", "{\"error\":\"missing state arg\"}");
    return;
  }

  bool newState = (server.arg("state") == "1");
  digitalWrite(ALARM_PIN, newState ? HIGH : LOW);

  portENTER_CRITICAL(&g_mux);
  g_alarmActive = newState;
  portEXIT_CRITICAL(&g_mux);

  server.send(200, "application/json", "{\"ok\":true}");
}

void handleBoardInfo(WebServer& server)
{
  // Get chip information
  esp_chip_info_t chip_info;
  esp_chip_info(&chip_info);
  
  // Get MAC address
  uint8_t mac[6];
  esp_efuse_mac_get_default(mac);
  char macStr[18];
  sprintf(macStr, "%02X:%02X:%02X:%02X:%02X:%02X", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
  
  // Get reset reason
  String resetReason;
  switch (esp_reset_reason()) {
    case ESP_RST_UNKNOWN: resetReason = "Unknown"; break;
    case ESP_RST_POWERON: resetReason = "Power On"; break;
    case ESP_RST_EXT: resetReason = "External Pin"; break;
    case ESP_RST_SW: resetReason = "Software Reset"; break;
    case ESP_RST_PANIC: resetReason = "Exception/Panic"; break;
    case ESP_RST_INT_WDT: resetReason = "Interrupt Watchdog"; break;
    case ESP_RST_TASK_WDT: resetReason = "Task Watchdog"; break;
    case ESP_RST_WDT: resetReason = "Other Watchdog"; break;
    case ESP_RST_DEEPSLEEP: resetReason = "Deep Sleep"; break;
    case ESP_RST_BROWNOUT: resetReason = "Brownout"; break;
    case ESP_RST_SDIO: resetReason = "SDIO"; break;
    default: resetReason = "Unknown"; break;
  }
  
  // Get chip model
  String chipModel;
  switch(chip_info.model) {
    case CHIP_ESP32: chipModel = "ESP32"; break;
    case CHIP_ESP32S2: chipModel = "ESP32-S2"; break;
    case CHIP_ESP32S3: chipModel = "ESP32-S3"; break;
    case CHIP_ESP32C3: chipModel = "ESP32-C3"; break;
    case CHIP_ESP32H2: chipModel = "ESP32-H2"; break;
    default: chipModel = "Unknown ESP32"; break;
  }
  
  // Build JSON response
  String json = "{";
  json += "\"chip_model\":\"" + chipModel + "\",";
  json += "\"chip_revision\":" + String(chip_info.revision) + ",";
  json += "\"cpu_cores\":" + String(chip_info.cores) + ",";
  json += "\"cpu_freq\":" + String(ESP.getCpuFreqMHz()) + ",";
  json += "\"flash_size\":" + String(ESP.getFlashChipSize()) + ",";
  json += "\"psram_size\":" + String(ESP.getPsramSize()) + ",";
  json += "\"free_heap\":" + String(ESP.getFreeHeap()) + ",";
  json += "\"min_free_heap\":" + String(ESP.getMinFreeHeap()) + ",";
  json += "\"sdk_version\":\"" + String(ESP.getSdkVersion()) + "\",";
  json += "\"mac_address\":\"" + String(macStr) + "\",";
  json += "\"uptime_ms\":" + String(millis()) + ",";
  json += "\"reset_reason\":\"" + resetReason + "\",";
  json += "\"sketch_size\":" + String(ESP.getSketchSize()) + ",";
  json += "\"free_sketch_space\":" + String(ESP.getFreeSketchSpace()) + ",";
  json += "\"sketch_md5\":\"" + String(ESP.getSketchMD5()) + "\"";
  json += "}";
  
  server.send(200, "application/json", json);
}

void setup()
{
  Serial.begin(115200);
  delay(300);
  Serial.println("\n=== ESP32 Flame Sensor Monitor ===");

  // Initialize history buffer
  for (int i = 0; i < HISTORY_SIZE; i++) {
    analogHistory[i] = 0;
  }

  // Configure pins
  pinMode(FLAME_A0_PIN, INPUT);
  pinMode(FLAME_D0_PIN, INPUT);
  pinMode(ALARM_PIN, OUTPUT);
  pinMode(HEARTBEAT_PIN, OUTPUT);

  digitalWrite(ALARM_PIN, LOW);
  digitalWrite(HEARTBEAT_PIN, LOW);

  Serial.println("Flame Sensor KY-026:");
  Serial.println("  A0 -> GPIO34 (analog)");
  Serial.println("  D0 -> GPIO32 (digital)");
  Serial.println("  Alarm -> GPIO23");

  // Initialize WiFiWebManager
  wifiManager.begin();

  // Register custom routes
  wifiManager.on("/", HTTP_GET, handleRoot);
  wifiManager.on("/data", HTTP_GET, handleData);
  wifiManager.on("/api/status", HTTP_GET, handleApiStatus);
  wifiManager.on("/api/alarm", HTTP_GET, handleApiAlarm);
  wifiManager.on("/api/board_info", HTTP_GET, handleBoardInfo);

  // Create FreeRTOS tasks
  xTaskCreatePinnedToCore(taskFlameSensor, "taskFlameSensor", 4096, nullptr, 1, nullptr, 1);
  xTaskCreatePinnedToCore(taskHeartbeat, "taskHeartbeat", 2048, nullptr, 1, nullptr, 0);
  
  Serial.println("System ready!");
  Serial.println("Access point: ESP32_FlameSensor / 12345678");
  Serial.println("IP: " + wifiManager.getIPAddress());
  Serial.println("========================================\n");
}

void loop()
{
  wifiManager.handleClient();

  static unsigned long lastLog = 0;
  if (millis() - lastLog >= 2000)  // Log every 2 seconds
  {
    lastLog = millis();

    int analogValue;
    bool digitalValue;
    bool alarmState;

    portENTER_CRITICAL(&g_mux);
    analogValue = g_flameAnalog;
    digitalValue = g_flameDigital;
    alarmState = g_alarmActive;
    portEXIT_CRITICAL(&g_mux);

    Serial.println("=========================================");
    Serial.printf("Flame Sensor A0 (analog): %4d / 4095 (%d%%)\n", 
                  analogValue, 
                  map(analogValue, 0, 4095, 0, 100));
    Serial.printf("Flame Sensor D0 (digital): %s\n", 
                  digitalValue ? "FLAME DETECTED!" : "No flame");
    Serial.printf("Alarm: %s\n", alarmState ? "ACTIVE" : "OFF");
    Serial.printf("Wi-Fi RSSI: %d dBm\n", WiFi.RSSI());
    
    if (digitalValue) {
      Serial.println("⚠️  WARNING: FLAME DETECTED! ⚠️");
    }
  }
}