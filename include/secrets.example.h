// secrets.example.h — MODELO do secrets.h
// Copia este ficheiro para secrets.h (na mesma pasta) e põe lá os teus dados.
// O secrets.h fica fora do GitHub (.gitignore): nunca o partilhes.
#pragma once

// Wi-Fi (rede de 2,4 GHz)
#define WIFI_SSID      "nome_da_rede"
#define WIFI_PASSWORD  "password_da_rede"

// Supabase -> Project Settings -> API
#define SUPABASE_URL   "https://xxxxxxxxxxxx.supabase.co"
#define SUPABASE_KEY   "sb_publishable_..."   // a publishable, NUNCA a sb_secret_

// O mesmo valor que está nos secrets da Edge Function analisar-foto
#define DEVICE_TOKEN   "o_teu_device_token"
