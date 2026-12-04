# ⚙️ Práctica: Control de posición angular de servomotor con pulsadores y LCD I2C en ESP32

---

## 📋 Descripción

En esta práctica se desarrolla un sistema embebido basado en **ESP32** capaz de controlar con precisión la posición angular de un **servomotor** (de `0°` a `180°`) en incrementos discretos de `5°` mediante dos botones pulsadores (**Subir** y **Bajar**) configurados con resistencias *pull-up* internas.

El sistema incorpora un algoritmo antirrebote (*debounce*) no bloqueante basado en `millis()`, realiza la conversión proporcional del ángulo hacia porcentaje de recorrido (`0%` a `100%`) y despliega en tiempo real tanto los grados como el porcentaje en una **pantalla LCD 16×2 I2C** y en el **Monitor Serial**.

La práctica integra:
- ⚙️ Generación de señal **PWM** de `50 Hz` (`500 µs` – `2400 µs`) mediante la librería `ESP32Servo`.
- 🔘 Lectura de entradas digitales con resistencia `INPUT_PULLUP` interna.
- ⏱️ Control antirrebote (*debounce*) no bloqueante mediante `millis()`.
- 🧮 Mapeo lineal de variables (`0°–180°` a `0%–100%`) mediante `map()`.
- 📟 Visualización simultánea en **LCD 16×2 I2C** y **Monitor Serial**.
- 🧪 Simulación mediante **Wokwi**.

---

## 🎯 Objetivo

Implementar un sistema de posicionamiento angular en lazo abierto utilizando un **ESP32**, un servomotor estándar, dos pulsadores de control y una pantalla **LCD 16×2 I2C**, comprendiendo el principio de modulación por ancho de pulso (PWM) aplicado a actuadores mecatrónicos.

Al finalizar la práctica, el estudiante será capaz de:
1. Configurar canales PWM en el ESP32 mediante la librería `ESP32Servo` ajustando frecuencia (`50 Hz`) y ancho de pulso (`500–2400 µs`).
2. Implementar temporización antirrebote (*debounce*) independiente para múltiples pulsadores utilizando `millis()`.
3. Establecer límites de seguridad por software (`0°` mínimo y `180°` máximo) para evitar daños mecánicos en los topes del servomotor.
4. Convertir rangos angulares a escalas porcentuales y presentarlos en una pantalla **LCD 16×2 I2C**.
5. Distribuir buses de alimentación de `5 V` y `GND` en protoboard para compartir energía entre periféricos I2C y actuadores.

---

## 🧰 Material requerido

### Hardware

| Componente | Especificación | Cantidad |
| :--- | :--- | :---: |
| **ESP32 DevKit** | Módulo ESP32-WROOM-32 (38 pines) | 1 |
| **Servomotor** | Micro servo SG90 / MG996R (Operación 4.8 V – 6 V, 180°) | 1 |
| **Pantalla LCD 16×2** | Con módulo adaptador I2C (Dirección `0x27`) | 1 |
| **Pulsadores (*Pushbuttons*)** | 1 Rojo (Subir ángulo) y 1 Azul (Bajar ángulo) | 2 |
| **Protoboard** | Media protoboard (*Half-size*) para distribución de 5 V y GND | 1 |
| **Cables Dupont** | Macho-Macho / Macho-Hembra | Varios |
| **Cable USB** | Micro-USB para programación y alimentación | 1 |

---

## 🔌 Diagrama de conexión

### ⚙️ Servomotor (Señal PWM y Alimentación)

El servomotor se controla mediante una señal PWM de **50 Hz** (periodo de `20 ms`) generada en el **GPIO 18**. La alimentación de `5 V` y `GND` se distribuye a través de los rieles de la protoboard:

| Pin Servomotor | Color de cable | Conexión | Función |
| :--- | :--- | :--- | :--- |
| **PWM (Señal)** | Naranja / Amarillo | **ESP32 GPIO 18** | Pulso de control (`500 µs` a `2400 µs`) |
| **V+ (VCC)** | Rojo | **Riel +5 V (Protoboard)** | Alimentación del motor (desde pin `5V` del ESP32) |
| **GND** | Café / Negro | **Riel GND (Protoboard)** | Referencia común de tierra |

