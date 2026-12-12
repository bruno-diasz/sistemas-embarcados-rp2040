# Semáforo de Pedestres (Simulação Wokwi)

Projeto de semáforo de veículos e pedestres desenvolvido em C com Pico SDK e configurado para execução no simulador **Wokwi**. Inclui botão de solicitação de travessia, LED exclusivo de pedestre e sinalização sonora contínua via buzzer PWM.

## Funcionamento

- Ciclo normal dos veículos: verde (8 s), amarelo (2 s) e vermelho (10 s).
- Se o botão for pressionado durante o sinal verde, o sistema transita para amarelo por 5 s, fecha para os veículos, acende o LED de pedestre e emite bipes intermitentes no buzzer (660 Hz).
- Se o botão for pressionado durante o amarelo, entra imediatamente no estado de travessia de pedestres ao fim da fase amarela.

## Mapeamento de pinos (`diagram.json`)

| Componente | GPIO | Interface |
| --- | --- | --- |
| LED Vermelho / Amarelo / Verde | 13 / 12 / 11 | GPIO |
| LED Pedestre | 10 | GPIO |
| Botão de travessia | 7 | GPIO (pull-up) |
| Buzzer | 4 | PWM |

## Arquivos

- [`main.c`](main.c): lógica do semáforo e acionamento PWM do buzzer.
- [`diagram.json`](diagram.json): definição do circuito no Wokwi.
- [`wokwi-project.txt`](wokwi-project.txt): metadados do projeto Wokwi.

