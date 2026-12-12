# Incubadora IoT com Controle Térmico

Projeto final desenvolvido durante o EmbarcaTech na placa BitDogLab (Raspberry Pi Pico W). O sistema monitora e regula a temperatura alvo de uma incubadora, acompanha a contagem regressiva de dias de incubação, exibe o estado em tempo real em um display OLED e envia telemetria para a nuvem via ThingSpeak.

## Funcionalidades

- **Leitura e regulação térmica:** lê o sensor interno de temperatura do RP2040 (`ADC4`) e ajusta o duty cycle do PWM nos LEDs que simulam o elemento aquecedor para manter a temperatura entre 37,4 °C e 37,8 °C.
- **Temporização por hardware:** utiliza `repeating_timer` com período de 1 segundo para atualizar leituras, decrementar o contador de 30 dias e controlar o intervalo de envio à nuvem (a cada 20 segundos).
- **Interface local:** exibe temperatura atual, dias restantes e nível de potência no display OLED SSD1306 via I2C.
- **Alerta sonoro:** aciona o buzzer via PWM quando a contagem de dias chega a zero.
- **Telemetria IoT:** conecta ao Wi-Fi com `cyw43_arch`, resolve o endereço do `api.thingspeak.com` via DNS (`lwIP`) e envia os dados por HTTP GET sobre TCP.

## Mapeamento de pinos (BitDogLab)

| Componente | GPIO | Interface |
| --- | --- | --- |
| Display OLED SSD1306 (SDA / SCL) | 14 / 15 | I2C1 |
| LED Vermelho (aquecimento) | 13 | PWM |
| LED Verde (aquecimento) | 11 | PWM |
| Buzzer | 21 | PWM |
| Sensor de temperatura interno | Interno | ADC4 |

## Configuração antes de compilar

Edite o início de [`ProjetoFinal.c`](ProjetoFinal.c) e informe suas credenciais:

```c
#define WIFI_SSID "SEU_WIFI_SSID"
#define WIFI_PASS "SUA_SENHA_WIFI"
#define API_KEY "SUA_THINGSPEAK_API_KEY"
```

## Compilação

```bash
mkdir build && cd build
cmake ..
make -j4
```

