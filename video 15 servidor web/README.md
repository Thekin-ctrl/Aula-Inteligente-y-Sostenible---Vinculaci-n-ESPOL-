# 15 | Servidor Web en el ESP32: control de LEDs desde el navegador

Repositorio del proyecto correspondiente al **Módulo 3: Conectividad e IoT (Nivel Intermedio)** del programa de Vinculación ESPOL: *Aula Inteligente y Sostenible*.

---

## Objetivo del Proyecto
Alojar una página web interactiva dentro del ESP32 para encender y apagar luces y equipos del aula (simulados con LEDs) desde el navegador de cualquier celular o computadora conectada a la misma red WiFi.

---

## Componentes Utilizados
* 1x Tarjeta de desarrollo ESP32 DevKit
* 2x LEDs (verde para Luz Principal y azul/amarillo para Ventilador / Zona 2)
* 2x Resistencias de 220 Ω
* Protoboard, cables jumpers y red WiFi de 2.4 GHz (para prueba física)

---

## Esquema de Conexiones

| Componente | Pin del Componente | Pin del ESP32 |
| :--- | :--- | :--- |
| **LED 1 (Luz Principal)** | Ánodo (+) con R 220 Ω / Cátodo (-) | **GPIO 26** / GND |
| **LED 2 (Ventilador / Zona 2)** | Ánodo (+) con R 220 Ω / Cátodo (-) | **GPIO 27** / GND |

---

## Contenido de la Carpeta
* `sketch.ino` — Código fuente del servidor web HTTP con interfaz HTML y CSS embebida.
* `diagram.json` — Configuración del circuito en Wokwi.
* `circuito.png` — Captura de pantalla de la simulación levantando el servidor HTTP.
* `ficha-reto.pdf` — Ficha de reto de una página para docentes.

---

## Cómo Probar en Wokwi y en Hardware Físico
1. **En Wokwi (Simulación):** Abre el proyecto con `WIFI_SSID = "Wokwi-GUEST"` y `WIFI_PASSWORD = ""` e inicia la simulación para comprobar la conexión WiFi y el arranque del servidor HTTP en el puerto 80. *(Nota: el acceso directo desde el navegador del PC a la IP virtual de Wokwi requiere Wokwi Club).*
2. **En ESP32 Físico:** Reemplaza `"Wokwi-GUEST"` y `""` por el nombre y clave de tu red WiFi local (**2.4 GHz**), sube el código con Arduino IDE, abre el Monitor Serie a `115200` baudios y escribe la dirección IP asignada en el navegador de tu celular o computadora.
