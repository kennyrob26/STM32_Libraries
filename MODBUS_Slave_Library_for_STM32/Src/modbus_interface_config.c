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
	//Callback
}

void modbus_port_init(MB_handler_t *handler, ModBus_Table_t *table)
{

	ModBus_Port_t functions =
	{
			.TransmitPacket = port_ModBusTransmit,
			.ReceivePacket 	= port_ModBusReceive,
			.GetFlag		= port_ModBusGetFlag,
			.ResetFlag    	= port_ModBusResetFlag,
			.GetTime      	= port_ModBusGetTime,
			//.TableUpdateCallback = port_CallBack,
	};

	ModBus_Init(handler, &functions, table);

}
