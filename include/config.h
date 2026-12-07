// =====================================================================
//  config.h — os números que podes mudar, todos no mesmo sítio
// =====================================================================
//  Os ficheiros .cpp que precisam destes valores fazem  #include "config.h"
#pragma once  // "só incluir este ficheiro uma vez" (evita erros de repetição)

// ---------- Pinos: em que "pernas" da placa está ligado cada componente ----------
const int PINO_SDA       = 41;  // fio de dados do sensor SHT41
const int PINO_SCL       = 42;  // fio de relógio do sensor SHT41
const int PINO_PORTA     = 14;  // reed switch da porta
const int PINO_VENTOINHA = 21;  // MOSFET que liga a ventoinha
const int PINO_LED       = 47;  // MOSFET que liga o LED (luz para a foto)

// ---------- Tempos (em milissegundos: 1000 = 1 segundo) ----------
const unsigned long TEMPO_ENTRE_LEITURAS = 2000;    // ler o sensor: 2 s
const unsigned long TEMPO_ENTRE_ENVIOS   = 30000;   // enviar ao Supabase: 30 s
const unsigned long TEMPO_ENTRE_ALVOS    = 300000;  // perguntar a temperatura-alvo: 5 min
const unsigned long TEMPO_ENTRE_PEDIDOS  = 10000;   // ver se a app pediu uma foto: 10 s
const unsigned long TEMPO_MINIMO_VENT    = 60000;   // ventoinha muda no máximo 1 vez por minuto

// ---------- Termóstato ----------
// O alvo é a temperatura MÁXIMA escolhida na app (configuracao.temp_alvo).
const float TEMPERATURA_ALVO_INICIAL = 5.0;  // usada até chegar o valor da app
const float HISTERESE = 2.0;                 // desliga 2 °C abaixo do alvo (ver ventoinha.cpp)
const float ALVO_MINIMO = 0.0;               // valores da app fora disto são ignorados
const float ALVO_MAXIMO = 15.0;
