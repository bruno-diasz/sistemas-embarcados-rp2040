# Semáforo com Display OLED

Implementação de um semáforo para a BitDogLab combinando sinalização visual no LED RGB, solicitação de travessia por botão e mensagens de orientação exibidas em tempo real no display OLED SSD1306.

## Funcionamento

- **Sinal vermelho:** acende o LED vermelho e exibe `SINAL VERMELHO / AGUARDE` por até 8 segundos, verificando continuamente se o botão A foi pressionado.
- **Botão acionado:** quando o pedestre pressiona o botão A durante o vermelho, o tempo de atenção (amarelo) passa para 5 segundos e o tempo de travessia (verde) passa para 10 segundos.
- **Ciclo padrão:** sem acionamento do botão, o amarelo dura 2 segundos e o verde dura 8 segundos.

## Mapeamento de pinos (BitDogLab)

| Componente | GPIO | Interface |
| --- | --- | --- |
| LED RGB (R / G / B) | 13 / 11 / 12 | GPIO |
| Botão A | 5 | GPIO (pull-up) |
| Display OLED SSD1306 (SDA / SCL) | 14 / 15 | I2C1 |

## Compilação

```bash
mkdir build && cd build
cmake ..
make -j4
```

