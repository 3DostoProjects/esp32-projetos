# Projetos com ESP32

Automação residencial, painéis com toque, jogos em display e estudos com ESP32 e ESP32-S3.

Material aberto e gratuito para consulta, estudo e download. É a minha forma de retribuir o que aprendi com a comunidade open source.

## Projetos

| Projeto | O que faz |
| --- | --- |
| [Automação residencial com Nextion e Blynk](automacao-residencial-nextion-blynk/) | Liga 4 relés pela tela, pelo celular ou por botão, e mostra hora, temperatura e umidade. |
| [Painel touch 480x480 para 3 relés](painel-touch-480x480/) | Tela com toque que mostra hora, data, rede e temperatura da CPU, e liga até 3 cargas. |
| [Nível da caixa d'água no Blynk](nivel-caixa-dagua-blynk/) | Mede o volume de uma caixa de 500 litros e mostra no celular. |
| [Placa de jogos DostoLab](placa-de-jogos/) | Pinos, modelo de código e teste completo de uma placa para jogos com ESP32. |
| [Jogo Perdido no Espaço](jogo-perdido-no-espaco/) | Desvie das naves e dos robôs exploradores. Duas versões: para a placa de jogos e para o TTGO T-Display. |
| [Jogo Stunt Car](jogo-stunt-car/) | Carro que desvia dos outros na pista, em tela de 240x240. |
| [Jogo de Natal](jogo-de-natal/) | Ajude o Papai Noel a desviar das bolas que caem, cada vez mais rápido. |
| [Simulador gráfico em tempo real](simulador-grafico/) | Gráfico animado com valores de corrente, máximo, mínimo e média na tela. |
| [Ondas seno e cosseno](seno-e-cosseno/) | Desenha as duas ondas no Serial Plotter e na tela. |
| [FreeRTOS nos dois núcleos](freertos-dois-nucleos/) | Dois exemplos que rodam tarefas ao mesmo tempo nos dois núcleos do ESP32. |
| [LED RGB do ESP32-S3](led-rgb-esp32-s3/) | Mostra várias cores no LED RGB que já vem na placa. |
| [Tutorial da TFT_eSPI](tutorial-tft-espi/) | Quatro exemplos comentados, do primeiro texto até figuras com transparência. |

## Como usar

1. Baixe o repositório em **Code > Download ZIP** ou com `git clone`.
2. Abra a pasta do projeto e leia o README: lá estão o material, as ligações e as bibliotecas.
3. Se existir um `config.example.h`, copie para `config.h` e preencha com os seus dados. O `config.h` não vai para o Git.

## Antes de montar

Os códigos foram escritos a partir de 2021 e podem pedir ajustes nas versões atuais das bibliotecas. Confira as ligações antes de energizar o circuito.

## Licença

O arquivo [LICENSE](LICENSE) vale **só para o código que eu escrevi**. Ele não cobre trechos de outras pessoas, que continuam sendo dos seus autores e estão creditados no README do projeto. As bibliotecas seguem as próprias licenças.

Projetos com trechos de terceiros: [Jogo Perdido no Espaço](jogo-perdido-no-espaco/), [Jogo Stunt Car](jogo-stunt-car/), [Jogo de Natal](jogo-de-natal/).


## Outras coleções

- [Projetos com Arduino](https://github.com/3DostoProjects/arduino-projetos)
- [Projetos IoT com ESP8266](https://github.com/3DostoProjects/esp8266-iot)
- [Projetos com Raspberry Pi](https://github.com/3DostoProjects/raspberry-pi-projetos)
- [CLP com Arduino](https://github.com/3DostoProjects/clp-arduino)

---

**Dostoiewsky Carvalho** | [DostoLab Tecnologia LTDA](https://dostolab.com.br)
