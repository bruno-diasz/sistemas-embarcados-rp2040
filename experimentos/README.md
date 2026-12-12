# Experimentos em C (Pico SDK)

Testes focados em periféricos individuais do RP2040 / BitDogLab desenvolvidos antes ou durante a integração dos projetos principais.

| Experimento | O que testa | Principais arquivos |
| --- | --- | --- |
| [`blink`](blink/) | Controle básico de GPIO e LED onboard (compatível com Pico e Pico W via `cyw43_arch`). | `blink.c` |
| [`buzzer-botao-pwm`](buzzer-botao-pwm/) | Leitura de botão em GPIO 5 (pull-up) acionando buzzer em GPIO 21 via PWM a 2320 Hz. | `semaforo.c` |
| [`mario-music-buzzer`](mario-music-buzzer/) | Reprodução da melodia principal de Super Mario em buzzer PWM (GPIO 21) com LED sincronizado (GPIO 12). | `MarioMusic.c` |
| [`microfone-dma-neopixel`](microfone-dma-neopixel/) | Amostragem de áudio do microfone onboard (ADC2 / GPIO 28) via DMA com visualização em matriz 5x5 WS2818B controlada por PIO (GPIO 7). | `microphone_dma.c`, `neopixel.c`, `ws2818b.pio`, `Readme.md` |
| [`oled-ssd1306`](oled-ssd1306/) | Comunicação I2C1 (GPIO 14/15 a 400 kHz), desenho de linhas e exibição de texto no display SSD1306. | `ssd1306.c` |
| [`thingspeak-tcp`](thingspeak-tcp/) | Conexão Wi-Fi, resolução DNS e requisição HTTP GET via `lwIP` para o ThingSpeak. | `think4.c` |

> Em `thingspeak-tcp/think4.c`, substitua `WIFI_SSID`, `WIFI_PASS` e `THINGSPEAK_WRITE_API_KEY` pelas suas credenciais antes de compilar.

