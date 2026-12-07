// porta.h — funções da porta (reed switch)
#pragma once

// O que verPorta() pode responder
const int PORTA_IGUAL  = 0;  // nada mudou
const int PORTA_ABRIU  = 1;
const int PORTA_FECHOU = 2;

void iniciarPorta();                  // prepara o pino (chamar no setup)
int verPorta();                       // devolve PORTA_IGUAL, PORTA_ABRIU ou PORTA_FECHOU
unsigned long segundosAberta();       // quanto tempo esteve aberta da última vez
