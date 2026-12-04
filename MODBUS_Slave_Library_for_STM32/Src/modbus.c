/*
 * modbus.c
 *
 *  Created on: Nov 7, 2026
 *      Author: kenny
 */

#include "modbus.h"
#include "string.h"


#define CRC16_POLYNOMINAL 0xA001

uint16_t crc;

HAL_StatusTypeDef error;

extern uint8_t flag;


uint16_t  CRC16_calc(uint8_t *buffer, uint8_t buffer_size)
{
    uint16_t buffer_crc = 0xFFFF;
    uint8_t last_bit = 0;

    for (uint8_t i=0; i<buffer_size; i++)
    {
        buffer_crc = buffer_crc ^ buffer[i];

        uint8_t current_bit = 0;
        while(current_bit < 8)
        {
            last_bit = (uint8_t)(buffer_crc & 0x0001);

            buffer_crc = buffer_crc >> 1;

            if(last_bit == 1)
                buffer_crc = buffer_crc ^ CRC16_POLYNOMINAL;

            current_bit++;
        }
    }

    return buffer_crc;
}

void ModBus_Init(MB_handler_t *handler, ModBus_Transport_t *functions, ModBus_Table_t *table)
{
	handler->transport = *functions;
	handler->table    = *table;

}

void ModBus_Handler(MB_handler_t *handler)
{
	if(handler->transport.GetFlag() == 1)
	  {
		  handler->transport.ReceivePacket(handler);
		  ModBus_HandlerPacket(handler);
		  handler->transport.ResetFlag();
	  }
}


ModBus_Error_t ModBus_ResponseToMaster(MB_handler_t *handler, ModBus_Error_t response_ok)
{
	if(handler == NULL)
		return MODBUS_ERROR_HANDLER_NOT_DEFINED;

	uint16_t crc16;

	switch (response_ok)
	{
		case MODBUS_OK:
			crc16 = CRC16_calc(handler->buffer_tx, handler->response_size);

			handler->buffer_tx[handler->response_size] = (uint8_t)(crc16 & 0x00FF);
			handler->buffer_tx[handler->response_size + 1] = (uint8_t)((crc16 >> 8) & 0x00FF);

			return handler->transport.TransmitPacket(handler->buffer_tx, (handler->response_size + 2));

			break;
		case MODBUS_ERROR_INVALID_TABLE_INDEX:
			handler->response_size = 3;

			handler->buffer_tx[0] = handler->id;
			handler->buffer_tx[1] = (handler->packet_info.function_code + 0x80);
			handler->buffer_tx[2] = MODBUS_ERR_CODE_ILLEGAL_ADDRESS;

			crc16 = CRC16_calc(handler->buffer_tx, handler->response_size);

			handler->buffer_tx[handler->response_size] = (uint8_t)(crc16 & 0x00FF);
			handler->buffer_tx[handler->response_size + 1] = (uint8_t)((crc16 >> 8) & 0x00FF);

			return handler->transport.TransmitPacket(handler->buffer_tx, (handler->response_size + 2));
		break;
		default:
			break;
	}



}

static inline uint16_t calc_quantity(uint8_t *data_payload)
{
	uint16_t quantity = 0;

	quantity  = (data_payload[4] << 8);
	quantity |= data_payload[5];

	return quantity;
}

ModBus_Error_t ModBus_FillPacketInfo(MB_handler_t *handler)
{

	if(handler == NULL)
		return MODBUS_ERROR_HANDLER_NOT_DEFINED;

	handler->packet_info.slave_id = handler->buffer_rx[0];
	handler->packet_info.function_code = handler->buffer_rx[1];
	handler->packet_info.start_address = (uint16_t)(handler->buffer_rx[2] << 8);
	handler->packet_info.start_address |= handler->buffer_rx[3];

	handler->packet_info.quantity = 0;
	handler->packet_info.byte_count = 0;

	handler->packet_info.crc = handler->buffer_rx[handler->packet_size-2];
	handler->packet_info.crc |= ((uint16_t)(handler->buffer_rx[handler->packet_size-1] << 8) & 0xFF00);

	return MODBUS_OK;
}

