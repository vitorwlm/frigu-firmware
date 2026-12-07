// =====================================================================
//  porta.cpp — porta do frigorífico (reed switch + íman)
// =====================================================================
//  O reed switch é um interruptor que fecha quando o íman está perto.
//  Com INPUT_PULLUP:  porta fechada = íman perto = LOW
//                     porta aberta  = íman longe = HIGH
#include <Arduino.h>
#include "config.h"
#include "porta.h"

bool aberta = false;
unsigned long abriuEm = 0;
unsigned long duracao = 0;

void iniciarPorta() {
  pinMode(PINO_PORTA, INPUT_PULLUP);  // usa a resistência interna da placa
  aberta = (digitalRead(PINO_PORTA) == HIGH);

  if (aberta == true) {
    abriuEm = millis();
    Serial.println("[PORTA] ao ligar: aberta");
  } else {
    Serial.println("[PORTA] ao ligar: fechada");
  }
}

int verPorta() {
  bool agora = (digitalRead(PINO_PORTA) == HIGH);  // true = aberta

  if (agora == aberta) {
    return PORTA_IGUAL;
  }

  // Ao abrir/fechar, o contacto "salta" durante uns milissegundos.
  // Esperamos 50 ms e confirmamos que a mudança é verdadeira.
  delay(50);
  if ((digitalRead(PINO_PORTA) == HIGH) != agora) {
    return PORTA_IGUAL;  // foi só um salto
  }

  aberta = agora;

  if (aberta == true) {
    abriuEm = millis();
    Serial.println("[PORTA] aberta");
    return PORTA_ABRIU;
  }

  duracao = (millis() - abriuEm) / 1000;  // milissegundos -> segundos
  Serial.println("[PORTA] fechada (esteve " + String(duracao) + " s aberta)");
  return PORTA_FECHOU;
}

unsigned long segundosAberta() {
  return duracao;
}
