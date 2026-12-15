/*
 * modbus.h
 *
 *  Created on: Nov 2, 2026
 *      Author: kenny
 */

#ifndef MODBUS_MODBUS_H_
#define MODBUS_MODBUS_H_

//#include "stm32f4xx_hal.h"

//#include <stdint.h>
//#include "string.h"

#include "modbus_types.h"
//#include "modbus_conf.h"

//#define CRC16_POLYNOMINAL 0xA001
//
//#define MODBUS_MAX_PACKET_SIZE  256
//
//#ifndef BUFFER_TX_SIZE
//	#define BUFFER_TX_SIZE MODBUS_MAX_PACKET_SIZE
//#elif 	(BUFFER_TX_SIZE > MODBUS_MAX_PACKET_SIZE)
//	#undef BUFFER_TX_SIZE
//	#define BUFFER_TX_SIZE MODBUS_MAX_PACKET_SIZE
//#endif
//
//#ifndef BUFFER_RX_SIZE
//	#define BUFFER_RX_SIZE MODBUS_MAX_PACKET_SIZE
//#elif 	(BUFFER_RX_SIZE > MODBUS_MAX_PACKET_SIZE)
//	#undef BUFFER_RX_SIZE
//	#define BUFFER_TX_SIZE MODBUS_MAX_PACKET_SIZE
//#endif
//
//#ifndef HANDLER_TIMEOUT
//	#define HANDLER_TIMEOUT 2000
//#endif
//
//#define SWAP16(x) (((x) >> 8) | ((x) << 8))
//
//
//typedef struct _MB_handler_t MB_handler_t;
//
//
//typedef enum
//{
//	MODBUS_HANDLER_CHECK_ID        		= 0,
//	MODBUS_HANDLER_FILL_PACKET_INFO 	= 1,
//	MODBUS_HANDLER_CHECK_CRC        	= 2,
//	MODBUS_HANDLER_EXECUTE_FC       	= 3,
//	MODBUS_HANDLER_RESPONSE_TO_MASTER 	= 4,
//	MODBUS_HANDLER_NOTIFY_TABLE_UPDATE 	= 5,
//
//	MODBUS_HANDLER_FINISHED             = 200,
//	MODBUS_HANDLER_TIMEOUT              = 201,
//	MODBUS_HANDLER_ERROR                = 202
//}ModBus_ReceivePacket_t;
//
//typedef enum
//{
//	MODBUS_OK 							= 0,
//	MODBUS_ERROR 						= 1,
//	MODBUS_ERROR_HANDLER_NOT_DEFINED 	= 2,
//	MODBUS_ERROR_PACKET_MOUNT           = 3,
//	MODBUS_ERROR_CRC_INVALID            = 4,
//	MODBUS_ERROR_TABLE_NOT_DEFINED      = 5,
//	MODBUS_ERROR_INVALID_TABLE_INDEX    = 6,
//	MODBUS_ERROR_INVALID_FC				= 7,
//
//}ModBus_Error_t;
//
//typedef enum
//{
//	MODBUS_ERR_CODE_ILLEGAL_FUNCTION	= 0x01,
//	MODBUS_ERR_CODE_ILLEGAL_ADDRESS		= 0x02,
//	MODBUS_ERR_CODE_ILLEGAL_VALUE       = 0x03,
//	MODBUS_ERR_CODE_SLAVE_FAILURE       = 0x04,
//	MODBUS_ERR_CODE_ACKNOWLEDGE         = 0x05,
//	MODBUS_ERR_CODE_SLAVE_BUSY          = 0x06,
//	MODUBS_ERR_CODE_MEMORY_PARTY        = 0x08,
//}ModBus_Error_Code_t;
//
//typedef enum
//{
//	FC01 = 0x01,			//Read Coils
//	FC02 = 0x02,			//Read Discrete inputs
//	FC03 = 0x03,			//Read Holding Registers
//	FC04 = 0x04,			//Read Input Registers
//
//	FC05 = 0x05,			//Write Single Coil
//	FC06 = 0x06,			//Write Singe Register
//	FC15 = 0x0F,			//Write Multiple Coils
//	FC16 = 0x10,			//Write Multiple Registers
//}ModBus_Packet_FC_t;
//
//typedef struct
//{
//	uint8_t (*GetFlag)(void);
//	void (*ResetFlag)(void);
//	uint32_t (*GetTime)(void);
//	ModBus_Error_t (*TransmitPacket)(uint8_t *buffer, uint8_t size);
//	ModBus_Error_t (*ReceivePacket)(MB_handler_t *handler);
//	void (*TableUpdateCallback)(MB_handler_t *handler);
//
//}ModBus_Port_t;
//
//typedef struct
//{
//	uint8_t 	*coils;
//	uint16_t 	coils_size;
//	uint8_t 	*discrete_inputs;
//	uint16_t 	discrete_inputs_size;
//	uint16_t 	*holding_registers;
//	uint16_t 	holding_registers_size;
//	uint16_t 	*input_registers;
//	uint16_t 	input_registers_size;
//}ModBus_Table_t;
//
//typedef struct
//{
//	uint8_t 			slave_id;
//	ModBus_Packet_FC_t 	function_code;
//	uint8_t 			start_addres[2];
//}ModBus_Packet_Head_t;
//
//typedef struct
//{
//	uint8_t 			packet_size;
//	uint8_t 			slave_id;
//	ModBus_Packet_FC_t 	function_code;
//	uint16_t 			start_address;
//	uint16_t 			quantity;
//	uint8_t 			byte_count;
//	uint16_t 			crc;
//}ModBus_Packet_Parsed_t;
//
//
//typedef struct _MB_handler_t
//{
//	uint8_t 					id;
//	ModBus_Port_t 				port;
//
//	uint32_t 					last_time;
//	ModBus_Packet_Parsed_t 		packet_info;
//
//	ModBus_Table_t              table;
//
//	uint8_t 					packet_flag;
//
//	uint8_t 					buffer_rx[BUFFER_RX_SIZE];
//	uint8_t 					buffer_tx[BUFFER_TX_SIZE];
//
//	uint8_t 					response_size;
//
//	uint16_t 					packet_size;
//};

