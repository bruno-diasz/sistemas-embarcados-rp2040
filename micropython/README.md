# Experimentos em MicroPython

Testes iniciais executados na Raspberry Pi Pico / BitDogLab com MicroPython antes da transição completa para C com Pico SDK.

- [`blink/blink.py`](blink/blink.py): alterna o estado do LED onboard a cada 1 segundo com tratamento de interrupção pelo teclado.
- [`brilha-estrelinha-rgb/brilha_estrelinha_rgb.py`](brilha-estrelinha-rgb/brilha_estrelinha_rgb.py): reproduz a melodia "Brilha, Brilha, Estrelinha" em um buzzer PWM (GPIO 4) enquanto altera a cor de um LED RGB via PWM (GPIOs 11, 12 e 13) de acordo com cada nota musical.

