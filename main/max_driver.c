#include "max_driver.h"

//LINE CONTROL
//CLOCK -> PA5
//MOSI -> PA6
//CS -> PA7
static void SET_CLK_HIGH(void)
{
    gpio_set_level(GPIO_NUM_4, 1);
}

static void SET_CLK_LOW(void)
{
    gpio_set_level(GPIO_NUM_4, 0);
}

static void SET_MOSI_HIGH(void)
{
    gpio_set_level(GPIO_NUM_15, 1);
}

static void SET_MOSI_LOW(void)
{
    gpio_set_level(GPIO_NUM_15, 0);
}

void SET_CS_HIGH(void)
{
    gpio_set_level(GPIO_NUM_2, 1);
}

void SET_CS_LOW(void)
{
    gpio_set_level(GPIO_NUM_2, 0);
}

//DRIVER LOGIC
//Generates packet signal and controls CLK
//The MAX7219 reads the rising end of the CLK so
//this sends a 16 bit packet down the MOSI line
//and sets the clock high so the chip knows to read
static void MAX_Send_Data(uint8_t row_addr, uint8_t data)
{
	uint16_t packet = ((uint16_t)row_addr << 8) | data;
	for(int i = 15; i >= 0; i--)
	{
		SET_CLK_LOW();
		if(packet & (1 << i))
		{
			SET_MOSI_HIGH();
		}
		else
		{
			SET_MOSI_LOW();
		}
		for(volatile uint8_t d= 0; d < 5; d++)
		{
			//__NOP();
		}
		SET_CLK_HIGH();
		for(volatile uint8_t d = 0; d < 5; d++)
		{
			//__NOP();
		}
	}
	SET_CLK_LOW();
}

//Sends data to specific row on specific matrix
void MAX_Chip_Send_Target(
		uint8_t target_chip,
		uint8_t row_addr,
		uint8_t data
		)
{
	SET_CS_LOW();
	for (int i = 3; i >= 0; i--)
	{
		if(i == target_chip)
		{
			MAX_Send_Data(row_addr, data);
		}
		else
		{
			//If not target chip, write empty values to provide correct
			//input stream offset (16 bits * matrix index)s
			MAX_Send_Data(0x00, 0x00);
		}
	}
	SET_CS_HIGH();
}

//Sends data to specific row on all matrices
void MAX_Chip_Send_All(uint8_t row_addr, uint8_t data)
{
	SET_CS_LOW();
	for (uint8_t i = 0; i < 4; i++)
	{
		MAX_Send_Data(row_addr,data);
	}
	SET_CS_HIGH();
}

void MAX_Init(void)
{
    MAX_Chip_Send_All(0x0F, 0x00); // Disable Display Test
    MAX_Chip_Send_All(0x0C, 0x01); // Normal Operation (Exit Shutdown)
    MAX_Chip_Send_All(0x0B, 0x07); // Scan Limit: 8 Digits / Rows
    MAX_Chip_Send_All(0x09, 0x00); // Decode Mode: No decode (Matrix)
    MAX_Chip_Send_All(0x0A, 0x03); // Intensity / Brightness (0x00 to 0x0F)

    MAX_Clear();                   // Clear all LEDs
}

// USEFUL FUNCTIONS

void MAX_Clear(void)
{
	for (uint8_t i = 1; i <= 8; i++)
	{
		MAX_Chip_Send_All(i, 0x00);
	}
}
void MAX_Test(void)
{
    SET_CS_HIGH();
    SET_CLK_LOW();
    SET_MOSI_LOW();

    // Disable display test
    SET_CS_LOW();
    MAX_Send_Data(0x0F, 0x00);
    SET_CS_HIGH();

    // Exit shutdown mode
    SET_CS_LOW();
    MAX_Send_Data(0x0C, 0x01);
    SET_CS_HIGH();

    // Scan all 8 digits
    SET_CS_LOW();
    MAX_Send_Data(0x0B, 0x07);
    SET_CS_HIGH();

    // No BCD decoding
    SET_CS_LOW();
    MAX_Send_Data(0x09, 0x00);
    SET_CS_HIGH();

    // Set brightness
    SET_CS_LOW();
    MAX_Send_Data(0x0A, 0x03);
    SET_CS_HIGH();

    // Illuminate alternating pixels on row 1
    SET_CS_LOW();
    MAX_Send_Data(0x01, 0xAA);
    SET_CS_HIGH();
}
