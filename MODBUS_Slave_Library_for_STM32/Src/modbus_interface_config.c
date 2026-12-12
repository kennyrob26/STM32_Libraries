/*
 * modbus_interface_config.c
 *
 *  Created on: Nov 26, 2026
 *      Author: kenny
 */

#include "modbus_interface_config.h"

extern MAX_handler_t max485_handler;

static ModBus_Error_t  port_ModBusTransmit(uint8_t *buffer, uint8_t size)
{
	//return ModBus_Transmit(buffer, size);
	Max485_TransmitPacket(buffer, size);

	return MODBUS_OK;
}

static ModBus_Error_t port_ModBusReceive(MB_handler_t *handler)
{
	memcpy(handler->buffer_rx, max485_handler.buffer_rx, max485_handler.rx_size);
	handler->packet_size = max485_handler.rx_size;
	handler->packet_info.packet_size = handler->packet_size;

	return MODBUS_OK;
}

static uint8_t port_ModBusGetFlag()
{
	return Max485_GetFlag();
}

static void port_ModBusResetFlag(void)
{
	Max485_ResetFlag();
}

static uint32_t port_ModBusGetTime(void)
{
	return HAL_GetTick();
}

static void port_CallBack(MB_handler_t *handler)
{
	//Callback Example
	switch (handler->packet_info.function_code)
	{
		case FC05:
		case FC15:
			//coils have been updated
		break;
		case FC06:
		case FC16:
			//registers have been updated
		break;

		default:
			break;
	}
}

void modbus_port_init(MB_handler_t *handler, uint8_t slave_id, ModBus_Table_t *table)
{
	uint16_t size = MODBUS_TABLE_SIZE(table);

	if(table == NULL || size == 0)
		return;

	ModBus_Port_t functions =
	{
			.TransmitPacket = port_ModBusTransmit,
			.ReceivePacket 	= port_ModBusReceive,
			.GetFlag		= port_ModBusGetFlag,
			.ResetFlag    	= port_ModBusResetFlag,
			.GetTime      	= port_ModBusGetTime,
			//.TableUpdateCallback = port_CallBack,
	};

	handler->port 	  = functions;
	handler->table    = *table;

	ModBus_Init(handler, slave_id, table);

}