ModBus_Error_t ModBus_ValidadeCRC(MB_handler_t *handler)
{
	if(handler == NULL)
		return MODBUS_ERROR_HANDLER_NOT_DEFINED;

	uint16_t crc16 = CRC16_calc(handler->buffer_rx, (handler->packet_size-2));

	if(handler->packet_info.crc == crc16)
	{
		return MODBUS_OK;
	}
	else
	{
		return MODBUS_ERROR_CRC_INVALID;
	}
}

ModBus_Error_t ModBus_ReadTable(MB_handler_t *handler)
{
	handler->packet_info.quantity = calc_quantity(handler->buffer_rx);

	const uint8_t head_bytes = 3; // ID+FC+Count
	uint8_t byte_count = 0; //(uint8_t)((handler->packet_info.quantity + 7) / 8);
	uint8_t response_size = 0;//head_bytes + byte_count;

	uint8_t current_byte = 0;

	handler->buffer_tx[0] = handler->packet_info.slave_id;
	handler->buffer_tx[1] = handler->packet_info.function_code;

	switch (handler->packet_info.function_code)
	{
		case FC01:
		case FC02:

			byte_count = (uint8_t)((handler->packet_info.quantity + 7) / 8);
			response_size = head_bytes + byte_count;

			handler->buffer_tx[2] = byte_count;
			uint8_t current_address = 0;

			for(uint8_t i=0; i<byte_count; i++)
			{
				current_byte = i+3;

				handler->buffer_tx[current_byte] = 0;

				for(uint8_t j=0; j<8; j++)
				{
					if(handler->packet_info.function_code == FC01)
						current_address = handler->table.coils[j + (i*8) + handler->packet_info.start_address];
					else if(handler->packet_info.function_code == FC02)
						current_address = handler->table.discrete_inputs[j + (i*8) + handler->packet_info.start_address];

					handler->buffer_tx[current_byte] |= (current_address << j);
				}
			}

		break;

		case FC03:
		case FC04:

			byte_count = (handler->packet_info.quantity * 2);
			response_size = head_bytes + byte_count;

			handler->buffer_tx[2] = byte_count;
			uint16_t register_value;

			for(uint8_t i=0; i<handler->packet_info.quantity; i++)
			{
				current_byte = (i*2)+3;

				if(handler->packet_info.function_code == FC03)
					register_value = handler->table.holding_registers[i+handler->packet_info.start_address];
				else if(handler->packet_info.function_code == FC04)
					register_value = handler->table.input_registers[i+handler->packet_info.start_address];

				handler->buffer_tx[current_byte]     = (uint8_t)((register_value >> 8) & 0x00FF);
				handler->buffer_tx[current_byte + 1] = (uint8_t)(register_value & 0x00FF);
			}

		break;

		default:
			break;
	}

	handler->response_size = response_size;

	return MODBUS_OK;
}


