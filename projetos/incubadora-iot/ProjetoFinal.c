#include <stdio.h>
#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"
#include "hardware/adc.h"
#include "hardware/pwm.h"
#include "lwip/pbuf.h"
#include "lwip/tcp.h"
#include "lwip/dns.h"
#include "lwip/init.h"
#include "inc/ssd1306.h"
#include "hardware/i2c.h"
#include "pico/binary_info.h"
#include "hardware/timer.h"

#define WIFI_SSID "SEU_WIFI_SSID"
#define WIFI_PASS "SUA_SENHA_WIFI"
#define THINGSPEAK_HOST "api.thingspeak.com"
#define THINGSPEAK_PORT 80
#define API_KEY "SUA_THINGSPEAK_API_KEY"  // Chave de escrita do ThingSpeak

struct tcp_pcb *tcp_client_pcb;
ip_addr_t server_ip;

// Constantes do display
const uint I2C_SDA = 14;
const uint I2C_SCL = 15;

// Constantes do PWM
const uint LEDR = 13;            // Pino do LED conectado
const uint LEDG = 11;            // Pino do LED conectado
const uint16_t PERIOD = 2000;   // Período do PWM (valor máximo do contador)
const float DIVIDER_PWM = 16.0; // Divisor fracional do clock para o PWM
const uint16_t LED_STEP = 100;  // Passo de incremento/decremento para o duty cycle do LED
uint16_t led_level = 0;       // Nível inicial do PWM (duty cycle)

// Pino do buzzer
const uint BUZZER_PIN = 21; // Defina o pino GPIO conectado ao buzzer

// Variáveis globais para controle do timer
volatile bool timer_fired = false;
volatile uint32_t timer_counter = 0; // Contador para o envio de dados a cada 20 segundos
volatile int contador_dias = 30;    // Contador de dias decrescente
volatile bool buzzer_ativado = false; // Flag para controlar o estado do buzzer

// Função para apagar o display
void LimparDisplay(uint8_t *ssd, struct render_area *frame_area) {
    memset(ssd, 0, ssd1306_buffer_length);
    render_on_display(ssd, frame_area);
}

// Função para escrever texto no display
void EscreverTexto(uint8_t *ssd, struct render_area *frame_area, char *text[], int linhas) {
    LimparDisplay(ssd, frame_area);
    int y = 0;
    for (int i = 0; i < linhas; i++) {
        ssd1306_draw_string(ssd, 5, y, text[i]);
        y += 8;
    }
    render_on_display(ssd, frame_area);
}

// Função para setar o PWM
void setup_pwm() {
    uint sliceR;
    gpio_set_function(LEDR, GPIO_FUNC_PWM); // Configura o pino do LED para função PWM
    sliceR = pwm_gpio_to_slice_num(LEDR);    // Obtém o sliceR do PWM associado ao pino do LED
    pwm_set_clkdiv(sliceR, DIVIDER_PWM);    // Define o divisor de clock do PWM
    pwm_set_wrap(sliceR, PERIOD);           // Configura o valor máximo do contador (período do PWM)
    pwm_set_gpio_level(LEDR, led_level);    // Define o nível inicial do PWM para o pino do LED
    pwm_set_enabled(sliceR, true);          // Habilita o PWM no sliceR correspondente

    uint sliceG;
    gpio_set_function(LEDG, GPIO_FUNC_PWM); // Configura o pino do LED para função PWM
    sliceG = pwm_gpio_to_slice_num(LEDG);    // Obtém o sliceG do PWM associado ao pino do LED
    pwm_set_clkdiv(sliceG, DIVIDER_PWM);    // Define o divisor de clock do PWM
    pwm_set_wrap(sliceG, PERIOD);           // Configura o valor máximo do contador (período do PWM)
    pwm_set_gpio_level(LEDG, led_level);    // Define o nível inicial do PWM para o pino do LED
    pwm_set_enabled(sliceG, true);          // Habilita o PWM no sliceG correspondente
}

