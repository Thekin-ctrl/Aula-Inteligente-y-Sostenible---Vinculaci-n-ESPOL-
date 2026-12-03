#include <WiFi.h>
#include <WiFiClient.h>
#include <WebServer.h>

// --- CONFIGURACIÓN DE RED WIFI ---
// En Wokwi usa la red virtual "Wokwi-GUEST" sin contraseña.
// En ESP32 físico, reemplaza por tu red WiFi de 2.4 GHz y contraseña.
#define WIFI_SSID     "Wokwi-GUEST"
#define WIFI_PASSWORD ""
#define WIFI_CHANNEL  6  // Acelera la conexión en el simulador Wokwi

// Crear servidor web en el puerto HTTP estándar (80)
WebServer server(80);

// --- CONFIGURACIÓN DE PINES ---
const int LED1 = 26;  // Luz Principal del Aula
const int LED2 = 27;  // Ventilador / Zona 2

bool estadoLed1 = false;
bool estadoLed2 = false;

// --- GENERADOR DE LA PÁGINA HTML ---
void enviarPaginaHTML() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html lang="es">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>Aula Inteligente | Control ESP32</title>
  <style>
    body { font-family: Arial, sans-serif; text-align: center; background: #f4f7f6; color: #222; margin: 0; padding: 24px; }
    h1 { color: #1b4d3e; font-size: 24px; margin-bottom: 8px; }
    p.sub { color: #555; font-size: 14px; margin-bottom: 24px; }
    .grid { display: flex; justify-content: center; gap: 20px; flex-wrap: wrap; }
    .card { background: #fff; padding: 20px; border-radius: 12px; width: 220px; box-shadow: 0 4px 10px rgba(0,0,0,0.08); }
    h2 { font-size: 18px; color: #1b4d3e; margin-top: 0; }
    .btn { display: inline-block; padding: 12px 28px; font-size: 18px; font-weight: bold; color: #fff; text-decoration: none; border-radius: 8px; margin-top: 10px; }
    .on { background-color: #2e7d32; }
    .off { background-color: #c62828; }
  </style>
</head>
<body>
  <h1>Aula Inteligente - Control WiFi</h1>
  <p class="sub">Servidor Web embebido en ESP32</p>
  <div class="grid">
    <div class="card">
      <h2>Luz Principal (GPIO 26)</h2>
      <a href="/toggle/1" class="btn LED1_CLASE">LED1_TEXTO</a>
    </div>
    <div class="card">
      <h2>Ventilador / Zona 2 (GPIO 27)</h2>
      <a href="/toggle/2" class="btn LED2_CLASE">LED2_TEXTO</a>
    </div>
  </div>
</body>
</html>
)rawliteral";

  html.replace("LED1_TEXTO", estadoLed1 ? "ENCENDIDO" : "APAGADO");
  html.replace("LED1_CLASE", estadoLed1 ? "on" : "off");
  html.replace("LED2_TEXTO", estadoLed2 ? "ENCENDIDO" : "APAGADO");
  html.replace("LED2_CLASE", estadoLed2 ? "on" : "off");

  server.send(200, "text/html", html);
}

// --- MANEJADORES DE RUTAS ---
void alternarLed1() {
  estadoLed1 = !estadoLed1;
  digitalWrite(LED1, estadoLed1 ? HIGH : LOW);
  Serial.println(estadoLed1 ? "LED 1 (GPIO 26): ENCENDIDO" : "LED 1 (GPIO 26): APAGADO");
  enviarPaginaHTML();
}

void alternarLed2() {
  estadoLed2 = !estadoLed2;
  digitalWrite(LED2, estadoLed2 ? HIGH : LOW);
  Serial.println(estadoLed2 ? "LED 2 (GPIO 27): ENCENDIDO" : "LED 2 (GPIO 27): APAGADO");
  enviarPaginaHTML();
}

void setup() {
  Serial.begin(115200);
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  digitalWrite(LED1, LOW);
  digitalWrite(LED2, LOW);

  // 1. Conectar a la red WiFi
  Serial.print("Conectando a WiFi ");
  Serial.print(WIFI_SSID);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD, WIFI_CHANNEL);
  while (WiFi.status() != WL_CONNECTED) {
    delay(250);
    Serial.print(".");
  }
  Serial.println(" Conectado!");

  Serial.print("Direccion IP asignada: ");
  Serial.println(WiFi.localIP());

  // 2. Registrar las rutas del servidor web
  server.on("/", enviarPaginaHTML);
  server.on("/toggle/1", alternarLed1);
  server.on("/toggle/2", alternarLed2);

  // 3. Iniciar el servidor HTTP
  server.begin();
  Serial.println("Servidor HTTP iniciado correctamente en el puerto 80.");
}

void loop() {
  // Escuchar peticiones HTTP entrantes desde el navegador
  server.handleClient();
  delay(2);
}