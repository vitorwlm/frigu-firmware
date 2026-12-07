// =====================================================================
//  sensor.cpp — sensor de temperatura e humidade SHT41
// =====================================================================
#include <Arduino.h>
#include <Wire.h>             // I2C: os 2 fios de dados do sensor
#include <Adafruit_SHT4x.h>   // biblioteca que sabe falar com o SHT41
#include "config.h"
#include "sensor.h"

Adafruit_SHT4x sht;           // o "objeto" que representa o sensor
float temperatura = 0;
float humidade = 0;

void iniciarSensor() {
  Wire.begin(PINO_SDA, PINO_SCL);  // ligar o I2C nos pinos 41 e 42

  if (sht.begin(&Wire)) {
    sht.setPrecision(SHT4X_HIGH_PRECISION);  // leitura mais precisa
    sht.setHeater(SHT4X_NO_HEATER);          // sem aquecedor interno
    Serial.println("[SENSOR] ok");
  } else {
    Serial.println("[SENSOR] nao responde - ve os fios SDA/SCL e os 3,3 V");
  }
}

bool lerSensor() {
  sensors_event_t hum, temp;  // "caixinhas" onde a biblioteca põe os valores

  if (sht.getEvent(&hum, &temp)) {
    temperatura = temp.temperature;
    humidade = hum.relative_humidity;
    return true;
  }

  // A leitura falhou: tenta ligar o sensor outra vez (fio solto?)
  Serial.println("[SENSOR] a leitura falhou");
  sht.begin(&Wire);
  return false;
}

float obterTemperatura() {
  return temperatura;
}

float obterHumidade() {
  return humidade;
}