// Função para configurar o PWM do buzzer
void setup_buzzer_pwm() {
    gpio_set_function(BUZZER_PIN, GPIO_FUNC_PWM); // Configura o pino do buzzer para função PWM
    uint slice_num = pwm_gpio_to_slice_num(BUZZER_PIN); // Obtém o slice do PWM associado ao pino
    pwm_set_clkdiv(slice_num, DIVIDER_PWM); // Define o divisor de clock do PWM
    pwm_set_wrap(slice_num, PERIOD); // Configura o valor máximo do contador (período do PWM)
    pwm_set_gpio_level(BUZZER_PIN, 0); // Inicializa o buzzer desligado
    pwm_set_enabled(slice_num, true); // Habilita o PWM no slice correspondente
}

// Função para ativar o buzzer com uma frequência específica
void ativar_buzzer(uint16_t frequencia) {
    uint slice_num = pwm_gpio_to_slice_num(BUZZER_PIN);
    uint16_t wrap_value = (125000000 / frequencia) - 1; // Calcula o valor de wrap para a frequência desejada
    pwm_set_wrap(slice_num, wrap_value); // Configura o valor de wrap para a frequência
    pwm_set_gpio_level(BUZZER_PIN, wrap_value / 2); // Define o duty cycle como 50%
}

// Função para desativar o buzzer
void desativar_buzzer() {
    pwm_set_gpio_level(BUZZER_PIN, 0); // Desliga o buzzer
}

float temperature = 0.0; //
float temperature_luz = 0.0; //
float temperature_total = 0.0; //

// Função para ler a temperatura do sensor interno (ADC4)
float read_temperature() {
    adc_select_input(4);
    uint16_t raw = adc_read();
    float voltage = raw * 3.3f / 4095.0f;  // Converte para tensão (3.3V, 12 bits)
    float temp = 27.0f - (voltage - 0.706f) / 0.001721f;  // Conversão para °F
    return temp = ((temp - 32) * 5.0f / 9.0f); // Conversão para °C
}

// Callback quando recebe resposta do ThingSpeak
static err_t http_recv_callback(void *arg, struct tcp_pcb *tpcb, struct pbuf *p, err_t err) {
    if (p == NULL) {
        tcp_close(tpcb);
        return ERR_OK;
    }
    printf("Resposta do ThingSpeak: %.*s\n", p->len, (char *)p->payload);
    pbuf_free(p);
    return ERR_OK;
}

// Callback quando a conexão TCP é estabelecida
static err_t http_connected_callback(void *arg, struct tcp_pcb *tpcb, err_t err) {
    if (err != ERR_OK) {
        printf("Erro na conexão TCP\n");
        return err;
    }

    printf("Conectado ao ThingSpeak!\n");

    char request[256];
    snprintf(request, sizeof(request),
        "GET /update?api_key=%s&field1=%.2f HTTP/1.1\r\n"
        "Host: %s\r\n"
        "Connection: close\r\n"
        "\r\n",
        API_KEY, temperature_total, THINGSPEAK_HOST);

    tcp_write(tpcb, request, strlen(request), TCP_WRITE_FLAG_COPY);
    tcp_output(tpcb);
    tcp_recv(tpcb, http_recv_callback);

    return ERR_OK;
}

// Resolver DNS e conectar ao servidor
static void dns_callback(const char *name, const ip_addr_t *ipaddr, void *callback_arg) {
    if (ipaddr) {
        printf("Endereço IP do ThingSpeak: %s\n", ipaddr_ntoa(ipaddr));
        tcp_client_pcb = tcp_new();
        tcp_connect(tcp_client_pcb, ipaddr, THINGSPEAK_PORT, http_connected_callback);
    } else {
        printf("Falha na resolução de DNS\n");
    }
}