/*============================ --- MACROS --- ==================================================================*/

#define MODBUS_NEW_TABLE(name, coils_n, discret_inputs_n, holding_registers_n, input_registers_n) 				\
																												\
	static uint8_t  name##_coils[((coils_n) > 0) ? (coils_n) : 1];												\
	static uint8_t  name##_discret_inputs[((discret_inputs_n) > 0) ? (discret_inputs_n) : 1];					\
	static uint16_t name##_holding_registers[((holding_registers_n) > 0) ? holding_registers_n : 1];			\
	static uint16_t name##_input_registers[((input_registers_n) > 0) ? input_registers_n : 1];					\
																												\
	ModBus_Table_t name = 																						\
	{																					    					\
		.coils					= ((coils_n) > 0) ? (name##_coils) : NULL,										\
		.coils_size				= (coils_n),																	\
		.discrete_inputs	 	= ((discret_inputs_n) > 0) ? name##_discret_inputs : NULL,						\
		.discrete_inputs_size   = (discret_inputs_n),															\
		.holding_registers      = ((holding_registers_n) > 0) ? name##_holding_registers : NULL,				\
		.holding_registers_size = (holding_registers_n),														\
		.input_registers 		= ((input_registers_n) > 0) ? name##_input_registers : NULL,					\
		.input_registers_size   = (input_registers_n),															\
	}																											\

#define MODBUS_TABLE_SIZE(table)  																				\
	(																											\
		(table)->coils_size 			+ 																		\
		(table)->discrete_inputs_size 	+ 																		\
		(table)->holding_registers_size + 																		\
		(table)->input_registers_size																			\
	)																											\


/*============================ --- FUNCTIONS --- ==================================================================*/

uint16_t CRC16_calc(uint8_t *buffer, uint8_t buffer_size);

void ModBus_Init(MB_handler_t *handler, uint8_t slave_id, ModBus_Table_t *table);
void ModBus_Handler(MB_handler_t *handler);
void ModBus_HandlerPacket(MB_handler_t *handler);
void ModBus_SetCallBackUpdateTable(MB_handler_t *handler, void (*callback)(MB_handler_t *handler));

ModBus_Error_t ModBus_ResponseToMaster(MB_handler_t *handler, ModBus_Error_t response_ok);
ModBus_Error_t ModBus_FillPacketInfo(MB_handler_t *handler);
ModBus_Error_t ModBus_ValidadeCRC(MB_handler_t *handler);
ModBus_Error_t ModBus_ReadTable(MB_handler_t *handler);
ModBus_Error_t ModBus_ExecuteFC(MB_handler_t *handler);





#endif /* MODBUS_MODBUS_H_ */