### 🔘 Pulsadores de Control (`INPUT_PULLUP`)

Los botones operan con lógica inversa (*Active-Low*) aprovechando las resistencias *pull-up* internas del ESP32, conectando su terminal opuesta directamente a tierra (`GND`):

| Pulsador | Color (Wokwi) | Pin ESP32 | Terminal opuesta | Función |
| :--- | :--- | :--- | :--- | :--- |
| **btn1 (Subir)** | Rojo | **GPIO 13** | **GND** | Incrementa el ángulo en `+5°` (hasta `180°`) |
| **btn2 (Bajar)** | Azul | **GPIO 12** | **GND** | Decrementa el ángulo en `-5°` (hasta `0°`) |

> ⚠️ **Nota sobre GPIO 12:** El **GPIO 12** es un *strapping pin* que determina el voltaje de la flash interna durante el arranque. Como el pulsador solo cierra circuito hacia `GND` al presionarse (y en reposo queda flotante/pull-up interno), no afecta el encendido normal del ESP32 siempre que no se mantenga presionado durante el reset.

### 📟 Pantalla LCD 16×2 con interfaz I2C

| Pin LCD I2C | Conexión | Función |
| :--- | :--- | :--- |
| **GND** | **Riel GND (Protoboard)** | Tierra común |
| **VCC** | **Riel +5 V (Protoboard)** | Alimentación de controlador y luz de fondo |
| **SDA** | **ESP32 GPIO 21** | Línea de datos seriales I2C |
| **SCL** | **ESP32 GPIO 22** | Línea de reloj serial I2C |

---

## 🔗 Conexión completa

```text
                                      ESP32
                             ┌─────────────────────┐
                             │                     │
  Btn Subir (Rojo) ─────┬───►┤ GPIO 13             │
  Btn Bajar (Azul) ─────┼───►┤ GPIO 12             │
                       GND   │                     │
                             │             GPIO 18 ├────────► Servo PWM (Naranja)
                             │             GPIO 21 ├────────► LCD SDA
                             │             GPIO 22 ├────────► LCD SCL
                             │                     │
                             │                  5V ├────┬───► Servo V+ / LCD VCC
                             │                 GND ├────┼───► Servo GND / LCD GND
                             └─────────────────────┘    │
                                                  (Protoboard)
```

---

## 📚 Librerías

### PlatformIO (`platformio.ini`)

```ini
[env:esp32dev]
platform = espressif32
board = esp32dev
framework = arduino
monitor_speed = 115200
lib_deps =
    madhephaestus/ESP32Servo
    marcoschwartz/LiquidCrystal_I2C
```

---

## 💻 Código

Archivo: `src/main.cpp`

