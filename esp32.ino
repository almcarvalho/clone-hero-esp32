#include <WiFi.h>
#include <WiFiManager.h>
#include <WiFiUdp.h>

// =============================
// CONFIGURAÇÕES
// =============================

const char* NOME_PORTAL = "GUITARRA_CLONE_HERO";
const char* SENHA_PORTAL = "12345678";

const int LED_AZUL = 2;

WiFiManager wm;
WiFiUDP udp;

const int PORTA_UDP = 4210;
IPAddress broadcastIP(255, 255, 255, 255);

bool portalAberto = false;

// =============================
// BOTÕES
// =============================

const int BTN_VERDE    = 13;
const int BTN_VERMELHO = 12;
const int BTN_AMARELO  = 14;
const int BTN_AZUL     = 27;
const int BTN_LARANJA  = 26;
const int BTN_PALHETA  = 25;
const int BTN_START    = 33;

const int totalBotoes = 7;

int botoes[totalBotoes] = {
  BTN_VERDE,
  BTN_VERMELHO,
  BTN_AMARELO,
  BTN_AZUL,
  BTN_LARANJA,
  BTN_PALHETA,
  BTN_START
};

String nomes[totalBotoes] = {
  "GREEN",
  "RED",
  "YELLOW",
  "BLUE",
  "ORANGE",
  "STRUM",
  "START"
};

bool estadoAnterior[totalBotoes];
unsigned long ultimoDebounce[totalBotoes];

const unsigned long debounceDelay = 30;

// =============================
// CALLBACK PORTAL
// =============================

void configModeCallback(WiFiManager *myWiFiManager) {
  Serial.println("Portal WiFi aberto");
  Serial.println(myWiFiManager->getConfigPortalSSID());

  portalAberto = true;
}

// =============================
// ENVIAR COMANDO UDP
// =============================

void enviarComando(String botao, String acao) {
  String mensagem = botao + ":" + acao;

  udp.beginPacket(broadcastIP, PORTA_UDP);
  udp.print(mensagem);
  udp.endPacket();

  Serial.println("Enviado: " + mensagem);
}

// =============================
// SETUP
// =============================

void setup() {
  Serial.begin(115200);

  pinMode(LED_AZUL, OUTPUT);
  digitalWrite(LED_AZUL, LOW);

  for (int i = 0; i < totalBotoes; i++) {
    pinMode(botoes[i], INPUT_PULLUP);
    estadoAnterior[i] = digitalRead(botoes[i]);
    ultimoDebounce[i] = 0;
  }

  wm.setAPCallback(configModeCallback);

  // Modo não bloqueante
  // Permite o LED piscar enquanto o portal está aberto
  wm.setConfigPortalBlocking(false);

  wm.autoConnect(NOME_PORTAL, SENHA_PORTAL);

  udp.begin(PORTA_UDP);

  Serial.println("Sistema iniciado");
}

// =============================
// LOOP
// =============================

void loop() {
  wm.process();

  controlarLedWiFi();

  if (WiFi.status() != WL_CONNECTED) {
    return;
  }

  lerBotoes();
}

// =============================
// CONTROLE DO LED
// =============================

void controlarLedWiFi() {
  static unsigned long ultimoPisca = 0;
  static bool estadoLed = false;

  if (WiFi.status() == WL_CONNECTED) {
    portalAberto = false;
    digitalWrite(LED_AZUL, HIGH);
  }
  else if (portalAberto) {
    if (millis() - ultimoPisca > 300) {
      ultimoPisca = millis();
      estadoLed = !estadoLed;
      digitalWrite(LED_AZUL, estadoLed);
    }
  }
  else {
    digitalWrite(LED_AZUL, LOW);
  }
}

// =============================
// LEITURA DOS BOTÕES
// =============================

void lerBotoes() {
  for (int i = 0; i < totalBotoes; i++) {
    bool leituraAtual = digitalRead(botoes[i]);

    if (leituraAtual != estadoAnterior[i]) {
      if (millis() - ultimoDebounce[i] > debounceDelay) {
        ultimoDebounce[i] = millis();
        estadoAnterior[i] = leituraAtual;

        if (leituraAtual == LOW) {
          enviarComando(nomes[i], "DOWN");
        } else {
          enviarComando(nomes[i], "UP");
        }
      }
    }
  }
}
