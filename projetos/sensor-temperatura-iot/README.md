# Sensor de Temperatura IoT com ThingSpeak

Aplicação em C para Raspberry Pi Pico W que realiza a leitura do sensor interno de temperatura do RP2040 (`ADC4`) e envia os valores periodicamente para um canal do **ThingSpeak** via Wi-Fi usando a pilha `lwIP`.

## Funcionamento

1. Inicializa o ADC interno e o módulo Wi-Fi (`cyw43_arch`) em modo estação (STA).
2. Conecta à rede Wi-Fi configurada.
3. A cada 15 segundos, resolve o host `api.thingspeak.com` via DNS, abre uma conexão TCP na porta 80 e envia uma requisição HTTP GET atualizando o `field3` com a temperatura lida.

## Configuração antes de compilar

Atualize as credenciais em [`SensorTemperatura.c`](SensorTemperatura.c):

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

