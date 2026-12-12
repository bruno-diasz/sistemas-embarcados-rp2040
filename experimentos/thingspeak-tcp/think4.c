#include "pico/cyw43_arch.h"
#include "pico/stdlib.h"
#include "lwip/tcp.h"
#include "lwip/dns.h"
#include "lwip/ip_addr.h"
#include <stdio.h>
#include <string.h>

#define THINGSPEAK_WRITE_API_KEY "SUA_THINGSPEAK_API_KEY"
#define THINGSPEAK_HOST "api.thingspeak.com"
#define WIFI_SSID "SEU_WIFI_SSID"
#define WIFI_PASS "SUA_SENHA_WIFI"
#define MAX_RETRIES 3

static struct tcp_pcb *global_pcb;

// Callback de conexão bem-sucedida
static err_t tcp_connected_callback(void *arg, struct tcp_pcb *pcb, err_t err) {
    if (err != ERR_OK) {
        printf("Erro ao conectar: %d\n", err);
        return err;
    }

    printf("Conectado ao ThingSpeak!\n");

    int valor_dinamico = 100;  // Gera um valor aleatório entre 0 e 99
    char request[256];
    snprintf(request, sizeof(request),
             "GET /update?api_key=%s&field1=%d HTTP/1.1\r\n"
             "Host: %s\r\n"
             "Connection: close\r\n\r\n",
             THINGSPEAK_WRITE_API_KEY, valor_dinamico, THINGSPEAK_HOST);

    printf("Enviando requisição:\n%s\n", request);

    err_t write_err = tcp_write(pcb, request, strlen(request), TCP_WRITE_FLAG_COPY);
    if (write_err != ERR_OK) {
        printf("Erro ao enviar a requisição: %d\n", write_err);
        tcp_close(pcb);
        return write_err;
    }

    tcp_output(pcb);
    return ERR_OK;
}

// Callback de resolução de DNS
static void dns_callback(const char *name, const ip_addr_t *ipaddr, void *callback_arg) {
    if (ipaddr == NULL) {
        printf("Erro ao resolver o DNS\n");
        return;
    }

    printf("Endereço IP do ThingSpeak: %s\n", ipaddr_ntoa(ipaddr));

    global_pcb = tcp_new();
    if (!global_pcb) {
        printf("Erro ao criar PCB\n");
        return;
    }

    err_t err = tcp_connect(global_pcb, ipaddr, 80, tcp_connected_callback);
    if (err != ERR_OK) {
        printf("Erro ao conectar ao servidor: %d\n", err);
        tcp_close(global_pcb);
    }
}

void send_to_thingspeak() {
    for (int attempt = 1; attempt <= MAX_RETRIES; attempt++) {
        printf("Tentativa %d de enviar dados para ThingSpeak...\n", attempt);

        if (cyw43_tcpip_link_status(&cyw43_state, CYW43_ITF_STA) != CYW43_LINK_UP) {
            printf("Erro: Wi-Fi não conectado\n");
            return;
        }

        ip_addr_t resolved_ip;
        err_t err = dns_gethostbyname(THINGSPEAK_HOST, &resolved_ip, dns_callback, NULL);

        if (err == ERR_OK) {
            printf("O DNS já tinha o IP em cache\n");
            dns_callback(THINGSPEAK_HOST, &resolved_ip, NULL);
            return;
        } else if (err == ERR_INPROGRESS) {
            printf("Resolução DNS iniciada...\n");
            sleep_ms(5000);
        } else {
            printf("Erro ao iniciar DNS: %d\n", err);
        }
    }
    printf("Falha ao enviar dados após %d tentativas.\n", MAX_RETRIES);
}

int main() {
    stdio_init_all();
    sleep_ms(5000);
    printf("Iniciando conexão Wi-Fi...\n");

    if (cyw43_arch_init()) {
        printf("Erro ao inicializar o Wi-Fi\n");
        return 1;
    }

    cyw43_arch_enable_sta_mode();

    for (int attempt = 1; attempt <= MAX_RETRIES; attempt++) {
        printf("Tentativa %d de conexão ao Wi-Fi...\n", attempt);
        if (!cyw43_arch_wifi_connect_timeout_ms(WIFI_SSID, WIFI_PASS, CYW43_AUTH_WPA2_AES_PSK, 30000)) {
            printf("Wi-Fi conectado!\n");
            send_to_thingspeak();
            break;
        }
        printf("Falha ao conectar ao Wi-Fi.\n");
        if (attempt == MAX_RETRIES) {
            printf("Não foi possível conectar ao Wi-Fi após %d tentativas.\n", MAX_RETRIES);
            return 1;
        }
    }

    while (true) {
        cyw43_arch_poll();
        sleep_ms(10000);
        send_to_thingspeak();
    }

    cyw43_arch_deinit();
    return 0;
}
