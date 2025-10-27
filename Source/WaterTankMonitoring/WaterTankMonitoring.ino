#include <ESP8266WiFi.h>
#include <ArduinoOTA.h>

// ใส่ SSID และ Password ของ WiFi ที่ต้องการเชื่อมต่อ
const char* ssid = "AA Family_2.4G";
const char* password = "AA88825A";

#define ADC_PIN A0

void setup() {
  Serial.begin(115200);
  pinMode(ADC_PIN,INPUT);

  wifi_OTASetup();
}

void loop() {
  ArduinoOTA.handle();
}

void wifi_OTASetup(void)
{
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  // รอจนกว่าจะเชื่อมต่อ WiFi ได้สำเร็จ
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  // ตั้งค่า OTA
  ArduinoOTA.onStart([]() {
    String type;
    if (ArduinoOTA.getCommand() == U_FLASH) type = "sketch";
    else type = "filesystem";
    Serial.println("Start updating " + type);
  });

  ArduinoOTA.onEnd([]() {
    Serial.println("\nEnd");
  });

  ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
    Serial.printf("Progress: %u%%\r", (progress / (total / 100)));
  });

  ArduinoOTA.onError([](ota_error_t error) {
    Serial.printf("Error[%u]: ", error);
    if (error == OTA_AUTH_ERROR) Serial.println("Auth Failed");
    else if (error == OTA_BEGIN_ERROR) Serial.println("Begin Failed");
    else if (error == OTA_CONNECT_ERROR) Serial.println("Connect Failed");
    else if (error == OTA_RECEIVE_ERROR) Serial.println("Receive Failed");
    else if (error == OTA_END_ERROR) Serial.println("End Failed");
  });

  ArduinoOTA.begin();  
}

