// sensor.h — a "lista de funções" do sensor de temperatura e humidade.
//
// O que é um ficheiro .h? É como o índice de um livro: diz que funções
// existem no sensor.cpp, para o main.cpp as poder usar.
#pragma once

void iniciarSensor();      // prepara o sensor (chamar no setup)
bool lerSensor();          // faz uma leitura; devolve true se correu bem
float obterTemperatura();  // última temperatura lida (°C)
float obterHumidade();     // última humidade lida (%)
