#include "main.h"
#include <string.h>

extern I2C_HandleTypeDef hi2c1;

#define LCD_ADDR (0x27 << 1)

#define LCD_BACKLIGHT 0x08
#define LCD_ENABLE    0x04
#define LCD_RS        0x01

void LCD_SendCommand(uint8_t cmd);
void LCD_SendData(uint8_t data);
void LCD_Init(void);
void LCD_SendString(char *str);

void LCD_SendNibble(uint8_t nibble, uint8_t rs)
{
    uint8_t data = (nibble & 0xF0) |
                   LCD_BACKLIGHT | rs;

    uint8_t buffer[1];

    buffer[0] = data | LCD_ENABLE;
    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDR,
                            buffer, 1, HAL_MAX_DELAY);

    buffer[0] = data & ~LCD_ENABLE;
    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDR,
                            buffer, 1, HAL_MAX_DELAY);
}

void LCD_SendCommand(uint8_t cmd)
{
    LCD_SendNibble(cmd & 0xF0, 0);
    LCD_SendNibble((cmd << 4) & 0xF0, 0);
    HAL_Delay(2);
}

void LCD_SendData(uint8_t data)
{
    LCD_SendNibble(data & 0xF0, LCD_RS);
    LCD_SendNibble((data << 4) & 0xF0, LCD_RS);
    HAL_Delay(1);
}

void LCD_Init(void)
{
    HAL_Delay(50);

    LCD_SendNibble(0x30, 0);
    HAL_Delay(5);

    LCD_SendNibble(0x30, 0);
    HAL_Delay(1);

    LCD_SendNibble(0x30, 0);
    LCD_SendNibble(0x20, 0);

    LCD_SendCommand(0x28);  // 4-bit mode, 2 lines
    LCD_SendCommand(0x0C);  // Display ON, cursor OFF
    LCD_SendCommand(0x06);  // Auto increment
    LCD_SendCommand(0x01);  // Clear display

    HAL_Delay(2);
}

void LCD_SendString(char *str)
{
    while (*str)
    {
        LCD_SendData((uint8_t)*str);
        str++;
    }
}

int main(void)
{
    HAL_Init();

    SystemClock_Config();

    MX_GPIO_Init();
    MX_I2C1_Init();

    // Initialize LCD
    LCD_Init();

    // Display message
    LCD_SendString("HELLO");

    while (1)
    {
    }
}
