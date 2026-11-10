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

// Variable para almacenar el ángulo actual (empezamos en 0 grados)
int anguloActual = 0;
const int paso = 5; // Grados que se mueven por cada pulsación

// Variables para control antirrebote (debounce) de los botones
unsigned long ultimoTiempoSubir = 0;
unsigned long ultimoTiempoBajar = 0;
const unsigned long tiempoDebounce = 200; // milisegundos

void setup() {
  Serial.begin(115200);

  // Configurar botones con resistencia Pull-Up interna (se presionan conectando a GND)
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