#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// --- CONFIGURACIÓN DE PANTALLA OLED I2C ---
#define ANCHO_PANTALLA 128
#define ALTO_PANTALLA  64
#define OLED_RESET     -1
#define DIRECCION_I2C  0x3C

Adafruit_SSD1306 display(ANCHO_PANTALLA, ALTO_PANTALLA, &Wire, OLED_RESET);

// --- CONFIGURACIÓN DE PINES ---
#define SENSOR_IR_PIN 27  // Pulsador (o sensor IR) conectado a GND con INPUT_PULLUP

int contadorReciclaje = 0;
bool pulsacionActiva = false;
unsigned long inicioPresionMs = 0;
const unsigned long TIEMPO_MIN_PRESION_MS = 50;

void setup() {
  Serial.begin(115200);
  pinMode(SENSOR_IR_PIN, INPUT_PULLUP);

  Wire.begin(21, 22);

  if (!display.begin(SSD1306_SWITCHCAPVCC, DIRECCION_I2C)) {
    Serial.println("Error: no se encontro la pantalla OLED en 0x3C.");
    while (true) {
      delay(100);
    }
  }

  actualizarPantalla();
  Serial.println("Contador de reciclaje listo. Mantén presionado y suelta para contar.");
}

void loop() {
  unsigned long ahora = millis();
  bool estaPresionado = (digitalRead(SENSOR_IR_PIN) == LOW);

  if (estaPresionado && !pulsacionActiva) {
    // Acabas de presionar el botón
    pulsacionActiva = true;
    inicioPresionMs = ahora;
  } else if (!estaPresionado && pulsacionActiva) {
    // Acabas de soltar el botón
    pulsacionActiva = false;
    if (ahora - inicioPresionMs >= TIEMPO_MIN_PRESION_MS) {
      contadorReciclaje++;
      Serial.print("Objeto reciclado detectado! Total: ");
      Serial.println(contadorReciclaje);
      actualizarPantalla();
    }
  }

  delay(15);
}

void actualizarPantalla() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("RECICLAJE AULA ESPOL");
  display.drawLine(0, 12, 127, 12, SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 20);
  display.println("Botellas / items:");

  display.setTextSize(3);
  display.setCursor(0, 34);
  display.print(contadorReciclaje);

  display.display();
}