// Função de callback do timer
bool timer_callback(repeating_timer_t *rt) {
    timer_fired = true;
    timer_counter++;
    if (contador_dias > 0) {
        contador_dias--; // Decrementa o contador de dias
    }
    return true; // Retorna true para continuar o timer
}

int main() {
    stdio_init_all();
    adc_init();  // Inicializa o ADC para ler o sensor de temperatura
    setup_pwm(); // Configura o PWM

    // Configuração do buzzer
    setup_buzzer_pwm(); // Configura o PWM para o buzzer

    // Inicando Display
    i2c_init(i2c1, ssd1306_i2c_clock * 1000);
    gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SDA);
    gpio_pull_up(I2C_SCL);

    ssd1306_init();

    struct render_area frame_area = {
        start_column : 0,
        end_column : ssd1306_width - 1,
        start_page : 0,
        end_page : ssd1306_n_pages - 1
    };

    calculate_render_area_buffer_length(&frame_area);

    uint8_t ssd[ssd1306_buffer_length];
    LimparDisplay(ssd, &frame_area);

    // Iniciando Wi-Fi
    if (cyw43_arch_init()) {
        printf("Falha ao iniciar Wi-Fi\n");
        return 1;
    }

    cyw43_arch_enable_sta_mode();
    printf("Conectando ao Wi-Fi...\n");

    while (cyw43_arch_wifi_connect_blocking(WIFI_SSID, WIFI_PASS, CYW43_AUTH_WPA2_MIXED_PSK)) {
        printf("Falha ao conectar ao Wi-Fi. Tentando novamente...\n");
        sleep_ms(5000);  // Espera 5s antes de tentar novamente
    }

    printf("Wi-Fi conectado!\n");

    // Configuração do timer
    repeating_timer_t timer;
    add_repeating_timer_ms(1000, timer_callback, NULL, &timer); // Timer de 1 segundo

    while (true) {
        if (timer_fired) {
            timer_fired = false;

            temperature = read_temperature();
            temperature_total = temperature + temperature_luz;

            // Colocar temperatura, dias e potência do LED no monitor
            char text1[30];
            snprintf(text1, sizeof(text1), "Temp %.1f C", temperature_total);
            char text2[30];
            snprintf(text2, sizeof(text2), "Dias %d", contador_dias);
            char text3[30];
            snprintf(text3, sizeof(text3), "Potencia %d", led_level / 100);
            char *text[] = {text1, "", text2, "", text3};
            EscreverTexto(ssd, &frame_area, text, 5);
            ssd1306_draw_line(ssd, 63, 5, 64, 5, true);
            ssd1306_draw_line(ssd, 63, 6, 64, 6, true);
            render_on_display(ssd, &frame_area);

            // Enviar para nuvem a cada 20 segundos
            if (timer_counter >= 20) {
                dns_gethostbyname(THINGSPEAK_HOST, &server_ip, dns_callback, NULL);
                timer_counter = 0; // Reinicia o contador
            }

            // Condição de regular a temperatura
            if (temperature_total < 37.4f) {
                led_level += LED_STEP;
                temperature_luz += 0.5f;
            } else if (temperature_total > 37.8f) {
                led_level -= LED_STEP;
                temperature_luz -= 0.5f;
            }

            pwm_set_gpio_level(LEDR, led_level);
            pwm_set_gpio_level(LEDG, led_level);

            // Verifica se o contador de dias chegou a zero
            if (contador_dias == 0 && !buzzer_ativado) {
                ativar_buzzer(3000); // Ativa o buzzer com frequência de 1000 Hz
                sleep_ms(1000);  // Mantém o buzzer ligado por 1 segundo
                desativar_buzzer(); // Desativa o buzzer
                buzzer_ativado = true; // Impede que o buzzer seja ativado novamente
            }

            printf("Temperatura: %.2f ºC, Dias: %d, Potencia: %d\n", temperature_total, contador_dias, led_level);
        }

        // Outras tarefas podem ser executadas aqui
    }

    return 0;
}