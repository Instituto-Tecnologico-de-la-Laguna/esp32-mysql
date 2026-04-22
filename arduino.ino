#include <WiFi.h>
#include <HTTPClient.h>

// ── Configuración ───────────────────────────────────────────────
const char* SSID        = "TU_RED_WIFI";
const char* PASSWORD    = "TU_PASSWORD";
const char* SERVER_URL  = "http://TU_IP/temperatura";

const char* DISPOSITIVO = "ESP32-01";
const int   INTERVALO   = 10000;  // ms entre envíos

// ── Sensor (NTC en pin 34) ──────────────────────────────────────
float leerTemperatura() {
  int raw = analogRead(34);
  if (raw == 0) return 25.0;  // valor seguro si no hay sensor
  float voltaje    = raw * (3.3f / 4095.0f);
  float resistencia = (10000.0f * voltaje) / (3.3f - voltaje);
  float tempK      = 1.0f / (log(resistencia / 10000.0f) / 3950.0f + 1.0f / 298.15f);
  return tempK - 273.15f;
}

// ── Conectar WiFi ───────────────────────────────────────────────
void conectarWiFi() {
  Serial.printf("Conectando a %s", SSID);
  WiFi.mode(WIFI_STA);
  WiFi.begin(SSID, PASSWORD);

  int intentos = 0;
  while (WiFi.status() != WL_CONNECTED && intentos < 20) {
    delay(500);
    Serial.print(".");
    intentos++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.printf("\nConectado. IP: %s\n", WiFi.localIP().toString().c_str());
  } else {
    Serial.println("\nError: no se pudo conectar al WiFi");
  }
}

// ── Enviar dato ─────────────────────────────────────────────────
void enviarTemperatura(float temp) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi desconectado, reconectando...");
    conectarWiFi();
    return;
  }

  // JSON construido como String, sin librería externa
  String payload = "{\"dispositivo\":\"";
  payload += DISPOSITIVO;
  payload += "\",\"temperatura\":";
  payload += String(temp, 2);
  payload += "}";

  HTTPClient http;
  http.begin(SERVER_URL);
  http.addHeader("Content-Type", "application/json");
  http.setTimeout(5000);  // timeout 5 segundos

  int httpCode = http.POST(payload);

  if (httpCode > 0) {
    Serial.printf("[OK] Temp: %.2f C  |  HTTP: %d\n", temp, httpCode);
  } else {
    // httpCode negativo = error de conexión
    Serial.printf("[ERR] No se pudo conectar al servidor. Codigo: %d\n", httpCode);
    Serial.printf("      Detalle: %s\n", http.errorToString(httpCode).c_str());
  }

  http.end();
}

// ── Setup ───────────────────────────────────────────────────────
void setup() {
  Serial.begin(115200);
  delay(1000);
  conectarWiFi();
}

// ── Loop ────────────────────────────────────────────────────────
void loop() {
  float temp = leerTemperatura();
  enviarTemperatura(temp);
  delay(INTERVALO);
}