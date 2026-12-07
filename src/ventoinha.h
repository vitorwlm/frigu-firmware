// ventoinha.h — funções da ventoinha (termóstato)
#pragma once

void iniciarVentoinha();                          // começa desligada (chamar no setup)
void termostato(float temperatura, float alvo);   // decide se liga ou desliga
bool ventoinhaLigada();                           // true = está a trabalhar
