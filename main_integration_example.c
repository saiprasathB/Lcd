/*
Add #include "lcd_i2c.h" near the top of your CubeMX-generated main.c.

Keep the generated SystemClock_Config(), MX_GPIO_Init(), MX_I2C1_Init()
and other generated functions. In your existing main(), after
MX_I2C1_Init(), add:

    LCD_Init();
    LCD_SetCursor(0, 0);
    LCD_SendString("Hello World!");
    LCD_SetCursor(1, 0);
    LCD_SendString("STM32 HAL");

Example main() flow (merge into your generated main.c; do not replace
the generated clock/peripheral functions):
*/

int main(void)
{
    HAL_Init();
    SystemClock_Config();

    MX_GPIO_Init();
    MX_I2C1_Init();

    LCD_Init();
    LCD_SetCursor(0, 0);
    LCD_SendString("Hello World!");
    LCD_SetCursor(1, 0);
    LCD_SendString("STM32 HAL");

    while (1)
    {
    }
}
