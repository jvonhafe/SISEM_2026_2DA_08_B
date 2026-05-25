#include "DAVE.h"
#include "app.h"
#include "led.h"

void TIMER_0_InterruptHandler(void)
{
    LED_TimerTask();
}

void PIN_INTERRUPT_0_InterruptHandler(void)
{
    LED_ButtonTask();
}

int main(void)
{
    if (DAVE_Init() != DAVE_STATUS_SUCCESS)
        while(1);

    APP_Init();

    while(1)
    {
        APP_Run();
    }
}
