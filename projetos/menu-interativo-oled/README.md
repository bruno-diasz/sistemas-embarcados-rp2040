# Menu Interativo no Display OLED

Sistema de menu interativo para a BitDogLab (RP2040) exibido em um display OLED SSD1306 e navegado pelo joystick analógico onboard. Ao pressionar o botão do joystick, o usuário executa um dos três subprogramas disponíveis.

## Opções do menu

1. **Led Joystick:** controla a intensidade dos LEDs a partir da leitura dos eixos analógicos do joystick (`programs/led_joystick.c`).
2. **Tocar Buzzer:** reproduz o tema de Star Wars no buzzer usando PWM (`programs/buzzer.c`).
3. **Led PWM:** varia gradualmente o brilho do LED com modulação por largura de pulso (`programs/ledpwm.c`).

## Mapeamento de pinos (BitDogLab)

| Componente | GPIO | Interface |
| --- | --- | --- |
| Display OLED SSD1306 (SDA / SCL) | 14 / 15 | I2C1 |
| Joystick eixo Y / X | 26 / 27 | ADC0 / ADC1 |
| Botão do joystick | 22 | GPIO (pull-up) |
| Buzzer | 21 | PWM |

## Compilação

```bash
mkdir build && cd build
cmake ..
make -j4
```

