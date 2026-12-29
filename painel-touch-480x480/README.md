# Painel touch 480x480 para 3 relés

Tela com toque que mostra hora, data, rede e temperatura da CPU, e liga até 3 cargas.

## Objetivo

Ter um painel de parede com relógio de internet e botões na tela.

## Material

- Placa ESP32-4848S040 (ESP32-S3 com display de 480x480 e toque GT911)
- Módulo de 3 relés

## Ligações

| Componente | Pino |
| --- | --- |
| Relés 1, 2 e 3 | 1, 2 e 40 |
| Toque SDA e SCL | 19 e 45 |
| Luz do display | 38 |

## Bibliotecas

As bibliotecas não acompanham o projeto. Instale pelos links oficiais:

- [Arduino_GFX](https://github.com/moononournation/Arduino_GFX)
- [TAMC_GT911](https://github.com/TAMCTec/gt911-arduino)
- [NTPClient](https://github.com/arduino-libraries/NTPClient)

## Como usar

1. Copie config.example.h para config.h e preencha com o seu Wi-Fi.
2. Baixe a TAMC_GT911 e troque Touch_GT911 por TAMC_GT911 no código. O projeto usava uma cópia renomeada dessa biblioteca.
3. Abra a pasta do código na Arduino IDE, escolha a placa e a porta e clique em Carregar.

## Observações

O código foi escrito em abril de 2024 com uma versão antiga da Arduino_GFX, que ainda tinha a classe Arduino_ST7701_RGBPanel. Em versões novas pode ser preciso adaptar a criação do display.

---

**Dostoiewsky Carvalho** | [DostoLab Tecnologia LTDA](https://dostolab.com.br)
