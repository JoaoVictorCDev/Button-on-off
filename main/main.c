#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

// --- Configuração dos Pinos ---
#define LED_PIN 23          // LED da placa
#define BOTAO_LIGA 5        // Botão BOOT da placa
#define BOTAO_DESLIGA 18    // Botão externo (ou fio tocando no GND)
#define TEMPO_LONGO_MS 2000 // 2 SEGUNDOS

void app_main(void)
{
    // 1. Configura o LED como SAÍDA
    gpio_reset_pin(LED_PIN);
    gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);

    // 2. Configura o botão LIGA (Entrada com Pull-up)
    gpio_reset_pin(BOTAO_LIGA);
    gpio_set_direction(BOTAO_LIGA, GPIO_MODE_INPUT);
    gpio_set_pull_mode(BOTAO_LIGA, GPIO_PULLUP_ONLY);

    // 3. Configura o botão DESLIGA (Entrada com Pull-up)
    gpio_reset_pin(BOTAO_DESLIGA);
    gpio_set_direction(BOTAO_DESLIGA, GPIO_MODE_INPUT);
    gpio_set_pull_mode(BOTAO_DESLIGA, GPIO_PULLUP_ONLY);

    // Variável de Memória (começa desligado)
    int estado_do_led = 0;

    printf("Sistema Iniciado.\n");

    gpio_set_level(LED_PIN, 1);
    vTaskDelay(1000 / portTICK_PERIOD_MS);
    gpio_set_level(LED_PIN, 0);
    vTaskDelay(1000 / portTICK_PERIOD_MS);

    int ultimo_liga = 1;
    int ultimo_desliga = 1;

    TickType_t inicio_press = 0;
    bool desligar_pressionado = false;

    while (1)
    {
        int state_led_on = gpio_get_level(BOTAO_LIGA);
        int state_led_off = gpio_get_level(BOTAO_DESLIGA);

        // vTaskDelay(pdMS_TO_TICKS(10));

         if (state_led_on == 0 && state_led_off == 0)
    {
        printf("GESTO BLOQUEADO: 2 BOTOES PRESSIONADOS\n");

        // Ignora qualquer outro comando
        ultimo_liga = state_led_on;
        ultimo_desliga = state_led_off;

        vTaskDelay(pdMS_TO_TICKS(200));
        continue;
    }

        if (state_led_on == 0 && ultimo_liga == 1)
        {
            printf("COMANDO: LED LIGADO\n");
            estado_do_led = 1;
        }

        if (state_led_off == 0 && ultimo_desliga == 1)
        {
            inicio_press = xTaskGetTickCount();
            desligar_pressionado = true;
        }

        if (state_led_off == 1 && ultimo_desliga == 0 && desligar_pressionado)
        {
            TickType_t tempo_ms = (xTaskGetTickCount() - inicio_press) * portTICK_PERIOD_MS;

            if (tempo_ms >= TEMPO_LONGO_MS)
            {
                printf("Desligamento Longo\n");

                for (int i = 0; i < 3; i++)
                {
                    gpio_set_level(LED_PIN, 1);
                    vTaskDelay(pdMS_TO_TICKS(200));
                    gpio_set_level(LED_PIN, 0);
                    vTaskDelay(pdMS_TO_TICKS(200));
                }
            }
            else
            {
                printf("DESLIGAMENTO CURTO\n");
            }
            estado_do_led = 0;
            desligar_pressionado = false;
        }
        
        
        

        ultimo_liga = state_led_on;
        ultimo_desliga = state_led_off;

        gpio_set_level(LED_PIN, estado_do_led);

        vTaskDelay(50 / portTICK_PERIOD_MS);
    }
}