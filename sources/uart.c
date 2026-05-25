#include "uart.h"
#include "adc.h"
#include "led.h"
#include "aht10.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

UART_DATA_t uart_data = {0};

void APP_UART_SendString(char *msg)
{
    UART_Transmit(&UART_0, (uint8_t*)msg, strlen(msg));
}

void APP_UART_Init(void)
{
    APP_UART_SendString("Grupo 08\r\nGustavo - 1241402\r\nJoao - 1241237\r\n");
}

void APP_UART_Task(void)
{
    if(UART_Receive(&UART_0, &uart_data.rx_char, 1) == UART_STATUS_SUCCESS)
    {
        if(uart_data.rx_char != 0)
        {
            APP_UART_ProcessCommand(uart_data.rx_char);
            uart_data.rx_char = 0;
        }
    }
}

void APP_UART_ProcessCommand(uint8_t cmd)
{
    if(cmd == 'a')
    {
        snprintf(uart_data.tx_buffer,
                 sizeof(uart_data.tx_buffer),
                 "ADC = %d\r\n",
                 ADC_GetValue());

        APP_UART_SendString(uart_data.tx_buffer);
    }

    else if(cmd == 't')
    {
        if(APP_AHT10_Read())
        {
            int temp_int = (int)(aht10.temperature * 100.0f);
            int inteiro;
            int decimal;

            if(temp_int < 0)
            {
                inteiro = (-temp_int) / 100;
                decimal = (-temp_int) % 100;

                snprintf(uart_data.tx_buffer,
                         sizeof(uart_data.tx_buffer),
                         "Temp = -%d.%02d C\r\n",
                         inteiro,
                         decimal);
            }
            else
            {
                inteiro = temp_int / 100;
                decimal = temp_int % 100;

                snprintf(uart_data.tx_buffer,
                         sizeof(uart_data.tx_buffer),
                         "Temp = %d.%02d C\r\n",
                         inteiro,
                         decimal);
            }

            APP_UART_SendString(uart_data.tx_buffer);
        }
        else
        {
            APP_UART_SendString("Erro AHT10\r\n");
        }
    }

    else if(cmd == 'h')
    {
        if(APP_AHT10_Read())
        {
            int hum_int = (int)(aht10.humidity * 100.0f);

            snprintf(uart_data.tx_buffer,
                     sizeof(uart_data.tx_buffer),
                     "Hum = %d.%02d %%\r\n",
                     hum_int / 100,
                     abs(hum_int % 100));

            APP_UART_SendString(uart_data.tx_buffer);
        }
        else
        {
            APP_UART_SendString("Erro AHT10\r\n");
        }
    }
}
