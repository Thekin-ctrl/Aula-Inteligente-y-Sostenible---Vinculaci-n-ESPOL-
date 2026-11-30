# 12 | Notificaciones al Celular con Telegram desde el ESP32

Repositorio del proyecto correspondiente al **Módulo 2: Automatización (Nivel Avanzado)** del programa de Vinculación ESPOL: *Aula Inteligente y Sostenible*.

---

## Objetivo del Proyecto
Implementar un sistema de alertas en tiempo real con ESP32 y un sensor de movimiento PIR que envíe notificaciones automáticas con la hora exacta al celular del docente mediante un bot de Telegram y comunicación segura HTTPS.

---

## Componentes Utilizados
* 1x Tarjeta de desarrollo ESP32 DevKit
* 1x Sensor de movimiento PIR (HC-SR501)
* 1x LED y resistencia de 220 Ω *(opcional, indicador visual)*
* Protoboard, cables de conexión y cuenta gratuita de Telegram

---

## Esquema de Conexiones

| Componente | Pin del Componente | Pin del ESP32 |
| :--- | :--- | :--- |
| **Sensor PIR** | VCC / GND / OUT | 5V (o 3V3) / GND / **GPIO 13** |
| **LED Indicador (opcional)** | Ánodo (+) con R 220 Ω / Cátodo (-) | **GPIO 2** / GND |

---

## Contenido de la Carpeta
* `sketch.ino` — Código fuente con WiFi, sincronización NTP y peticiones HTTPS a Telegram.
* `diagram.json` — Configuración del circuito en Wokwi.
* `circuito.png` — Captura de pantalla de la simulación.
* `ficha-reto.pdf` — Ficha de reto de una página para docentes.

---

## Cómo Probar en Wokwi
1. Crea un bot en Telegram con `@BotFather` para obtener tu `BOT_TOKEN` y presiona **Start** en tu nuevo bot.
2. Obtén tu `CHAT_ID` escribiendo a `@userinfobot`.
3. Abre el proyecto en Wokwi, reemplaza `"TU_BOT_TOKEN"` y `"TU_CHAT_ID"` en `sketch.ino` e inicia la simulación *(usa la red `"Wokwi-GUEST"` sin contraseña)*.
4. Haz clic sobre el sensor PIR y selecciona **Simulate motion** para recibir la alerta en tu celular.

---

## Nota de Seguridad
Nunca subas tu `BOT_TOKEN`, `CHAT_ID` ni la contraseña de tu WiFi real a repositorios públicos.

