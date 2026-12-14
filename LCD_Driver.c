/*
 * LCD_Driver.c
 * STM32F446RE + 16x2 LCD with PCF8574 I2C backpack.
 *
 * CubeMX: Enable I2C1, PB8=SCL, PB9=SDA, 100 kHz.
 * Wiring: GND->GND, VCC->suitable supply, SDA->PB9, SCL->PB8.
 *
 * PCF8574 common 7-bit addresses: 0x27 or 0x3F.
 * HAL uses the shifted address: 0x27<<1 = 0x4E; 0x3F<<1 = 0x7E.
 * Check the backpack's SDA/SCL pull-up voltage. Use 3.3 V pull-ups
 * or a suitable I2C level shifter if the backpack pulls lines to 5 V.
 */

#include "main.h"
#include <stdint.h>

extern I2C_HandleTypeDef hi2c1;

#define LCD_ADDR       (0x27U << 1)  /* Change to (0x3FU << 1) if needed */
#define LCD_BACKLIGHT  0x08U
#define LCD_ENABLE     0x04U
#define LCD_RS         0x01U

static HAL_StatusTypeDef LCD_WriteNibble(uint8_t nibble, uint8_t rs);
static void LCD_SendCommand(uint8_t command);
static void LCD_SendData(uint8_t data);
static void LCD_SendString(const char *text);
static void LCD_SetCursor(uint8_t row, uint8_t column);
static void LCD_Clear(void);
static void LCD_Init(void);

static HAL_StatusTypeDef LCD_WriteNibble(uint8_t nibble, uint8_t rs)
{
    uint8_t data = (uint8_t)((nibble & 0xF0U) |
                             LCD_BACKLIGHT |
                             (rs ? LCD_RS : 0U));
    uint8_t value;

    value = (uint8_t)(data | LCD_ENABLE);
    if (HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDR,
                                &value, 1U, 100U) != HAL_OK)
        return HAL_ERROR;

    HAL_Delay(1);

    value = (uint8_t)(data & (uint8_t)(~LCD_ENABLE));
    if (HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDR,
                                &value, 1U, 100U) != HAL_OK)
        return HAL_ERROR;

    HAL_Delay(1);
    return HAL_OK;
}

static void LCD_SendCommand(uint8_t command)
{
    (void)LCD_WriteNibble((uint8_t)(command & 0xF0U), 0U);
    (void)LCD_WriteNibble((uint8_t)((command << 4) & 0xF0U), 0U);

    if ((command == 0x01U) || (command == 0x02U))
        HAL_Delay(2);
    else
        HAL_Delay(1);
}

static void LCD_SendData(uint8_t data)
{
    (void)LCD_WriteNibble((uint8_t)(data & 0xF0U), 1U);
    (void)LCD_WriteNibble((uint8_t)((data << 4) & 0xF0U), 1U);
}

static void LCD_SendString(const char *text)
{
    while (*text != '\\0')
        LCD_SendData((uint8_t)*text++);
}

static void LCD_SetCursor(uint8_t row, uint8_t column)
{
    static const uint8_t row_offset[2] = {0x00U, 0x40U};

    if ((row > 1U) || (column > 15U))
        return;

    LCD_SendCommand((uint8_t)(0x80U | (row_offset[row] + column)));
}

static void LCD_Clear(void)
{
    LCD_SendCommand(0x01U);
    HAL_Delay(2);
}

static void LCD_Init(void)
{
    HAL_Delay(50);

    (void)LCD_WriteNibble(0x30U, 0U);
    HAL_Delay(5);
    (void)LCD_WriteNibble(0x30U, 0U);
    HAL_Delay(1);
    (void)LCD_WriteNibble(0x30U, 0U);
    HAL_Delay(1);
    (void)LCD_WriteNibble(0x20U, 0U);
    HAL_Delay(1);

    LCD_SendCommand(0x28U); /* 4-bit, 2 lines, 5x8 font */
    LCD_SendCommand(0x0CU); /* Display ON, cursor OFF */
    LCD_SendCommand(0x06U); /* Increment cursor */
    LCD_Clear();
}

/*
 * Call LCD_Test() from main.c AFTER MX_I2C1_Init().
 * Add this prototype in main.c:
 *     void LCD_Test(void);
 * Add this call after MX_I2C1_Init():
 *     LCD_Test();
 */
void LCD_Test(void)
{
    LCD_Init();

    LCD_SetCursor(0U, 0U);
    LCD_SendString("Hello STM32!");

    LCD_SetCursor(1U, 0U);
    LCD_SendString("LCD Ready.");
}
