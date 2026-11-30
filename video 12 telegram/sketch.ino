#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <time.h>

// --- CONFIGURACIÓN WIFI ---
// En Wokwi usa "Wokwi-GUEST" sin clave. En ESP32 físico cambia a "TU_RED" y "TU_CLAVE"
const char* ssid     = "Wokwi-GUEST";
const char* password = "";

// --- CONFIGURACIÓN TELEGRAM ---
// ¡IMPORTANTE! Nunca subas tu token ni tu chat ID reales a GitHub
const char* BOT_TOKEN = "TU_TOKEN";
const char* CHAT_ID  = "TU_CHAT_ID";

// --- CONFIGURACIÓN DE PINES ---
#define PIR_PIN 13
#define LED_PIN 2


const char* ntpServer = "pool.ntp.org";
const long  gmtOffset_sec = -5 * 3600; // UTC-5 (Ecuador)
const int   daylightOffset_sec = 0;

// --- CONTROL ANTI-SPAM (COOLDOWN) ---
unsigned long ultimaAlerta = 0;
const unsigned long COOLDOWN_ALERTA = 15000; // Esperar 15 segundos entre mensajes
bool movimientoPrevio = false;

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  // 1. Conectar al WiFi (canal 6 acelera la conexión en Wokwi)
  Serial.print("Conectando a WiFi");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }
  Serial.println("\nWiFi conectado!");

  // 2. Sincronizar hora actual por internet
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
  Serial.println("Hora sincronizada. Sistema de alertas listo.");
}

void loop() {
  bool hayMovimiento = digitalRead(PIR_PIN) == HIGH;
  unsigned long tiempoActual = millis();

  if (hayMovimiento) {
    digitalWrite(LED_PIN, HIGH);

    // Enviar alerta solo si es una nueva detección y pasó el tiempo de espera
    if (!movimientoPrevio && (tiempoActual - ultimaAlerta >= COOLDOWN_ALERTA || ultimaAlerta == 0)) {
      ultimaAlerta = tiempoActual;
      String horaActual = obtenerHoraActual();
      String mensaje = "Movimiento detectado en el aula a las " + horaActual;

      Serial.println("Enviando alerta: " + mensaje);
      enviarMensajeTelegram(mensaje);
    }
    movimientoPrevio = true;
  } else {
    digitalWrite(LED_PIN, LOW);
    movimientoPrevio = false;
  }

  delay(200);
}

// --- FUNCIONES AUXILIARES ---

String obtenerHoraActual() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    return "hora desconocida";
  }
  char buffer[10];
  strftime(buffer, sizeof(buffer), "%H:%M", &timeinfo);
  return String(buffer);
}

// Reemplaza espacios por %20 para enviar el texto correctamente en la URL HTTPS
String codificarURL(String texto) {
  texto.replace(" ", "%20");
  return texto;
}

void enviarMensajeTelegram(String mensaje) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Sin conexión WiFi.");
    return;
  }

  WiFiClientSecure client;
  client.setInsecure(); // Omite validación de certificado raíz (práctico para simulación/aula)

  HTTPClient http;
  String url = "https://api.telegram.org/bot" + String(BOT_TOKEN) +
               "/sendMessage?chat_id=" + String(CHAT_ID) +
               "&text=" + codificarURL(mensaje);

  http.begin(client, url);
  int httpCode = http.GET();

  if (httpCode == 200) {
    Serial.println("Mensaje enviado con exito a Telegram!");
  } else {
    Serial.print("Error al enviar. Codigo HTTP: ");
    Serial.println(httpCode);
  }
  http.end();
}