```cpp
#include <ESP32Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

void actualizarPantalla();

// Definición de pines
const int pinServo = 18;
const int pinBotonSubir = 13;
const int pinBotonBajar = 12;

// Dirección I2C de la LCD (suele ser 0x27 o 0x3F) con pantalla de 16x2
LiquidCrystal_I2C lcd(0x27, 16, 2);

Servo miServo;

// Variable para almacenar el ángulo actual 
int anguloActual = 0;
const int paso = 5; // Grados que se mueven por cada pulsación

// Variables para control antirrebote 
unsigned long ultimoTiempoSubir = 0;
unsigned long ultimoTiempoBajar = 0;
const unsigned long tiempoDebounce = 200; // milisegundos

void setup() {
  Serial.begin(115200);

  pinMode(pinBotonSubir, INPUT_PULLUP);
  pinMode(pinBotonBajar, INPUT_PULLUP);

  // Configurar Servo
  miServo.setPeriodHertz(50);
  miServo.attach(pinServo, 500, 2400);
  miServo.write(anguloActual);

  // Inicializar LCD
  lcd.init();
  lcd.backlight();
  
  // Mostrar pantalla inicial
  actualizarPantalla();
  
  Serial.println("Sistema iniciado correctamente.");
}

void loop() {
  // Leer estado de los botones (LOW al estar presionados por usar INPUT_PULLUP)
  if (digitalRead(pinBotonSubir) == LOW) {
    if (millis() - ultimoTiempoSubir > tiempoDebounce) {
      if (anguloActual + paso <= 180) {
        anguloActual += paso;
        miServo.write(anguloActual);
        actualizarPantalla();
      }
      ultimoTiempoSubir = millis();
    }
  }

  if (digitalRead(pinBotonBajar) == LOW) {
    if (millis() - ultimoTiempoBajar > tiempoDebounce) {
      if (anguloActual - paso >= 0) {
        anguloActual -= paso;
        miServo.write(anguloActual);
        actualizarPantalla();
      }
      ultimoTiempoBajar = millis();
    }
  }
}

// Función para actualizar los datos en la pantalla LCD y Serial
void actualizarPantalla() {
  // Calcular el porcentaje (0° = 0%, 180° = 100%)
  int porcentaje = map(anguloActual, 0, 180, 0, 100);

  // Imprimir en Monitor Serial
  Serial.print("Angulo: ");
  Serial.print(anguloActual);
  Serial.print("°  |  Porcentaje: ");
  Serial.print(porcentaje);
  Serial.println("%");

  // Mostrar en LCD
  lcd.clear();
  
  // Línea 1: Grados
  lcd.setCursor(0, 0);
  lcd.print("Angulo: ");
  lcd.print(anguloActual);
  lcd.print((char)223); // Caracter de grados (°)
  lcd.print("C"); // Opcional para dar espacio

  // Línea 2: Porcentaje
  lcd.setCursor(0, 1);
  lcd.print("Giro:   ");
  lcd.print(porcentaje);
  lcd.print(" %");
}
```

---

## 🖥️ Resultado esperado

### Pantalla LCD 16×2

Al iniciar, el servomotor se posiciona en `0°` (`0 %`). Cada pulsación actualiza el ángulo en pasos de `5°` y recalcula el porcentaje:

```text
┌────────────────┐
│Angulo: 90°C    │
│Giro:   50 %    │
└────────────────┘
```

### Monitor Serial (`115200 baudios`)

```text
Angulo: 0°  |  Porcentaje: 0%
Sistema iniciado correctamente.
Angulo: 5°  |  Porcentaje: 2%
Angulo: 10°  |  Porcentaje: 5%
...
Angulo: 90°  |  Porcentaje: 50%
```

---

## 🧪 Simulación en Wokwi

La práctica puede simularse utilizando los siguientes componentes en Wokwi:
- `board-esp32-devkit-c-v4`
- `wokwi-servo`
- `wokwi-lcd1602` (`pins: "i2c"`)
- `wokwi-pushbutton` (x2: rojo y azul)
- `wokwi-breadboard-half`
- `wokwi-gnd`

### Estructura de archivos recomendada

```text
control-servomotor-esp32/
│
├── include/
├── lib/
├── src/
│   └── main.cpp
├── diagram.json
├── platformio.ini
└── README.md
```

### Archivo `diagram.json` (Wokwi)

