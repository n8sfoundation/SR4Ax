// N8S Pedals - ESP32 por Bluetooth Classic (SPP)
// Envia lineas con el formato:  freno,acelerador   (ej.: 1523,3890)
// Aparece en el PC como un puerto COM Bluetooth llamado "N8S Pedals".
//
// Requiere un ESP32 clasico (ESP32-WROOM / DevKit). Los ESP32-S3 y C3 NO tienen
// Bluetooth Classic y no compilaran este sketch.
//
// Conexion de cada pedal (potenciometro o sensor hall de 3.3 V):
//   VCC -> 3V3   |   GND -> GND   |   Senal -> IO32 (freno) / IO33 (acelerador)
// IMPORTANTE: la senal nunca debe superar 3.3 V en el pin del ESP32.

#include "BluetoothSerial.h"

#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error "Esta placa no tiene Bluetooth Classic. Usa un ESP32 clasico (ESP32 Dev Module)."
#endif

BluetoothSerial SerialBT;

const char* BT_NAME = "N8S Pedals";  // nombre que veras al emparejar
const int BRAKE_PIN = 32;            // freno
const int GAS_PIN = 33;              // acelerador
const bool SALIDA_USB = true;        // true: envia tambien por USB (util para depurar)
const unsigned long BAUD_USB = 115200;
const int MUESTRAS = 8;              // lecturas promediadas para reducir ruido

int leerSuavizado(int pin) {
  long suma = 0;
  for (int i = 0; i < MUESTRAS; i++) {
    suma += analogRead(pin);
  }
  return suma / MUESTRAS;
}

void setup() {
  if (SALIDA_USB) {
    Serial.begin(BAUD_USB);
  }

  analogReadResolution(12);                     // 0..4095
  analogSetPinAttenuation(BRAKE_PIN, ADC_11db);  // rango ~0..3.3 V
  analogSetPinAttenuation(GAS_PIN, ADC_11db);

  SerialBT.begin(BT_NAME);
}

void loop() {
  int freno = leerSuavizado(BRAKE_PIN);
  int gas = leerSuavizado(GAS_PIN);

  char linea[16];
  snprintf(linea, sizeof(linea), "%d,%d", freno, gas);

  if (SerialBT.hasClient()) {
    SerialBT.println(linea);
  }
  if (SALIDA_USB) {
    Serial.println(linea);
  }

  delay(10); // ~100 lecturas por segundo, suficiente y estable por Bluetooth
}
