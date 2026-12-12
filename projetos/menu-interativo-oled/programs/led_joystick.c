#include <stdio.h>
#include "hardware/adc.h"
#include "hardware/pwm.h"
#include "pico/stdlib.h"
#include "led_joystick.h"

const int LED_B = 12; // Pino do LED azul
const int LED_R = 13; // Pino do LED vermelho
const float DIVIDER_PWM1 = 16.0; // Divisor de clock do PWM
const uint16_t PERIOD1 = 4096; // Período do PWM
uint16_t led_b_level = 100; // Nível inicial do LED azul
uint16_t led_r_level = 100; // Nível inicial do LED vermelho
uint slice_led_b, slice_led_r; // Slices de PWM para os LEDs

// Configuração do PWM para um LED
void setup_pwm_led(uint led, uint *slice, uint16_t level) {
    gpio_set_function(led, GPIO_FUNC_PWM);
    *slice = pwm_gpio_to_slice_num(led);
    pwm_set_clkdiv(*slice, DIVIDER_PWM1);
    pwm_set_wrap(*slice, PERIOD1);
    pwm_set_gpio_level(led, level);
    pwm_set_enabled(*slice, true);
}

// Restaura as configurações padrão dos pinos dos LEDs
static void restore_joystick_defaults() {
    pwm_set_enabled(slice_led_b, false); // Desabilita o PWM do LED azul
    pwm_set_enabled(slice_led_r, false); // Desabilita o PWM do LED vermelho
    gpio_set_function(LED_B, GPIO_FUNC_NULL); // Restaura o pino do LED azul
    gpio_set_function(LED_R, GPIO_FUNC_NULL); // Restaura o pino do LED vermelho
    gpio_init(LED_B); // Reinicializa o pino do LED azul
    gpio_init(LED_R); // Reinicializa o pino do LED vermelho
    gpio_set_dir(LED_B, GPIO_OUT); // Define o pino do LED azul como saída
    gpio_set_dir(LED_R, GPIO_OUT); // Define o pino do LED vermelho como saída
    gpio_put(LED_B, 0); // Desliga o LED azul
    gpio_put(LED_R, 0); // Desliga o LED vermelho
}

// Função principal do LED Joystick
void led_joystick() {
    uint16_t vrx_value, vry_value; // Variáveis para os valores do joystick
    setup_pwm_led(LED_B, &slice_led_b, led_b_level); // Configura o LED azul
    setup_pwm_led(LED_R, &slice_led_r, led_r_level); // Configura o LED vermelho

    while (1) {
        sleep_ms(200); // Pequeno delay para evitar leituras muito rápidas

        // Lê os eixos do joystick (ADC já configurado no main)
        adc_select_input(0); // Eixo X
        vrx_value = adc_read();
        adc_select_input(1); // Eixo Y
        vry_value = adc_read();

        pwm_set_gpio_level(LED_B, vrx_value); // Ajusta o LED azul
        pwm_set_gpio_level(LED_R, vry_value); // Ajusta o LED vermelho

        if (!gpio_get(22)) { // Usa o botão já configurado no main
            restore_joystick_defaults(); // Restaura as configurações padrão
            return; // Sai da função
        }
    }
}