```json
{
  "version": 1,
  "author": "Ángel de Jesús Alaniz Guerrero",
  "editor": "wokwi",
  "parts": [
    { "type": "wokwi-breadboard-half", "id": "bb1", "top": 313.8, "left": -35.6, "attrs": {} },
    { "type": "board-esp32-devkit-c-v4", "id": "esp", "top": 67.2, "left": 4.84, "attrs": {} },
    {
      "type": "wokwi-pushbutton",
      "id": "btn1",
      "top": 179,
      "left": -153.6,
      "attrs": { "color": "red", "xray": "1" }
    },
    {
      "type": "wokwi-pushbutton",
      "id": "btn2",
      "top": 246.2,
      "left": -153.6,
      "attrs": { "color": "blue", "xray": "1" }
    },
    { "type": "wokwi-servo", "id": "servo1", "top": 199.6, "left": 240, "attrs": {} },
    {
      "type": "wokwi-lcd1602",
      "id": "lcd1",
      "top": 6.4,
      "left": 207.2,
      "attrs": { "pins": "i2c" }
    },
    { "type": "wokwi-gnd", "id": "gnd1", "top": 326.4, "left": -202.2, "attrs": {} }
  ],
  "connections": [
    [ "esp:TX", "$serialMonitor:RX", "", [] ],
    [ "esp:RX", "$serialMonitor:TX", "", [] ],
    [ "lcd1:SDA", "esp:21", "blue", [ "h-28.8", "v0.2" ] ],
    [ "lcd1:SCL", "esp:22", "violet", [ "h-38.4", "v48.3" ] ],
    [ "servo1:PWM", "esp:18", "orange", [ "h-57.6", "v0.2" ] ],
    [ "esp:13", "btn1:1.r", "violet", [ "h-67.05", "v-48" ] ],
    [ "esp:12", "btn2:1.r", "blue", [ "v0", "h-28.65", "v48" ] ],
    [ "btn2:2.l", "gnd1:GND", "green", [ "h0" ] ],
    [ "btn1:2.l", "gnd1:GND", "green", [ "h0" ] ],
    [ "esp:5V", "bb1:tp.1", "red", [ "h0" ] ],
    [ "esp:GND.1", "bb1:tn.1", "black", [ "h-19.05", "v115.2" ] ],
    [ "servo1:V+", "bb1:tp.21", "red", [ "h0" ] ],
    [ "servo1:GND", "bb1:tn.20", "black", [ "h0" ] ],
    [ "lcd1:VCC", "bb1:tp.19", "red", [ "h-9.6", "v0.1" ] ],
    [ "lcd1:GND", "bb1:tn.18", "black", [ "h0" ] ]
  ],
  "dependencies": {}
}
```

---

## ⚠️ Problemas frecuentes

| Problema | Causa probable | Posible solución |
| :--- | :--- | :--- |
| **El ESP32 se reinicia al mover el servomotor** | Pico de corriente del motor en la línea `5V` del USB | Alimentar el servomotor con una fuente externa de **5 V / 2 A** uniendo las tierras (`GND`) con el ESP32. |
| **El servomotor vibra o no llega a los extremos (`0°`/`180°`)** | Ancho de pulso fuera de rango para el modelo físico | Ajustar los límites en `miServo.attach(pinServo, minUs, maxUs)` (por ejemplo, `544` a `2400`). |
| **El ESP32 no arranca si se presiona el botón azul** | `GPIO 12` puesto a nivel bajo o alto forzado al encender | Evitar mantener presionado `btn2` (`GPIO 12`) durante el encendido o flasheo del microcontrolador. |
| **Parpadeo en la pantalla LCD al presionar rápido** | Uso de `lcd.clear()` en cada actualización | Sobrescribir espacios en blanco (`"   "`) al final del número en lugar de limpiar toda la pantalla. |
| **El LCD enciende sin texto** | Dirección I2C `0x3F` o contraste bajo | Cambiar `0x27` por `0x3F` en `LiquidCrystal_I2C lcd(...)` o ajustar el potenciómetro trasero del módulo I2C. |

---

## 🧠 Conceptos aprendidos

### 1. Control PWM para Servomotores
Los servomotores estándar interpretan el ancho del pulso positivo dentro de un periodo fijo de **20 ms** (`50 Hz`):

```text
  0°   (0%)   ──► Pulso de  500 µs  ┌─┐_________________┌─┐
  90°  (50%)  ──► Pulso de 1450 µs  ┌───┐_______________┌───┐
  180° (100%) ──► Pulso de 2400 µs  ┌─────┐_____________┌─────┐
                                    |<────── 20 ms ──────>|
```

### 2. Antirrebote (*Debounce*) no bloqueante
Al presionar un interruptor mecánico, los contactos rebotan durante algunos milisegundos generando múltiples pulsos falsos. Al comparar `millis() - ultimoTiempo > 200`, se filtran los rebotes sin detener la ejecución del microcontrolador con `delay()`.

