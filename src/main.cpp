// =====================================================================
//  FRIGU — programa da ESP32-S3-CAM do mini frigorífico (PI2)
// =====================================================================
//  Este ficheiro só organiza o trabalho. Cada parte está no seu ficheiro:
//    sensor.cpp    -> temperatura e humidade (SHT41)
//    ventoinha.cpp -> termóstato
//    porta.cpp     -> porta aberta / fechada
//    camara.cpp    -> foto e envio para o Gemini
//    supabase.cpp  -> Wi-Fi e envio de dados
//    config.h      -> pinos e tempos (os números que podes mudar)
//
//  Testar a câmara: no Monitor Série (115200) escreve a letra f.
// =====================================================================
#include <Arduino.h>
#include "config.h"
#include "sensor.h"
#include "ventoinha.h"
#include "porta.h"
#include "camara.h"
#include "supabase.h"

float temperaturaAlvo = TEMPERATURA_ALVO_INICIAL;
bool sensorOk = false;

// millis() = milissegundos desde que a placa ligou.
// Guardamos quando fizemos cada coisa para saber se já está na hora outra vez.
unsigned long ultimaLeitura = 0;
unsigned long ultimoEnvio = 0;
unsigned long ultimoAlvo = 0;
unsigned long ultimoPedido = 0;


// SETUP — corre uma vez quando a placa liga
void setup() {
  iniciarVentoinha();  // primeiro: ventoinha desligada

  Serial.begin(115200);
  delay(1500);  // dá tempo de abrir o Monitor Série
  Serial.println("\n===== FRIGU a arrancar =====");

  iniciarSensor();
  iniciarCamara();
  iniciarPorta();
  ligarWifi();
  temperaturaAlvo = lerTemperaturaAlvo(temperaturaAlvo);

  Serial.println("===== pronto! =====");
}


// LOOP — repete-se para sempre
void loop() {
  // 1. Porta: vê-se em todas as voltas
  int porta = verPorta();
  if (porta == PORTA_ABRIU) {
    enviarPortaAberta();
  }
  if (porta == PORTA_FECHOU) {
    enviarPortaFechada(segundosAberta());
    tirarEEnviarFoto();  // pode ter entrado ou saído comida
  }

  // 2. Sensor e termóstato, de 2 em 2 s
  if (millis() - ultimaLeitura >= TEMPO_ENTRE_LEITURAS) {
    ultimaLeitura = millis();
    sensorOk = lerSensor();
    if (sensorOk) {
      termostato(obterTemperatura(), temperaturaAlvo);
    }
  }

  // 3. Enviar temperatura e humidade, de 30 em 30 s
  if (millis() - ultimoEnvio >= TEMPO_ENTRE_ENVIOS) {
    ultimoEnvio = millis();
    if (sensorOk) {
      enviarLeitura(obterTemperatura(), obterHumidade());
    }
  }

  // 4. Ver se a temperatura-alvo mudou na app, de 5 em 5 min
  if (millis() - ultimoAlvo >= TEMPO_ENTRE_ALVOS) {
    ultimoAlvo = millis();
    temperaturaAlvo = lerTemperaturaAlvo(temperaturaAlvo);
  }

  // 5. Ver se a app pediu uma foto, de 10 em 10 s
  if (millis() - ultimoPedido >= TEMPO_ENTRE_PEDIDOS) {
    ultimoPedido = millis();
    if (haPedidoDeFoto()) {
      tirarEEnviarFoto();
    }
  }

  // 6. Foto de teste: escrever f no Monitor Série
  if (Serial.available() > 0) {
    char letra = Serial.read();
    if (letra == 'f') {
      tirarEEnviarFoto();
    }
  }
}
