# Jogo Stunt Car

Carro que desvia dos outros na pista, em tela de 240x240.

## Objetivo

Usar 4 botões, vidas, pontos e velocidade crescente num jogo completo.

## Material

- Placa de jogos com display 1.3" 240x240 (ST7789)

## Ligações

| Componente | Pino |
| --- | --- |
| Cima, esquerda, direita, baixo | 13, 12, 14 e 27 |
| Buzzer | 19 |
| LED | 33 |

## Bibliotecas

As bibliotecas não acompanham o projeto. Instale pelos links oficiais:

- [TFT_eSPI](https://github.com/Bodmer/TFT_eSPI)
- [Tone32](https://github.com/lbernstone/Tone32)

## Como usar

1. Configure a TFT_eSPI com o Setup24_ST7789 e os pinos da placa de jogos.
2. Abra a pasta do código na Arduino IDE, escolha a placa e a porta e clique em Carregar.

## Observações

As figuras do jogo foram redesenhadas para esta publicação, porque as originais eram imagens de terceiros.

## Créditos

A lógica dos obstáculos parte dos tutoriais de jogos do canal Volos Projects ([VolosR no GitHub](https://github.com/VolosR/SpaceWars)).

## Licença

O arquivo [LICENSE](../LICENSE) vale **só para a minha parte** deste projeto. Os trechos de Volos Projects continuam sendo dos seus autores e não estão cobertos por essa licença. Para usar esses trechos fora do estudo, consulte o autor original.

---

**Dostoiewsky Carvalho** | [DostoLab Tecnologia LTDA](https://dostolab.com.br)
