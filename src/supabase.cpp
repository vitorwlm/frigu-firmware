// =====================================================================
//  supabase.cpp — Wi-Fi e envio de dados para o Supabase
// =====================================================================
//  A "REST automática" do Supabase funciona assim:
//    POST .../rest/v1/leituras  com  {"temperatura":4.2,"humidade":60}
//    -> cria uma linha nova na tabela "leituras".
//  O texto entre { } chama-se JSON: é o formato que o Supabase entende.
//  Dentro de uma String, as aspas escrevem-se  \"  (senão a String acabava ali).
#include <Arduino.h>
#include <WiFi.h>              // ligar à rede Wi-Fi
#include <WiFiClientSecure.h>  // ligações seguras (HTTPS)
#include <HTTPClient.h>        // pedidos à internet (GET e POST)
#include "config.h"            // limites do alvo
#include "secrets.h"           // passwords e chaves
#include "supabase.h"

void ligarWifi() {
  WiFi.mode(WIFI_STA);          // a placa liga-se a um router
  WiFi.setSleep(false);         // sem poupança de energia: ligação mais estável
  WiFi.setAutoReconnect(true);  // se a rede cair, volta a ligar sozinha
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  // Tenta durante 20 s. Se não der, o frigorífico continua a funcionar,
  // só não envia dados.
  Serial.print("[WIFI] a ligar");
  int tentativas = 0;
  while (WiFi.status() != WL_CONNECTED && tentativas < 40) {
    delay(500);
    Serial.print(".");
    tentativas = tentativas + 1;
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("[WIFI] ligado! IP: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("[WIFI] nao liguei (vou continuar a tentar sozinho)");
  }
}

// Envia um JSON para uma tabela. Usada pelas 3 funções a seguir.
void enviar(String tabela, String json) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("[REDE] sem Wi-Fi, nao enviei");
    return;
  }

  WiFiClientSecure ligacao;
  ligacao.setInsecure();  // não verifica o certificado (chega para um protótipo)

  HTTPClient http;
  http.begin(ligacao, String(SUPABASE_URL) + "/rest/v1/" + tabela);
  http.addHeader("apikey", SUPABASE_KEY);              // a nossa chave do Supabase
  http.addHeader("Content-Type", "application/json");  // "vou mandar-te JSON"
  http.addHeader("Prefer", "return=minimal");          // "não me devolvas a linha"
  http.setTimeout(15000);                              // desiste ao fim de 15 s

  int codigo = http.POST(json);
  http.end();

  if (codigo == 201) {  // 201 = "criado": a linha entrou na tabela
    Serial.println("[REDE] " + tabela + " <- " + json);
  } else {
    // 401/403 = chave ou permissões (RLS) | 404 = tabela não existe | negativo = sem ligação
    Serial.println("[REDE] erro em " + tabela + ": codigo " + String(codigo));
  }
}

void enviarLeitura(float temperatura, float humidade) {
  // String(numero, 1) escreve o número com 1 casa decimal: 4.2
  enviar("leituras", "{\"temperatura\":" + String(temperatura, 1) +
                     ",\"humidade\":" + String(humidade, 1) + "}");
}

void enviarPortaAberta() {
  enviar("eventos", "{\"tipo\":\"porta_aberta\"}");
}

void enviarPortaFechada(unsigned long segundos) {
  enviar("eventos", "{\"tipo\":\"porta_fechada\",\"duracao_s\":" + String(segundos) + "}");
}

// Pergunta ao Supabase a temperatura-alvo escolhida na app.
// Se não conseguir, devolve a que já tínhamos ("atual").
float lerTemperaturaAlvo(float atual) {
  if (WiFi.status() != WL_CONNECTED) {
    return atual;
  }

  WiFiClientSecure ligacao;
  ligacao.setInsecure();
  HTTPClient http;
  http.begin(ligacao, String(SUPABASE_URL) +
                      "/rest/v1/configuracao?chave=eq.temp_alvo&select=valor");
  http.addHeader("apikey", SUPABASE_KEY);
  http.setTimeout(15000);

  float alvo = atual;
  if (http.GET() == 200) {  // 200 = "ok, aqui tens"
    String resposta = http.getString();  // vem assim: [{"valor":"5"}]

    // Procurar  "valor":"  e ler o que vem a seguir até às próximas aspas
    int inicio = resposta.indexOf("\"valor\":\"");
    if (inicio >= 0) {
      inicio = inicio + 9;  // salta os 9 caracteres de  "valor":"
      int fim = resposta.indexOf("\"", inicio);
      float novo = resposta.substring(inicio, fim).toFloat();

      if (novo > ALVO_MINIMO && novo < ALVO_MAXIMO) {  // só aceita valores com sentido
        alvo = novo;
      }
    }
  }
  http.end();
  return alvo;
}

// Pergunta ao Supabase se a app pediu uma foto ("Tirar foto agora").
// A app escreve a hora do pedido em configuracao.pedir_foto; nós guardamos
// o último valor visto e, se mudar, é porque há um pedido novo.
// Devolve true se é para tirar foto.
String pedidoAnterior = "";  // último valor de pedir_foto que vimos
bool primeiraVez = true;      // true até à primeira resposta

bool haPedidoDeFoto() {
  if (WiFi.status() != WL_CONNECTED) {
    return false;
  }

  WiFiClientSecure ligacao;
  ligacao.setInsecure();
  HTTPClient http;
  http.begin(ligacao, String(SUPABASE_URL) +
                      "/rest/v1/configuracao?chave=eq.pedir_foto&select=valor");
  http.addHeader("apikey", SUPABASE_KEY);
  http.setTimeout(15000);

  String pedido = pedidoAnterior;
  bool respondeu = false;
  if (http.GET() == 200) {
    respondeu = true;
    String resposta = http.getString();  // vem assim: [{"valor":"2026-12-07T12:00:00Z"}]
    int inicio = resposta.indexOf("\"valor\":\"");
    if (inicio >= 0) {
      inicio = inicio + 9;
      int fim = resposta.indexOf("\"", inicio);
      pedido = resposta.substring(inicio, fim);
    }
  }
  http.end();

  if (respondeu == false) {
    return false;  // sem resposta: tentamos daqui a 10 s
  }

  // Ao ligar a placa só guardamos o valor: um pedido antigo não conta
  if (primeiraVez) {
    primeiraVez = false;
    pedidoAnterior = pedido;
    return false;
  }

  if (pedido != pedidoAnterior && pedido != "") {
    pedidoAnterior = pedido;
    Serial.println("[REDE] a app pediu uma foto");
    return true;
  }
  return false;
}
