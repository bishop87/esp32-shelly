#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <WiFi.h>
#include <esp_sleep.h>

#include "config.h"

const int upPin = 3;   // Pulsante UP su GPIO3
const int downPin = 4; // Pulsante DOWN su GPIO4

void setup() {
  Serial.begin(115200);
  delay(100);

  // Imposta pin
  pinMode(upPin, INPUT_PULLUP);
  pinMode(downPin, INPUT_PULLUP);
  pinMode(8, OUTPUT); // LED

  uint64_t wakeup_pins = (1ULL << GPIO_NUM_3) | (1ULL << GPIO_NUM_4);
  esp_deep_sleep_enable_gpio_wakeup(wakeup_pins, ESP_GPIO_WAKEUP_GPIO_LOW);

  // Rileva causa del risveglio
  if (esp_sleep_get_wakeup_cause() == ESP_SLEEP_WAKEUP_GPIO) {
    Serial.println("ESP risvegliato da un GPIO");

    // Verifica quale pin ha causato il risveglio
    if (digitalRead(upPin) == LOW) {
      Serial.println("Comando: APERTURA");
      processAllShutters(true);
    } else if (digitalRead(downPin) == LOW) {
      Serial.println("Comando: CHIUSURA");
      processAllShutters(false);
    }

    delay(200); // Attesa prima di tornare in sleep
  }

  Serial.println("Deep sleep attivo");
  esp_deep_sleep_start();
}

void wifiConnect() {
  WiFi.mode(WIFI_STA);
  WiFi.disconnect(true);
  delay(100);
  WiFi.config(local_IP, gateway, subnet);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED)
    delay(500);
  Serial.print("WiFi connesso, IP: ");
  Serial.println(WiFi.localIP());
}

void processAllShutters(bool open) {
  bool anyMoving = false;
  digitalWrite(8, LOW);
  wifiConnect();
  delay(1000);

  // Prima controllo se qualcuna è in movimento
  for (int i = 0; i < 6; i++) {
    if (isShutterMoving(shelly_ips[i])) {
      anyMoving = true;
      break;
    }
    delay(50); // Piccola pausa per non saturare
  }

  if (anyMoving) {
    Serial.println("tapparella in movimento. STOP di sicurezza a tutte!");
    for (int i = 0; i < 6; i++) {
      sendShellyCommand(shelly_ips[i], "Cover.Stop");
      // delay(50);
    }
    digitalWrite(8, HIGH);
    delay(100);
    digitalWrite(8, LOW);
    delay(100);
    digitalWrite(8, HIGH);
    delay(100);
    digitalWrite(8, LOW);
    delay(100);
    digitalWrite(8, HIGH);
  } else {
    Serial.println("Tutte le tapparelle ferme. Procedo col comando richiesto.");
    for (int i = 0; i < 6; i++) {
      if (open) {
        sendShellyCommand(shelly_ips[i], "Cover.Open");
      } else {
        sendShellyCommand(shelly_ips[i], "Cover.Close");
      }
      delay(50);
    }
  }
  digitalWrite(8, HIGH);
}

bool isShutterMoving(const char *ip) {
  WiFiClient client;
  HTTPClient http;
  String url = String("http://") + ip + "/rpc/Cover.GetStatus?id=0";
  Serial.println("Controllo stato: " + url);
  http.begin(client, url);
  int httpCode = http.GET();

  if (httpCode == 200) {
    String payload = http.getString();
    Serial.println("Risposta GetStatus: " + payload);

    StaticJsonDocument<512> doc;
    DeserializationError error = deserializeJson(doc, payload);

    if (!error) {
      String state = doc["state"];
      Serial.println("Stato corrente: " + state);

      if (state == "opening" || state == "closing") {
        http.end();
        return true;
      }
    } else {
      Serial.println("Errore parsing JSON!");
    }
  } else {
    Serial.print("Errore HTTP nel controllo stato. Codice: ");
    Serial.print(httpCode);
    if (httpCode < 0) {
      Serial.print(" (");
      Serial.print(http.errorToString(httpCode));
      Serial.println(")");
    } else {
      Serial.println();
    }
  }

  http.end();
  return false;
}

void sendShellyCommand(const char *ip, const char *command) {
  WiFiClient client;
  HTTPClient http;
  String url = String("http://") + ip + "/rpc/" + String(command) + "?id=0";

  Serial.println("Invio comando: " + url);

  http.begin(client, url);
  int httpCode = http.GET();
  if (httpCode > 0) {
    Serial.println("Risposta comando: " + http.getString());
  } else {
    Serial.println("Errore invio comando");
  }
  http.end();
}

void loop() {
  // vuoto
}
