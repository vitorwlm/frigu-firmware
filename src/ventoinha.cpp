// =====================================================================
//  ventoinha.cpp — termóstato: decide se a ventoinha liga ou desliga
// =====================================================================
//  A ventoinha mete ar da sala dentro do frigorífico (desde 24 nov não há
//  arca de gelo). O alvo é a temperatura máxima escolhida na app.
//  Exemplo com alvo = 5 °C e histerese = 2 °C:
//    - acima de 5 °C  -> liga a ventoinha (está quente demais)
//    - abaixo de 3 °C -> desliga
//    - entre 3 e 5 °C -> não mexe
//  Com ar da sala não se chega aos 5 °C: a ventoinha fica ligada e, na
//  apresentação, os estados do frigorífico mostram-se com a Demonstração da app.
//  Esta margem evita que a ventoinha esteja sempre a ligar e desligar.
#include <Arduino.h>
#include "config.h"
#include "ventoinha.h"

bool ligada = false;
unsigned long ultimaMudanca = 0;  // 0 = ainda nunca mudou

void iniciarVentoinha() {
  pinMode(PINO_VENTOINHA, OUTPUT);
  digitalWrite(PINO_VENTOINHA, LOW);  // LOW = desligada
}

void termostato(float temperatura, float alvo) {
  // A ventoinha mudou há menos de 1 minuto? Então espera.
  if (ultimaMudanca != 0 && millis() - ultimaMudanca < TEMPO_MINIMO_VENT) {
    return;
  }

  if (ligada == false && temperatura > alvo) {
    digitalWrite(PINO_VENTOINHA, HIGH);
    ligada = true;
    ultimaMudanca = millis();
    Serial.println("[VENT] LIGADA");
  }

  if (ligada == true && temperatura < alvo - HISTERESE) {
    digitalWrite(PINO_VENTOINHA, LOW);
    ligada = false;
    ultimaMudanca = millis();
    Serial.println("[VENT] desligada");
  }
}

bool ventoinhaLigada() {
  return ligada;
}
