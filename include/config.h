#ifndef CONFIG_H
#define CONFIG_H

static const int PIN_SENSOR_ECG = 36;
static const int PIN_BUZZER = 23;

static const int BPM_LIMITE_MIN = 50;
static const int BPM_LIMITE_MAX = 120;

static const char* WIFI_SSID = "Wokwi-GUEST";
static const char* WIFI_SENHA = "";

static const char* MQTT_BROKER = "broker.hivemq.com";
static const int MQTT_PORTA = 8884;

static const char* TOPICO_BPM = "mackenzie/10730804/ecg/bpm";
static const char* TOPICO_ALERTA = "mackenzie/10730804/ecg/alerta";
static const char* TOPICO_COMANDO_BUZZER = "mackenzie/10730804/ecg/buzzer";

static const unsigned long INTERVALO_LEITURA_MS = 3000;

#endif