# Jogo Perdido no Espaço

Desvie das naves e dos robôs exploradores. Duas versões: para a placa de jogos e para o TTGO T-Display.

## Objetivo

Aprender a mover figuras, detectar batidas e contar pontos numa tela pequena.

## Material

- Versão 160x128: placa de jogos com display 1.8"
- Versão 135x240: LilyGO TTGO T-Display

## Ligações

| Componente | Pino |
| --- | --- |
| Placa de jogos: joystick X e Y | 34 e 35 |
| Placa de jogos: tiro, buzzer e LED | 26, 19 e 33 |
| T-Display | botões da própria placa |

## Bibliotecas

As bibliotecas não acompanham o projeto. Instale pelos links oficiais:

- [TFT_eSPI](https://github.com/Bodmer/TFT_eSPI)
- [Tone32](https://github.com/lbernstone/Tone32)

## Como usar

1. Configure a TFT_eSPI para o seu display. No T-Display, use o Setup25_TTGO_T_Display.
2. Abra a pasta do código na Arduino IDE, escolha a placa e a porta e clique em Carregar.

## Observações

As figuras do jogo foram redesenhadas para esta publicação, porque as originais eram imagens de terceiros.

## Créditos

A estrutura do jogo parte dos tutoriais de jogos do canal Volos Projects ([VolosR no GitHub](https://github.com/VolosR/SpaceWars)).

## Licença

O arquivo [LICENSE](../LICENSE) vale **só para a minha parte** deste projeto. Os trechos de Volos Projects continuam sendo dos seus autores e não estão cobertos por essa licença. Para usar esses trechos fora do estudo, consulte o autor original.

---

**Dostoiewsky Carvalho** | [DostoLab Tecnologia LTDA](https://dostolab.com.br)
