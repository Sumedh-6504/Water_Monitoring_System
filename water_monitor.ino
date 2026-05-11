#include <stdio.h>
#include <math.h>

#define TDS_PIN 34
#define TURBIDITY_PIN 35

#define VREF 3.3
#define ADC_RES 4095.0
float temperature = 25.0;

const char* ssid = os.getenv("WIFI_SSID");
const char* password = os.getenv("WIFI_PASSWORD");
const char* apiKey = os.getenv("API_KEY");

// Your ThingHTTP API key (for SMS trigger)
const char* thinghttp_api_key = os.getenv("THINGHTTP_API_KEY");  // Replace with your actual ThingHTTP API Key

char url[256];
char smsUrl[256];

void setup() {
  Serial.begin(921600);
  WiFi.begin(ssid, password);
  Serial.println("Connecting to WiFi...");

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }

  Serial.println("\nConnected!");
}

void loop() {
  // Read and calculate TDS
  int tds_raw = analogRead(TDS_PIN);
  float tds_voltage = (tds_raw / ADC_RES) * VREF;
  float compensated_voltage = tds_voltage / (1.0 + 0.02 * (temperature - 25.0));
  float tds_value = (133.42 * pow(compensated_voltage, 3) -
                     255.86 * pow(compensated_voltage, 2) +
                     857.39 * compensated_voltage) * 0.5;

  // Read and calculate turbidity
  int turb_raw = analogRead(TURBIDITY_PIN);
  int turb_value = map(turb_raw, 0, 4000, 0, 3000);

  // Send sensor data to ThingSpeak
  snprintf(url, sizeof(url),
           "http://api.thingspeak.com/update?api_key=%s&field1=%.2f&field2=%d",
           apiKey, tds_value, turb_value);

  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(url);
    int response = http.GET();
    Serial.print("Data Update HTTP Response Code: ");
    Serial.println(response);
    http.end();

    // If sensor values cross thresholds, trigger SMS via ThingHTTP
    if (tds_value > 100.0 || turb_value > 400) {
      snprintf(smsUrl, sizeof(smsUrl),
               "https://api.thingspeak.com/apps/thinghttp/send_request?api_key=%s",
               thinghttp_api_key);

      http.begin(smsUrl);
      int smsResponse = http.GET();
      Serial.print("SMS Trigger HTTP Response Code: ");
      Serial.println(smsResponse);
      http.end();
    }
  } else {
    Serial.println("WiFi Disconnected");
  }

  // Serial output for debugging
  Serial.print("TDS: ");
  Serial.print(tds_value);
  Serial.print(" ppm | Turbidity: ");
  Serial.print(turb_value);
  Serial.println(" NTU");

  delay(16000); // ThingSpeak requires 15s delay minimum
}