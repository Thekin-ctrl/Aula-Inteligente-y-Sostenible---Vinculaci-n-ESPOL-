# 04 | Contador Automático de Reciclaje con sensor infrarrojo y pantalla OLED

Repositorio del proyecto correspondiente al **Módulo 0: Fundamentos y simulación (Nivel Intermedio)** del programa de Vinculación ESPOL: *Aula Inteligente y Sostenible*.

---

## Objetivo del Proyecto
Construir y simular un contador automático de reciclaje con ESP32 que detecte el paso de objetos mediante un sensor infrarrojo (IR) y muestre en tiempo real el total acumulado en una pantalla OLED I2C.

---

## Componentes Utilizados
* 1x Tarjeta de desarrollo ESP32 DevKit
* 1x Módulo infrarrojo evita-obstáculos *(simulado con un pulsador en `GPIO 27` en Wokwi)*
* 1x Pantalla OLED de `0,96"` I2C (`SSD1306`, `128x64`)
* Protoboard y cables de conexión

---

## Esquema de Conexiones

| Componente | Pin del Componente | Conexión |
| :--- | :--- | :--- |
| **Pantalla OLED I2C** | `VCC` / `GND` / `SDA` / `SCL` | `3V3` / `GND` / **`GPIO 21`** / **`GPIO 22`** |
| **Sensor IR / Pulsador** | Pin 1 / Pin 2 | **`GPIO 27`** / `GND` |

---

## Librerías Necesarias
* `Adafruit GFX Library`
* `Adafruit SSD1306`

---

## Contenido de la Carpeta
* `sketch.ino` — Código del contador con detección por flanco, antirrebote y actualización en OLED.
* `libraries.txt` — Dependencias de librerías para Wokwi.
* `diagram.json` — Configuración del circuito en Wokwi.
* `circuito.png` — Captura de pantalla de la simulación.
* `ficha-reto.pdf` — Ficha de reto de una página para docentes.

---

## Cómo Probar en Wokwi
1. Abre el proyecto en Wokwi y verifica que estén instaladas `Adafruit GFX Library` y `Adafruit SSD1306`.
2. Inicia la simulación y presiona el pulsador (`GPIO 27`) para simular cada objeto que entra al contenedor.
3. Observa cómo incrementa el contador en la pantalla OLED y en el Monitor Serie.
