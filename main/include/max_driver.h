#ifndef MAX7219_H_
#define MAX7219_H_

#include "driver/gpio.h"
#include <stdint.h>

void SET_CS_LOW(void);
void SET_CS_HIGH(void);
void MAX_Chip_Send_Target(
		uint8_t target_chip,
		uint8_t row_addr,
		uint8_t data
		);
void MAX_Chip_Send_All(uint8_t row_addr, uint8_t data);
void MAX_Init(void);
void MAX_Clear(void);
void MAX_Test(void);





#endif //MAX7219_H_s
