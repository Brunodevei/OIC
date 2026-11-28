#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include "config.h"

WiFiClient clienteWiFi;
PubSubClient clienteMQTT(clienteWiFi);

unsigned long ultimoCicloMs = 0;
bool estadoAlerta = false;

void atualizarBuzzer(bool ligar, const char* origem) {
  unsigned long instanteMs = millis();
  digitalWrite(PIN_BUZZER, ligar ? HIGH : LOW);
  estadoAlerta = ligar;
  Serial.printf("[ATUADOR | %lu ms] Buzzer %s (origem: %s)\n",
                instanteMs,
                ligar ? "LIGADO" : "DESLIGADO",
                origem);
}

void callbackMQTT(char* topico, byte* payload, unsigned int tamanho) {
  unsigned long instanteRecebimentoMs = millis();
  String mensagem = "";
  for (unsigned int i = 0; i < tamanho; i++) {
    mensagem += (char)payload[i];
  }
  mensagem.trim();

  Serial.printf("[MQTT RX | %lu ms] Topico: %s | Mensagem: %s\n",
                instanteRecebimentoMs,
                topico,
                mensagem.c_str());

  if (String(topico) == TOPICO_COMANDO_BUZZER) {
    if (mensagem.equalsIgnoreCase("ON") || mensagem == "1") {
      atualizarBuzzer(true, "comando_mqtt");
    } else if (mensagem.equalsIgnoreCase("OFF") || mensagem == "0") {
      atualizarBuzzer(false, "comando_mqtt");
    }
  }
}

void conectarWiFi() {
  if (WiFi.status() == WL_CONNECTED) {
    return;
  }

  Serial.printf("[WIFI | %lu ms] Conectando em %s", millis(), WIFI_SSID);
  WiFi.begin(WIFI_SSID, WIFI_SENHA);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.printf("\n[WIFI | %lu ms] Conectado! IP: %s\n",
                millis(),
                WiFi.localIP().toString().c_str());
}

void conectarMQTT() {
  while (!clienteMQTT.connected()) {
    unsigned long instanteTentativaMs = millis();
    String clientId = "ESP32_ECG_10730804_" + String(random(0xffff), HEX);

    Serial.printf("[MQTT | %lu ms] Conectando ao broker %s:%d...\n",
                  instanteTentativaMs,
                  MQTT_BROKER,
                  MQTT_PORTA);

    if (clienteMQTT.connect(clientId.c_str())) {
      Serial.printf("[MQTT | %lu ms] Conectado como %s\n", millis(), clientId.c_str());
      clienteMQTT.subscribe(TOPICO_COMANDO_BUZZER);
      Serial.printf("[MQTT | %lu ms] Assinado topico: %s\n", millis(), TOPICO_COMANDO_BUZZER);
    } else {
      Serial.printf("[MQTT | %lu ms] Falha (rc=%d). Tentando novamente em 2s...\n",
                    millis(),
                    clienteMQTT.state());
      delay(2000);
    }
  }
}

int calcularBPMSimulado(int leituraADC) {
  return map(leituraADC, 0, 4095, 40, 150);
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_SENSOR_ECG, INPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_BUZZER, LOW);

  Serial.printf("[SISTEMA | %lu ms] Inicializando prototipo (simulacao sem pecas fisicas)\n", millis());
  conectarWiFi();

  clienteMQTT.setServer(MQTT_BROKER, MQTT_PORTA);
  clienteMQTT.setCallback(callbackMQTT);
  conectarMQTT();
}

void loop() {
  conectarWiFi();
  if (!clienteMQTT.connected()) {
    conectarMQTT();
  }
  clienteMQTT.loop();

  unsigned long agoraMs = millis();
  if (agoraMs - ultimoCicloMs >= INTERVALO_LEITURA_MS) {
    ultimoCicloMs = agoraMs;

    unsigned long tLeituraMs = millis();
    int leituraADC = analogRead(PIN_SENSOR_ECG);
    int bpm = calcularBPMSimulado(leituraADC);

    bool foraDaFaixa = (bpm < BPM_LIMITE_MIN) || (bpm > BPM_LIMITE_MAX);
    atualizarBuzzer(foraDaFaixa, "limite_bpm");

    Serial.printf("[SENSOR | %lu ms] ADC=%d | BPM=%d | ForaFaixa=%s\n",
                  tLeituraMs,
                  leituraADC,
                  bpm,
                  foraDaFaixa ? "SIM" : "NAO");

    char bufBPM[12];
    snprintf(bufBPM, sizeof(bufBPM), "%d", bpm);
    const char* statusAlerta = foraDaFaixa ? "ALERTA" : "NORMAL";

    unsigned long tPublicacaoMs = millis();
    bool publicadoBPM = clienteMQTT.publish(TOPICO_BPM, bufBPM);
    bool publicadoAlerta = clienteMQTT.publish(TOPICO_ALERTA, statusAlerta);

    Serial.printf("[MQTT TX | %lu ms] BPM=%s (enviado=%s) | Alerta=%s (enviado=%s)\n",
                  tPublicacaoMs,
                  bufBPM,
                  publicadoBPM ? "SIM" : "NAO",
                  statusAlerta,
                  publicadoAlerta ? "SIM" : "NAO");
  }
}