// =====================================================================
//  camara.cpp — tirar a foto e enviá-la para a Edge Function
// =====================================================================
//  Nota sobre o  *  e o  ->  que aparecem aqui:
//  a foto é grande (centenas de KB), por isso a biblioteca não nos dá a
//  foto em si, dá-nos o "endereço" de onde ela está guardada na memória.
//  Isso chama-se um ponteiro e escreve-se com  *  (ex.: camera_fb_t* foto).
//  Para ler uma coisa de dentro dele usa-se  ->  (ex.: foto->len = tamanho).
#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include "esp_camera.h"
#include "config.h"
#include "secrets.h"
#include "camara.h"

bool camaraOk = false;

void iniciarCamara() {
  pinMode(PINO_LED, OUTPUT);
  digitalWrite(PINO_LED, LOW);

  camera_config_t config = {};  // {} = começa com todas as definições a zero

  // Pinos da câmara nesta placa (Goouuu ESP32-S3-CAM). Não mexer.
  config.pin_pwdn  = -1;   // -1 = não está ligado
  config.pin_reset = -1;
  config.pin_xclk  = 15;
  config.pin_sccb_sda = 4;
  config.pin_sccb_scl = 5;
  config.pin_d7 = 16;
  config.pin_d6 = 17;
  config.pin_d5 = 18;
  config.pin_d4 = 12;
  config.pin_d3 = 10;
  config.pin_d2 = 8;
  config.pin_d1 = 9;
  config.pin_d0 = 11;
  config.pin_vsync = 6;
  config.pin_href  = 7;
  config.pin_pclk  = 13;
  config.sccb_i2c_port = 1;  // a câmara usa o I2C 1; o sensor usa o I2C 0

  config.xclk_freq_hz = 10000000;  // relógio da câmara: 10 MHz (mais estável)
  config.ledc_timer   = LEDC_TIMER_0;
  config.ledc_channel = LEDC_CHANNEL_0;

  // Como queremos a foto
  config.pixel_format = PIXFORMAT_JPEG;      // já comprimida, como um .jpg
  config.frame_size   = FRAMESIZE_UXGA;      // 1600 x 1200 píxeis
  config.jpeg_quality = 12;                  // 10 = melhor e pesada, 20 = pior e leve
  config.fb_count     = 1;                   // espaço para 1 foto de cada vez
  config.fb_location  = CAMERA_FB_IN_PSRAM;  // guardar na PSRAM (memória extra de 8 MB)
  config.grab_mode    = CAMERA_GRAB_WHEN_EMPTY;

  if (esp_camera_init(&config) != ESP_OK) {
    Serial.println("[CAM] erro - ve a fita da camara e se a PSRAM esta ativa");
    return;
  }

  // A câmara está montada ao contrário: virar a imagem na vertical
  sensor_t* definicoes = esp_camera_sensor_get();
  definicoes->set_vflip(definicoes, 1);

  camaraOk = true;
  Serial.println("[CAM] pronta");
}

void tirarEEnviarFoto() {
  if (camaraOk == false || WiFi.status() != WL_CONNECTED) {
    Serial.println("[CAM] sem camara ou sem Wi-Fi, nao tirei foto");
    return;
  }

  // 1. Acender a luz e esperar que a câmara se ajuste
  digitalWrite(PINO_LED, HIGH);
  delay(400);

  // 2. As primeiras fotos saem escuras ou esverdeadas: deitamos 2 fora
  for (int i = 0; i < 2; i++) {
    camera_fb_t* lixo = esp_camera_fb_get();
    if (lixo != NULL) {
      esp_camera_fb_return(lixo);  // "devolver" = libertar a memória
    }
  }

  // 3. A foto a sério
  camera_fb_t* foto = esp_camera_fb_get();
  digitalWrite(PINO_LED, LOW);

  if (foto == NULL) {  // NULL = "não há nada": a foto falhou
    Serial.println("[CAM] a foto falhou");
    return;
  }
  Serial.println("[CAM] foto tirada: " + String(foto->len) + " bytes");

  // 4. Enviar. O Wi-Fi desta placa às vezes falha: tentamos até 3 vezes.
  for (int tentativa = 1; tentativa <= 3; tentativa++) {
    WiFiClientSecure ligacao;
    ligacao.setInsecure();
    HTTPClient http;
    http.begin(ligacao, String(SUPABASE_URL) + "/functions/v1/analisar-foto");
    http.addHeader("apikey", SUPABASE_KEY);
    http.addHeader("x-device-token", DEVICE_TOKEN);  // prova que é a nossa placa
    http.addHeader("Content-Type", "image/jpeg");    // "vou mandar-te uma imagem"
    http.setTimeout(60000);  // o Gemini pode demorar: esperamos até 60 s

    Serial.println("[CAM] a enviar (tentativa " + String(tentativa) + " de 3)...");
    int codigo = http.POST(foto->buf, foto->len);  // buf = bytes da foto, len = tamanho

    if (codigo == 200) {
      Serial.println("[CAM] analisada! " + http.getString());
      http.end();
      break;  // correu bem: sai das tentativas
    }

    Serial.println("[CAM] falhou (codigo " + String(codigo) + ")");
    http.end();

    // 401 = DEVICE_TOKEN errado: repetir não resolve.
    // READ_TIMEOUT = a foto chegou e o Gemini ainda está a trabalhar:
    // repetir faria a mesma foto ser analisada 2 vezes.
    if (codigo == 401 || codigo == HTTPC_ERROR_READ_TIMEOUT) {
      break;
    }
    delay(2000);  // espera 2 s antes de tentar outra vez
  }

  esp_camera_fb_return(foto);  // libertar a memória da foto
}