ModBus_Error_t ModBus_ExecuteFC(MB_handler_t *handler)
{
	if(handler == NULL)
		return MODBUS_ERROR_HANDLER_NOT_DEFINED;

	uint16_t start_address;
	uint16_t quantity;

	ModBus_Error_t error = MODBUS_OK;

	switch (handler->packet_info.function_code)
	{
		case FC01:
		case FC02:
		case FC03:
		case FC04:
			error = ModBus_ReadTable(handler);
		break;

		case FC05:
			if(handler->table.coils == NULL || handler->packet_info.start_address >= handler->table.coils_size)
			{
				error = MODBUS_ERROR_INVALID_TABLE_INDEX;
				break;
			}

			handler->table.coils[handler->packet_info.start_address] = (handler->buffer_rx[4] > 0) ? 1 : 0;


			handler->response_size = 6;
			memcpy(handler->buffer_tx, handler->buffer_rx, handler->response_size);

			error = MODBUS_OK;

		break;
		case FC06:
			if(handler->table.holding_registers == NULL || handler->packet_info.start_address >= handler->table.holding_registers_size)
			{
				error = MODBUS_ERROR_INVALID_TABLE_INDEX;
				break;
			}

			handler->table.holding_registers[handler->packet_info.start_address] = (handler->buffer_rx[4] << 8);
			handler->table.holding_registers[handler->packet_info.start_address] |= handler->buffer_rx[5];

			handler->response_size = 6;
			memcpy(handler->buffer_tx, handler->buffer_rx, handler->response_size);

			error = MODBUS_OK;

		break;

		case FC15:


			handler->packet_info.quantity = calc_quantity(handler->buffer_rx);
			handler->packet_info.byte_count = handler->buffer_rx[6];

			start_address = handler->packet_info.start_address;
			quantity      = handler->packet_info.quantity;

			if(handler->table.coils == NULL || (start_address + quantity) > handler->table.coils_size)
			{
				error = MODBUS_ERROR_INVALID_TABLE_INDEX;
				break;
			}

			for (uint16_t bit = 0; bit < quantity; bit++)
			{
				uint8_t byte_idx = bit / 8;
				uint8_t bit_mask = (1 << (bit % 8));

				handler->table.coils[start_address + bit] = ((handler->buffer_rx[7 + byte_idx] & bit_mask) != 0) ? 1 : 0;
			}

			handler->response_size = 6;
			memcpy(handler->buffer_tx, handler->buffer_rx, handler->response_size);

			break;

		case FC16:
			handler->packet_info.quantity = calc_quantity(handler->buffer_rx);
			handler->packet_info.byte_count = handler->buffer_rx[6];

			start_address = handler->packet_info.start_address;
			quantity      = handler->packet_info.quantity;

			if(handler->table.holding_registers == NULL || (start_address + quantity) > handler->table.holding_registers_size)
			{
				error = MODBUS_ERROR_INVALID_TABLE_INDEX;
				break;
			}

			for (uint16_t i = 0; i < quantity; i++)
			{
			    uint16_t data_idx = 7 + (i * 2);
			    handler->table.holding_registers[start_address + i] =
			        ((uint16_t)handler->buffer_rx[data_idx] << 8) | handler->buffer_rx[data_idx + 1];
			}

			handler->response_size = 6;
			memcpy(handler->buffer_tx, handler->buffer_rx, handler->response_size);

		break;

		default:
			error = MODBUS_ERROR_INVALID_FC;
			break;
	}


	return error;
}


void ModBus_HandlerPacket(MB_handler_t *handler)
{
	ModBus_ReceivePacket_t status_handler = MODBUS_HANDLER_CHECK_ID;
	ModBus_Error_t error;

	handler->last_time = HAL_GetTick();

	while(status_handler != MODBUS_HANDLER_FINISHED && status_handler != MODBUS_HANDLER_ERROR)
	{
		if((HAL_GetTick() - handler->last_time) >= HANDLER_TIMEOUT)
		{
			status_handler = MODBUS_HANDLER_TIMEOUT;
			break;
		}

		switch (status_handler)
		{
			case MODBUS_HANDLER_CHECK_ID:
				if(handler->id == handler->buffer_rx[0])
					status_handler = MODBUS_HANDLER_FILL_PACKET_INFO;
				else
				{
					error = MODBUS_OK;
					status_handler = MODBUS_HANDLER_FINISHED;
				}

			break;

			case MODBUS_HANDLER_FILL_PACKET_INFO:

				error = ModBus_FillPacketInfo(handler);
				if(error == MODBUS_OK)
					status_handler = MODBUS_HANDLER_CHECK_CRC;
				else
					status_handler = MODBUS_HANDLER_ERROR ;

			break;

			case MODBUS_HANDLER_CHECK_CRC:

				error = ModBus_ValidadeCRC(handler);
				if(error  == MODBUS_OK)
					status_handler = MODBUS_HANDLER_EXECUTE_FC;
				else
					status_handler = MODBUS_HANDLER_ERROR ;

				break;

			case MODBUS_HANDLER_EXECUTE_FC:
				error = ModBus_ExecuteFC(handler);

				status_handler = MODBUS_HANDLER_RESPONSE_TO_MASTER;
				/*
				if(error == MODBUS_OK)
					status_handler = MODBUS_HANDLER_RESPONSE_TO_MASTER;
				else
					status_handler = MODBUS_HANDLER_ERROR;
				*/

				break;

			case MODBUS_HANDLER_RESPONSE_TO_MASTER:
				error = ModBus_ResponseToMaster(handler, error);

				if(error == MODBUS_OK)
					status_handler = MODBUS_HANDLER_FINISHED;
				else
					status_handler = MODBUS_HANDLER_ERROR;
			break;
			default:
				break;
		}
	}
}

