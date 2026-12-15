/*
 * max485.h
 *
 *  Created on: Nov 24, 2026
 *      Author: kenny
 */


#include "modbus.h"

#if USE_MAX485_DRIVER == 1

	#ifndef MODBUS_SLAVE_LIBRARY_FOR_STM32_MAX485_H_
	#define MODBUS_SLAVE_LIBRARY_FOR_STM32_MAX485_H_

	#include "stm32f4xx_hal.h"

	typedef struct
	{
		UART_HandleTypeDef* huart;
		GPIO_TypeDef* gpio_port;
		uint16_t gpio_pin;

		uint8_t buffer_rx[50];
		uint8_t rx_size;

		uint8_t flag;
	}MAX_handler_t;

	void Max_HandlerConfig(	UART_HandleTypeDef* huart, GPIO_TypeDef* gpio_port, uint16_t gpio_pin);

	uint8_t Max485_GetFlag();
	void Max485_ResetFlag();

	void Max485_ReceivePacket(uint16_t size);
	void Max485_TransmitPacket(uint8_t *buffer, uint8_t size);


	#endif /* MODBUS_SLAVE_LIBRARY_FOR_STM32_MAX485_H_ */

#endif
