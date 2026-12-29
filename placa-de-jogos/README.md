# Placa de jogos DostoLab

Pinos, modelo de código e teste completo de uma placa para jogos com ESP32.

## Objetivo

Servir de base para os jogos desta coleção: joystick, botões, buzzer, LED e display.

## Material

- ESP32 DevKit
- Display TFT 1.8" (ST7735) ou 1.3" (ST7789)
- Joystick, 5 botões, buzzer e LED

## Ligações

| Componente | Pino |
| --- | --- |
| Cima, esquerda, direita, baixo | 13, 12, 14 e 27 |
| Botão de tiro | 26 |
| Botão do joystick | 25 |
| Joystick X e Y | 34 e 35 |
| Buzzer | 19 |
| LED | 33 |
| Sensor de toque | 32 |
| Display MOSI e SCLK | 2 e 15 |
| Display DC e RST | 16 e 4 |
| Display CS (só o 1.8") | 17 |

## Bibliotecas

As bibliotecas não acompanham o projeto. Instale pelos links oficiais:

- [TFT_eSPI](https://github.com/Bodmer/TFT_eSPI)
- [Tone32](https://github.com/lbernstone/Tone32)

## Como usar

1. Configure o display no arquivo User_Setup.h da TFT_eSPI com os pinos da tabela.
2. Abra a pasta do código na Arduino IDE, escolha a placa e a porta e clique em Carregar.
3. Comece pelo teste, que confere botões, joystick, som e tela.

---

**Dostoiewsky Carvalho** | [DostoLab Tecnologia LTDA](https://dostolab.com.br)
