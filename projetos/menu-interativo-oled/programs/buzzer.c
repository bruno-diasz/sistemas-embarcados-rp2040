#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include "hardware/clocks.h"
#include "buzzer.h"

const uint star_wars_notes[] = {
    988, 988, 0, 988,
    0, 2093, 988, 0,
    3136, 0, 0, 0,
    1568, 0, 0, 0,

    2093, 0, 0, 1568,
    0, 0, 1319, 0,
    0, 1760, 0, 1976,
    0, 1865, 1760, 0,

    1568, 988, 3136,
    3520, 0, 2794, 3136,
    0, 988, 0, 2093,
    2349, 1976, 0, 0,

    2093, 0, 0, 1568,
    0, 0, 1319, 0,
    0, 1760, 0, 1976,
    0, 1865, 1760, 0,

    1568, 988, 3136,
    3520, 0, 2794, 3136,
    0, 988, 0, 2093,
    2349, 1976, 0, 0
};

// Duração das notas em milissegundos
const uint note_duration[] = {
    83, 83, 83, 83,
    83, 83, 83, 83,
    83, 83, 83, 83,
    83, 83, 83, 83,

    83, 83, 83, 83,
    83, 83, 83, 83,
    83, 83, 83, 83,
    83, 83, 83, 83,

    111, 111, 111,
    83, 83, 83, 83,
    83, 83, 83, 83,
    83, 83, 83, 83,

    83, 83, 83, 83,
    83, 83, 83, 83,
    83, 83, 83, 83,
    83, 83, 83, 83,

    111, 111, 111,
    83, 83, 83, 83,
    83, 83, 83, 83,
    83, 83, 83, 83,
};

// Inicializa o PWM no pino do buzzer
void pwm_init_buzzer(uint pin) {
    gpio_set_function(pin, GPIO_FUNC_PWM);
    uint slice_num = pwm_gpio_to_slice_num(pin);
    pwm_config config = pwm_get_default_config();
    pwm_config_set_clkdiv(&config, 4.0f); // Ajusta divisor de clock
    pwm_init(slice_num, &config, true);
    pwm_set_gpio_level(pin, 0); // Desliga o PWM inicialmente
}

// Toca uma nota com a frequência e duração especificadas
void play_tone(uint pin, uint frequency, uint duration_ms) {
    uint slice_num = pwm_gpio_to_slice_num(pin);
    uint32_t clock_freq = clock_get_hz(clk_sys);
    uint32_t top = clock_freq / frequency - 1;

    pwm_set_wrap(slice_num, top);
    pwm_set_gpio_level(pin, top / 2); // 50% de duty cycle

    sleep_ms(duration_ms);

    pwm_set_gpio_level(pin, 0); // Desliga o som após a duração
    sleep_ms(50); // Pausa entre notas
}

// Restaura as configurações padrão do pino do buzzer
static void restore_buzzer_defaults(uint pin) {
    uint slice_num = pwm_gpio_to_slice_num(pin);
    pwm_set_enabled(slice_num, false);
    gpio_set_function(pin, GPIO_FUNC_NULL);
    gpio_init(pin);
    gpio_set_dir(pin, GPIO_OUT);
    gpio_put(pin, 0);
}


// Função principal para tocar a música
void play_star_wars(uint pin) {
    sleep_ms(200);
    for (int i = 0; i < sizeof(star_wars_notes) / sizeof(star_wars_notes[0]); i++) {
        pwm_init_buzzer(21);
        if (!gpio_get(22)) { 
            restore_buzzer_defaults(pin);
            return;
        }    
        if (star_wars_notes[i] == 0) {
            sleep_ms(note_duration[i]);
        } else {
            play_tone(pin, star_wars_notes[i], note_duration[i]);
        }    
    }    
}    
