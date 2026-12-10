#include "lcd_i2c.h"

#define LCD_ADDRESS   (0x27 << 1)
#define LCD_BACKLIGHT 0x08
#define LCD_ENABLE    0x04
#define LCD_RS        0x01

extern I2C_HandleTypeDef hi2c1;

static void LCD_Write4Bits(uint8_t data)
{
    uint8_t output[2] = {
        (uint8_t)(data | LCD_ENABLE),
        (uint8_t)(data & (uint8_t)~LCD_ENABLE)
    };

    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDRESS, output, 2, HAL_MAX_DELAY);
}

void LCD_SendCommand(uint8_t command)
{
    uint8_t upper = (command & 0xF0) | LCD_BACKLIGHT;
    uint8_t lower = ((command << 4) & 0xF0) | LCD_BACKLIGHT;
    LCD_Write4Bits(upper);
    LCD_Write4Bits(lower);
}

void LCD_SendData(uint8_t data)
{
    uint8_t upper = (data & 0xF0) | LCD_BACKLIGHT | LCD_RS;
    uint8_t lower = ((data << 4) & 0xF0) | LCD_BACKLIGHT | LCD_RS;
    LCD_Write4Bits(upper);
    LCD_Write4Bits(lower);
}

void LCD_Init(void)
{
    HAL_Delay(50);
    LCD_Write4Bits(0x30 | LCD_BACKLIGHT);
    HAL_Delay(5);
    LCD_Write4Bits(0x30 | LCD_BACKLIGHT);
    HAL_Delay(1);
    LCD_Write4Bits(0x30 | LCD_BACKLIGHT);
    HAL_Delay(1);
    LCD_Write4Bits(0x20 | LCD_BACKLIGHT);

    LCD_SendCommand(0x28);
    LCD_SendCommand(0x0C);
    LCD_SendCommand(0x06);
    LCD_Clear();
}

void LCD_Clear(void)
{
    LCD_SendCommand(0x01);
    HAL_Delay(2);
}

void LCD_SetCursor(uint8_t row, uint8_t column)
{
    uint8_t address = (row == 0) ? (0x80 + column) : (0xC0 + column);
    LCD_SendCommand(address);
}

void LCD_SendString(char *str)
{
    while (*str != '\0')
    {
        LCD_SendData((uint8_t)*str);
        str++;
    }
}
