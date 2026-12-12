#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include "ledpwm.h"

const uint LED = 12; // Pino do LED conectado
const uint16_t PERIOD = 2000; // Período do PWM
const float DIVIDER_PWM = 16.0; // Divisor de clock do PWM
const uint16_t LED_STEP = 100; // Passo de incremento/decremento
uint16_t led_level = 100; // Nível inicial do PWM
uint slice; // Slice do PWM

// Configuração do PWM
void setup_pwm() {
    gpio_set_function(LED, GPIO_FUNC_PWM);
    slice = pwm_gpio_to_slice_num(LED);
    pwm_set_clkdiv(slice, DIVIDER_PWM);
    pwm_set_wrap(slice, PERIOD);
    pwm_set_gpio_level(LED, led_level);
    pwm_set_enabled(slice, true);
}

// Restaura as configurações padrão do pino do LED
static void restore_pwm_defaults() {
    pwm_set_enabled(slice, false); // Desabilita o PWM
    gpio_set_function(LED, GPIO_FUNC_NULL); // Restaura o pino para função padrão
    gpio_init(LED); // Reinicializa o pino
    gpio_set_dir(LED, GPIO_OUT); // Define o pino como saída
    gpio_put(LED, 0); // Desliga o LED
}

// Função principal do LED PWM
void led_pwm() {
    uint up_down = 1; // Variável para controlar se o nível do LED aumenta ou diminui
    setup_pwm(); // Configura o PWM

    while (true) {
        pwm_set_gpio_level(LED, led_level); // Define o nível atual do PWM
        sleep_ms(200); // Pequeno delay para evitar leituras muito rápidas

        if (!gpio_get(22)) { // Usa o botão já configurado no main
            restore_pwm_defaults(); // Restaura as configurações padrão
            return; // Sai da função
        }

        if (up_down) {
            led_level += LED_STEP; // Incrementa o nível do LED
            if (led_level >= PERIOD) up_down = 0; // Muda direção para diminuir
        } else {
            led_level -= LED_STEP; // Decrementa o nível do LED
            if (led_level <= LED_STEP) up_down = 1; // Muda direção para aumentar
        }
    }
}