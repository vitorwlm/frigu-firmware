// supabase.h — funções da internet: Wi-Fi e Supabase
#pragma once

void ligarWifi();                                    // liga ao Wi-Fi (chamar no setup)
void enviarLeitura(float temperatura, float humidade);
void enviarPortaAberta();
void enviarPortaFechada(unsigned long segundos);
float lerTemperaturaAlvo(float atual);               // devolve o alvo da app (ou o atual, se falhar)
bool haPedidoDeFoto();                               // true = a app carregou em "Tirar foto agora"
