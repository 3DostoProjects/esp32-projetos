# Nível da caixa d'água no Blynk

Mede o volume de uma caixa de 500 litros e mostra no celular.

## Objetivo

Saber quanta água tem sem subir para olhar.

## Material

- ESP32 DevKit V1
- Sensor ultrassônico HC-SR04

## Ligações

| Componente | Pino |
| --- | --- |
| HC-SR04 Trigger | 2 |
| HC-SR04 Echo | 4 (use um divisor de tensão para 3,3 V) |

## Bibliotecas

As bibliotecas não acompanham o projeto. Instale pelos links oficiais:

- [Blynk](https://github.com/blynkkk/blynk-library)

## Como usar

1. Copie config.example.h para config.h e preencha.
2. Ajuste as alturas: o código está pronto para sensor a 720 mm do fundo e água máxima a 140 mm do sensor.
3. Abra a pasta do código na Arduino IDE, escolha a placa e a porta e clique em Carregar.
4. No aplicativo, crie um mostrador no pino virtual V1.

## Observações

Projeto de agosto de 2021, feito para o Blynk antigo. No Blynk atual é preciso informar também o Template ID.

---

**Dostoiewsky Carvalho** | [DostoLab Tecnologia LTDA](https://dostolab.com.br)
