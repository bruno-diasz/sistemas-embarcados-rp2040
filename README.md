# EmbarcaTech: Sistemas Embarcados com RP2040

Repositório de projetos e experimentos desenvolvidos durante a formação **EmbarcaTech**, utilizando a placa **BitDogLab** (baseada no microcontrolador **Raspberry Pi Pico W / RP2040**) em linguagem **C** com o **Pico SDK**, além de protótipos iniciais em **MicroPython** e simulações no **Wokwi**.

## Conceitos e periféricos trabalhados

- **Linguagens e SDKs:** C (Pico SDK, CMake) e MicroPython
- **Periféricos do RP2040:** GPIO, ADC (joystick analógico, sensor de temperatura interno e microfone), PWM (LEDs RGB e buzzer), Timers repetitivos, DMA e PIO (matriz de LEDs WS2818B)
- **Comunicação e rede:** I2C (display OLED SSD1306), Wi-Fi com driver `cyw43_arch` e pilha TCP/IP `lwIP` (resolução DNS e requisições HTTP GET para ThingSpeak)
- **Simulação:** Wokwi para validação de circuitos e lógica de semáforo

## Estrutura do repositório

```text
embarca_tech/
├── projetos/                     # Aplicações completas com integração de periféricos
│   ├── incubadora-iot/           # Controle térmico com PWM, OLED, buzzer e ThingSpeak
│   ├── menu-interativo-oled/     # Menu no OLED navegado por joystick com 3 subprogramas
│   ├── semaforo-oled/            # Semáforo com LED RGB, botão de pedestre e status no OLED
│   ├── semaforo-pedestres-wokwi/ # Simulação Wokwi de semáforo com alerta sonoro
│   └── sensor-temperatura-iot/   # Leitura do sensor interno (ADC4) enviada ao ThingSpeak
├── experimentos/                 # Testes isolados de periféricos e protocolos em C
│   ├── blink/                    # Blink no LED onboard (Pico / Pico W)
│   ├── buzzer-botao-pwm/         # Acionamento de buzzer PWM por botão em pull-up
│   ├── mario-music-buzzer/       # Melodia do Super Mario no buzzer PWM com LED
│   ├── microfone-dma-neopixel/   # Amostragem ADC + DMA com barra de intensidade WS2818B
│   ├── oled-ssd1306/             # Teste de texto e linhas no display OLED via I2C
│   └── thingspeak-tcp/           # Teste de conexão Wi-Fi, DNS e HTTP GET no ThingSpeak
└── micropython/                  # Primeiros testes rápidos em MicroPython
    ├── blink/                    # Blink simples do LED onboard
    └── brilha-estrelinha-rgb/    # Melodia no buzzer PWM sincronizada com LED RGB
```

## Projetos principais

| Projeto | Descrição | Periféricos e protocolos |
| --- | --- | --- |
| [incubadora-iot](projetos/incubadora-iot/) | Controlador de incubadora que regula a temperatura entre 37,4 °C e 37,8 °C via PWM, conta 30 dias em timer de hardware, aciona alerta no buzzer ao fim do ciclo, exibe dados no OLED e envia telemetria ao ThingSpeak. | ADC4, PWM, I2C (SSD1306), Timer, Buzzer, Wi-Fi (`cyw43`), lwIP (DNS/TCP/HTTP) |
| [menu-interativo-oled](projetos/menu-interativo-oled/) | Interface de menu no display OLED controlada pelo joystick analógico da BitDogLab, permitindo selecionar e executar três modos: controle de LED pelo joystick, tema de Star Wars no buzzer e controle de LED por PWM. | ADC (eixos X/Y), GPIO (botão do joystick), I2C (SSD1306), PWM |
| [semaforo-oled](projetos/semaforo-oled/) | Semáforo implementado na BitDogLab com LED RGB, botão de solicitação de travessia e mensagens de orientação exibidas em tempo real no display OLED. | GPIO (LED RGB e botão), I2C (SSD1306) |
| [semaforo-pedestres-wokwi](projetos/semaforo-pedestres-wokwi/) | Projeto de semáforo de veículos e pedestres com travessia acionada por botão e sinalização sonora em buzzer PWM, pronto para execução no simulador Wokwi. | GPIO (LEDs e botão), PWM (buzzer), Wokwi |
| [sensor-temperatura-iot](projetos/sensor-temperatura-iot/) | Leitura periódica do sensor interno de temperatura do RP2040 e envio automático dos dados a cada 15 segundos para um canal do ThingSpeak via TCP/HTTP. | ADC4, Wi-Fi (`cyw43`), lwIP (DNS/TCP/HTTP) |

## Experimentos e estudos

- [experimentos/blink](experimentos/blink/): teste básico de GPIO e LED onboard com suporte a Pico e Pico W.
- [experimentos/buzzer-botao-pwm](experimentos/buzzer-botao-pwm/): leitura de botão com pull-up interno para disparar sinal sonoro PWM de 2320 Hz.
- [experimentos/mario-music-buzzer](experimentos/mario-music-buzzer/): síntese da melodia do tema principal de Super Mario em buzzer via PWM sincronizado com LED.
- [experimentos/microfone-dma-neopixel](experimentos/microfone-dma-neopixel/): captura contínua de áudio do microfone onboard usando ADC + DMA e visualização de intensidade na matriz 5x5 de LEDs WS2818B controlada por PIO.
- [experimentos/oled-ssd1306](experimentos/oled-ssd1306/): inicialização I2C a 400 kHz, desenho de linhas e escrita de texto no display SSD1306.
- [experimentos/thingspeak-tcp](experimentos/thingspeak-tcp/): prova de conceito para conexão Wi-Fi, resolução DNS e requisição HTTP GET com `lwIP`.
- [micropython/brilha-estrelinha-rgb](micropython/brilha-estrelinha-rgb/): execução da melodia "Brilha, Brilha, Estrelinha" no buzzer com mudança de cor do LED RGB por nota.
- [micropython/blink](micropython/blink/): primeiro teste de alternância do LED onboard em MicroPython.

## Como compilar os projetos em C

### Pré-requisitos

- [Raspberry Pi Pico SDK](https://github.com/raspberrypi/pico-sdk) instalado e variável de ambiente `PICO_SDK_PATH` configurada
- CMake (3.13+), Ninja ou Make e compilador `arm-none-eabi-gcc`
- Opcional: extensão oficial **Raspberry Pi Pico** no VS Code

### Passos de compilação

```bash
cd projetos/menu-interativo-oled
mkdir build && cd build
cmake ..
make -j4
```

O processo gera um arquivo `.uf2` dentro da pasta `build/`. Para gravar na placa, conecte a Raspberry Pi Pico / BitDogLab segurando o botão `BOOTSEL` e copie o arquivo `.uf2` para a unidade montada.

> **Nota sobre projetos com Wi-Fi (ThingSpeak):** antes de compilar `incubadora-iot`, `sensor-temperatura-iot` ou `thingspeak-tcp`, substitua os placeholders `WIFI_SSID`, `WIFI_PASS` e `API_KEY` (ou `THINGSPEAK_WRITE_API_KEY`) pelas suas credenciais reais no arquivo `.c` correspondente.

## Licença

Este repositório está licenciado sob a [GNU General Public License v3.0](LICENSE).