void ModBus_MountReceivedPacket(MB_handler_t *handler/*, MB_packet_t *packet_info*/)
{
	ModBus_Error_t error = MODBUS_OK;

	ModBus_FillPacketInfo(handler);

	if(ModBus_ValidadeCRC(handler) == 1)
	{
		switch (handler->packet_info.function_code)
		{
			case FC01:
			case FC02:
			case FC03:
			case FC04:
				ModBus_ReadTable(handler);
			break;

			case FC05:
				if(handler->packet_info.start_address < handler->table.coils_size)
					handler->table.coils[handler->packet_info.start_address] = handler->buffer_rx[4];
				else
					error = MODBUS_ERROR_INVALID_TABLE_INDEX;


				handler->response_size = 6;
				memcpy(handler->buffer_tx, handler->buffer_rx, handler->response_size);

			break;

			case FC06:
				if(handler->packet_info.start_address < sizeof(handler->table.holding_registers))
				{
					handler->table.holding_registers[handler->packet_info.start_address] = (handler->buffer_rx[4] << 8);
					handler->table.holding_registers[handler->packet_info.start_address] |= handler->buffer_rx[5];
				}
				else
					error = MODBUS_ERROR_INVALID_TABLE_INDEX;

				handler->response_size = 6;
				memcpy(handler->buffer_tx, handler->buffer_rx, handler->response_size);

			break;

			case FC15:
				handler->packet_info.quantity = calc_quantity(handler->buffer_rx);
				handler->packet_info.byte_count = handler->buffer_rx[6];

				uint8_t mask;

				for(uint16_t j=0; j<handler->packet_info.byte_count; j++)
				{
					uint16_t index = handler->packet_info.start_address + (j * 8);

					for(uint16_t i=0; i<8; i++)
					{
						mask = (1<<i);

						handler->table.coils[index + i]  = ((handler->buffer_rx[j+7] & mask) > 0);
					}
				}

				handler->response_size = 6;
				memcpy(handler->buffer_tx, handler->buffer_rx, handler->response_size);

				break;

			case FC16:
				handler->packet_info.quantity = calc_quantity(handler->buffer_rx);
				handler->packet_info.byte_count = handler->buffer_rx[6];

				for(uint8_t i=0; i<handler->packet_info.quantity; i++)
				{
					uint8_t high_byte_index = (i * 2) + 3;
					uint8_t low_byte_index  = high_byte_index + 1;

					handler->table.holding_registers[handler->packet_info.start_address + i]  = ((handler->buffer_rx[high_byte_index + 4]) << 8);
					handler->table.holding_registers[handler->packet_info.start_address + i]  |= (handler->buffer_rx[low_byte_index  + 4]);
				}

				handler->response_size = 6;
				memcpy(handler->buffer_tx, handler->buffer_rx, handler->response_size);

			break;
			default:
				break;
		}

		ModBus_ResponseToMaster(handler, error);

	}
}

void ModBus_NewTabele(ModBus_Table_t *table)
{

}







