# Automação residencial com Nextion e Blynk

Liga 4 relés pela tela, pelo celular ou por botão, e mostra hora, temperatura e umidade.

## Objetivo

Controlar a casa de três formas ao mesmo tempo, com tudo sincronizado.

## Material

- Placa ESP32 Automação (AutoCore Robótica) com ESP32 DevKit V1
- Display Nextion
- Sensor DHT11
- Relógio RTC DS1307 (I2C)

## Ligações

| Componente | Pino |
| --- | --- |
| Relés K1, K2, K3 e K4 | 13, 12, 27 e 26 |
| Entrada digital I1 (botão) | 35 |
| DHT11 | 14 |
| RTC SDA e SCL | 21 e 22 |
| Nextion RX2 e TX2 | 16 e 17 |

## Bibliotecas

As bibliotecas não acompanham o projeto. Instale pelos links oficiais:

- [Blynk](https://github.com/blynkkk/blynk-library)
- [ITEADLIB_Arduino_Nextion](https://github.com/itead/ITEADLIB_Arduino_Nextion)
- [DHT sensor library](https://github.com/adafruit/DHT-sensor-library)
- [RTClib](https://github.com/adafruit/RTClib)

## Como usar

1. Copie config.example.h para config.h e preencha com o seu Wi-Fi e o seu token do Blynk.
2. Abra a pasta do código na Arduino IDE, escolha a placa e a porta e clique em Carregar.
3. Para usar sem internet, abra a versão local, que não precisa de config.h.
4. Para acertar a hora, siga o comentário rtc.adjust no código.

## Observações

O desenho da tela Nextion não acompanha o código porque a versão guardada tem dados pessoais. Crie duas páginas com os componentes n0 e n1 (hora e minuto, página 0), bt0 a bt3, n3 (temperatura) e n4 (umidade), na página 1, com os mesmos IDs do início do código.

Pinos virtuais do Blynk: V0 e V1 relé 1, V6 relé 2, V8 relé 3, V7 relé 4, V4 todos em sequência, V5 temperatura, V3 umidade, V2 tempo ligado.

Trabalhar com relés em 127 V ou 220 V exige cuidado e conhecimento de instalações elétricas.

## Créditos

A placa ESP32 Automação é da AutoCore Robótica, com hardware projetado por Bruno Raniere ([código de exemplo dele](https://github.com/profBrunoRaniere/esp32automacao)).

---

**Dostoiewsky Carvalho** | [DostoLab Tecnologia LTDA](https://dostolab.com.br)
