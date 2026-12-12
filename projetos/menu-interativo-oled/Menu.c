#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "programs/buzzer.h"
#include "programs/ledpwm.h"
#include "programs/led_joystick.h"
#include "pico/stdlib.h"
#include "pico/binary_info.h"
#include "inc/ssd1306.h"
#include "hardware/i2c.h"
#include "hardware/adc.h"
#include "hardware/pwm.h"
#include "hardware/clocks.h"

// Configuração do pino do buzzer
#define BUZZER_PIN 21

const uint I2C_SDA = 14;
const uint I2C_SCL = 15;

int main() {
  stdio_init_all();   // Inicializa os tipos stdio padrão presentes ligados ao binário

  // Inicializa o conversor analógico-digital (ADC)
  adc_init();

  // Configura os pinos GPIO 26 e 27 como entradas de ADC (alta impedância, sem resistores pull-up)
  adc_gpio_init(26);
  adc_gpio_init(27);
  // Conifgurando Botao

  gpio_init(22);
  gpio_set_dir(22, GPIO_IN);
  gpio_pull_up(22);
  // Inicialização do i2c
  i2c_init(i2c1, ssd1306_i2c_clock * 1000);
  gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
  gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);
  gpio_pull_up(I2C_SDA);
  gpio_pull_up(I2C_SCL);

  // Processo de inicialização completo do OLED SSD1306
  ssd1306_init();

  // Preparar área de renderização para o display (ssd1306_width pixels por ssd1306_n_pages páginas)
  struct render_area frame_area = {
    start_column : 0,
    end_column : ssd1306_width - 1,
    start_page : 0,
    end_page : ssd1306_n_pages - 1
  };

  calculate_render_area_buffer_length(&frame_area);

  // zera o display inteiro
  uint8_t ssd[ssd1306_buffer_length];
  memset(ssd, 0, ssd1306_buffer_length);
  render_on_display(ssd, &frame_area);



// Parte do código para exibir a mensagem no display (opcional: mudar ssd1306_height para 32 em ssd1306_i2c.h)

  char *text[] = {
    "Led Joystick",
    "Tocar Buzzer",
    "Led PWM"};

  int y = 0;
  for (uint i = 0; i < count_of(text); i++) {
    ssd1306_draw_string(ssd, 18, y, text[i]);
    y += 24;
  }

// Parte do código para exibir a linha no display (algoritmo de Bresenham)

  ssd1306_draw_line(ssd, 0, 10, 127, 10, true);
  
  render_on_display(ssd, &frame_area);

/////////////////////////////

  int select = 0;

  while(1) {

    
    // Seleciona a entrada ADC 0 (conectada ao eixo X do joystick)
    adc_select_input(1);
    // Lê o valor do ADC para o eixo X
    uint adc_x_raw = adc_read();

    // Seleciona a entrada ADC 1 (conectada ao eixo Y do joystick)
    adc_select_input(0);
    // Lê o valor do ADC para o eixo Y
    uint adc_y_raw = adc_read();

    const uint bar_width = 40; // Define a largura da barra
    const uint adc_max = (1 << 12) - 1; // Valor máximo do ADC (12 bits, então 4095)
    
    // Calcula a posição do marcador 'o' na barra de X e Y com base nos valores lidos
    uint bar_x_pos = adc_x_raw * bar_width / adc_max;
    uint bar_y_pos = adc_y_raw * bar_width / adc_max;

    

    if (bar_y_pos < 15 && select == 0){
      ssd1306_draw_line(ssd, 0, 10, 127, 10, false);
      ssd1306_draw_line(ssd, 0, 34, 127, 34, true);
      render_on_display(ssd, &frame_area);
      select = 1;
    }else if(bar_y_pos > 23 && select == 0){
      ssd1306_draw_line(ssd, 0, 10, 127, 10, false);
      ssd1306_draw_line(ssd, 0, 58, 127, 58, true);
      render_on_display(ssd, &frame_area);
      select = 2;
      
    }else if(bar_y_pos < 15 && select == 1){
      ssd1306_draw_line(ssd, 0, 34, 127, 34, false);
      ssd1306_draw_line(ssd, 0, 58, 127, 58, true);
      render_on_display(ssd, &frame_area);
      select = 2;
    }else if(bar_y_pos > 23 && select == 1){
      ssd1306_draw_line(ssd, 0, 34, 127, 34, false);
      ssd1306_draw_line(ssd, 0, 10, 127, 10, true);
      render_on_display(ssd, &frame_area);
      select = 0;
    }else if(bar_y_pos < 15 && select == 2){
      ssd1306_draw_line(ssd, 0, 58, 127, 58, false);
      ssd1306_draw_line(ssd, 0, 10, 127, 10, true);
      render_on_display(ssd, &frame_area);
      select = 0;
    }else if(bar_y_pos > 23 && select == 2){
      ssd1306_draw_line(ssd, 0, 58, 127, 58, false);
      ssd1306_draw_line(ssd, 0, 34, 127, 34, true);
      render_on_display(ssd, &frame_area);
      select = 1;}
      if((!gpio_get(22)) && select==0){
        led_joystick();
      }
      if((!gpio_get(22)) && select==1){
        play_star_wars(BUZZER_PIN);
      }
      if((!gpio_get(22)) && select==2){
        led_pwm();
      }
     
    sleep_ms(200);
   

  }

  return 0;
}