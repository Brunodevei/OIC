_Sistema de Monitoramento Cardíaco IoT (Simulado)_
Este projeto apresenta um sistema IoT de monitoramento cardíaco desenvolvido e testado inteiramente em ambiente simulado, sem o uso de componentes físicos. A simulação do ESP32 roda no Wokwi, o código é feito no VS Code com PlatformIO e a troca de mensagens acontece via MQTT no broker público broker.hivemq.com.

_Funcionamento e Resultados_
Na simulação, um potenciômetro conectado a GPIO 36 (pino VP) representa o sinal do sensor cardíaco, enquanto um buzzer na GPIO 23 atua como alerta sonoro. O sistema verifica os batimentos por minuto (BPM) e dispara alertas sempre que o valor fica abaixo de 50 BPM ou acima de 120 BPM, além de aceitar comandos remotos (on e off) via MQTT para acionar ou desligar o buzzer. Durante os testes no ambiente simulado, com 4 medições para cada fluxo, o envio dos dados do sensor até o cliente MQTT teve tempo médio de 2,00 s, e o acionamento remoto do atuador teve resposta imediata, com média de 0,00 s.

_Organização do Repositório_
O código principal fica em src/main.cpp e as configurações de pinos, limites e MQTT estão em include/config.h, acompanhados pelos arquivos diagram.json e platformio.ini para reproduzir a simulação no Wokwi. Os diagramas, as capturas de tela dos testes estão organizados nas pastas docs/.

_Como Executar_
Para testar o projeto, basta abrir a pasta no VS Code com o PlatformIO, iniciar a simulação no Wokwi usando o diagram.json e acompanhar a troca de mensagens ou enviar comandos on e off pelo HiveMQ Websocket Client conectado a broker.hivemq.com.