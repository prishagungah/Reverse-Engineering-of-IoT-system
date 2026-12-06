#define BLYNK_TEMPLATE_ID "TMPL2d9VUjuaZ"
#define BLYNK_TEMPLATE_NAME "Smart Lighting"
#define BLYNK_AUTH_TOKEN "dj_8hCJURJDTLYPaWfKEX3b3KHT-vnTV"

#include <WiFiNINA.h>
#include <BlynkSimpleWiFiNINA.h>

// Wi-Fi credentials
char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";

void setup() {

  Serial.begin(9600);

  // Communication with Arduino Uno
  Serial1.begin(9600);

  // Connect to Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  Serial.println("Smart Lighting System Connected");
}

void loop() {

  Blynk.run();

  // Check whether data is available from Uno
  if (Serial1.available()) {

    String data = Serial1.readStringUntil('\n');
    data.trim();

    int firstComma = data.indexOf(',');
    int secondComma = data.indexOf(',', firstComma + 1);

    if (firstComma > 0 && secondComma > firstComma) {

      int lightValue = data.substring(0, firstComma).toInt();

      int motionValue = data.substring(
        firstComma + 1, secondComma
      ).toInt();

      int ledValue = data.substring(secondComma + 1).toInt();

      // Send information to Blynk
      Blynk.virtualWrite(V0, lightValue);
      Blynk.virtualWrite(V1, motionValue);
      Blynk.virtualWrite(V2, ledValue);

      // Display received information
      Serial.print("LDR: ");
      Serial.println(lightValue);

      Serial.print("Motion: ");
      Serial.println(motionValue);

      Serial.print("LED: ");
      Serial.println(ledValue);
    }
  }
}