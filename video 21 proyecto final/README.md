# 21 | Guía del Proyecto Final Docente: de la idea al prototipo

Guía integradora final correspondiente al **Módulo 4: Agua e integración** del programa de Vinculación ESPOL: *Aula Inteligente y Sostenible*.

---

## Desafío Final
Diseñar un prototipo **nuevo e integrador** que resuelva un problema real de tu colegio aplicando las habilidades aprendidas en el curso —lectura de sensores, pantalla OLED, actuadores (relé/servo/buzzer), comunicación inalámbrica o tiempos con `millis()`— sin repetir literalmente una práctica ya vista. Puedes realizarlo en **Wokwi** o en **hardware físico**.

---

## Ideas de Proyectos Nuevos (Retos Integradores)
1. **Dispensador Inteligente con Meta Ecológica:** Combina ultrasonido HC-SR04 + servomotor SG90 + OLED + buzzer para abrir una compuerta al acercar una botella o la mano, sumar puntos y celebrar con sonido al alcanzar la meta diaria del curso.
2. **Estación Meteorológica con Registro en la Nube:** Une DHT22 + LDR + ThingSpeak + Panel Web local para enviar datos del microclima escolar a internet y mostrar alertas en el aula.
3. **Control de Aforo y Acceso en Laboratorio:** Integra sensor IR/PIR + servomotor barrera + Bluetooth/OLED para contar ingreso y salida en el laboratorio de ciencias, mostrar cupo disponible y permitir abrir el acceso desde el celular.
4. **Bebedero / Tanque Escolar con Corte y Alerta:** Combina ultrasonido HC-SR04 + relé 5 V + Telegram para medir el nivel del tanque, cortar el llenado antes de desbordarse y avisar por Telegram si hay nivel crítico.

---

## Dónde Realizarlo y Dónde Subirlo
* **Dónde realizarlo:** En **Wokwi** (simulación en línea) o en **hardware físico** con tu ESP32 y componentes.
* **Dónde subirlo:** En la carpeta compartida de **Google Drive** del curso, dentro de una subcarpeta con tu nombre (`Nombre_Apellido_Colegio`), subiendo:
  1. Tu **formato de entrega lleno** con los enlaces correspondientes (Wokwi, GitHub o video).
  2. Tu código `sketch.ino` y una captura o foto del circuito (`circuito.png`).
