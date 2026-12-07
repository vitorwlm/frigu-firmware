# Frigu — firmware da ESP32-S3-CAM

Firmware do mini frigorífico do Frigu (Projeto Interdisciplinar 2, 2026/2027), para a Goouuu ESP32-S3-CAM (N16R8) com câmara OV3660, feito em PlatformIO com o framework Arduino.

## O que faz

- Lê a temperatura e a humidade (SHT41) de 2 em 2 s e envia para o Supabase de 30 em 30 s (tabela `leituras`).
- Regista a abertura e o fecho da porta (reed switch, tabela `eventos`).
- Liga a ventoinha acima da temperatura-alvo escolhida na app e desliga 2 °C abaixo.
- De 5 em 5 min vai buscar a temperatura-alvo (tabela `configuracao`).
- Tira uma foto quando a porta fecha ou quando a app pede "Tirar foto agora" (vê o pedido de 10 em 10 s). Envia a foto à Edge Function `analisar-foto`, que usa o Gemini.

## Ligações

| Componente | GPIO |
|---|---|
| SHT41 SDA / SCL | 41 / 42 |
| Reed switch da porta | 14 |
| MOSFET da ventoinha | 21 |
| MOSFET do LED | 47 |

Os pinos e os tempos estão em `include/config.h`.

## Ficheiros

- `src/main.cpp`: setup e loop
- `src/sensor.cpp`: leitura do SHT41
- `src/porta.cpp`: estado da porta
- `src/ventoinha.cpp`: termóstato da ventoinha
- `src/camara.cpp`: câmara, LED e envio da foto
- `src/supabase.cpp`: Wi-Fi e pedidos ao Supabase
- `include/config.h`: pinos, tempos e termóstato
- `include/secrets.example.h`: modelo do `secrets.h`

## Como compilar

1. Abre a pasta no VS Code com a extensão PlatformIO.
2. Copia `include/secrets.example.h` para `include/secrets.h` e preenche o Wi-Fi (2,4 GHz), o URL e a chave publishable do Supabase e o `DEVICE_TOKEN`.
3. Faz Build e Upload. Abre o Monitor Série a 115200. Escrever `f` tira uma foto de teste.

## Relacionado

- App Android: [Frigo-App-Flutter](https://github.com/vitorwlm/Frigo-App-Flutter)