---

## 📊 Flujo del programa

```text
               INICIO
                 │
                 ▼
  Inicializar Serial, LCD I2C y Servo (0°)
                 │
                 ▼
  Configurar Botones (GPIO 13 y 12 PULLUP)
                 │
                 ▼
  ┌──────► ¿Btn Subir (GPIO 13) == LOW?
  │              │
  │             SÍ ──► ¿Pasaron > 200 ms? ── SÍ ──► ¿Ángulo + 5 <= 180°?
  │              │                                        │
  │             NO                                       SÍ ──► Angulo += 5
  │              │                                              Mover Servo + LCD
  │              ▼                                              │
  │        ¿Btn Bajar (GPIO 12) == LOW? ◄───────────────────────┘
  │              │
  │             SÍ ──► ¿Pasaron > 200 ms? ── SÍ ──► ¿Ángulo - 5 >= 0°?
  │              │                                        │
  │             NO                                       SÍ ──► Angulo -= 5
  │              │                                              Mover Servo + LCD
  │              │                                              │
  └──────────────┴──────────────────────────────────────────────┘
```

---

## 📝 Actividad para el estudiante

Modifique el programa y el circuito para ampliar las capacidades de posicionamiento del servomotor:

### Nivel 1 — Básico
1. Corregir la unidad en la línea 1 del LCD para mostrar únicamente el símbolo de grados (`"Angulo: 90°  "`) sin la letra `"C"`, y evitar el parpadeo eliminando `lcd.clear()` dentro de `actualizarPantalla()`.
2. Agregar un tercer pulsador de **Home / Reset** en el **GPIO 14** que lleve el servomotor directamente a la posición central de `90°` (`50%`).

### Nivel 2 — Intermedio
1. Permitir **avance continuo** mientras se mantenga presionado el botón de subir o bajar (reduciendo el intervalo a `80 ms` tras mantenerlo presionado por más de `500 ms`).
2. Implementar el control de posición mediante un **potenciómetro** conectado a una entrada analógica (por ejemplo, `GPIO 34`) seleccionable mediante un interruptor de modo (`Manual / Automático`).

### Nivel 3 — Integración
1. Controlar la posición angular del servomotor de forma remota enviando comandos por **Monitor Serial** o mediante una interfaz web por **Wi-Fi** (`0` a `180`), sincronizando la lectura en la pantalla LCD.
2. Agregar un segundo servomotor para construir un mecanismo **Pan-Tilt** (2 grados de libertad) seleccionando el eje activo desde los pulsadores.

---

## 📈 Extensión: Actuadores mecatrónicos y robótica

A partir de esta arquitectura de control PWM con retroalimentación visual, el sistema puede escalarse hacia aplicaciones de automatización y robótica:

```text
  Interfaz (Botones / Potenciómetro / Wi-Fi) ──► ESP32 (Generador PWM) ──► Servomotor (Eje / Válvula / Pinza)
                                                   │
                                                   ▼
                                             LCD 16×2 I2C (Telemetría ° y %)
```

---

## 📌 Competencias desarrolladas

- Generación y calibración de señales **PWM** para servomotores en microcontroladores ESP32.
- Implementación de algoritmos antirrebote (*debounce*) no bloqueantes mediante `millis()`.
- Protección por software de límites mecánicos de operación (`0°` – `180°`).
- Escalado lineal de variables mediante `map()` y visualización de telemetría en **LCD 16×2 I2C**.
- Simulación de circuitos electromecánicos en Wokwi mediante archivos `diagram.json`.

---

## 👨‍💻 Autor

**Ángel de Jesús Alaniz Guerrero**  
**Astrid Atzin Vargas Torres**  
**Edgar Antonio Ramirez Torres**
Sistemas Embebidos — ESP32  
Práctica orientada al desarrollo de sistemas embebidos para control de actuadores, posicionamiento angular y automatización mecatrónica.
