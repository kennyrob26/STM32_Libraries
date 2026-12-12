/*
 * modbus_interface_config.h
 *
 *  Created on: Nov 25, 2026
 *      Author: kenny
 */

#ifndef MODBUS_SLAVE_LIBRARY_FOR_STM32_INC_MODBUS_INTERFACE_CONFIG_H_
#define MODBUS_SLAVE_LIBRARY_FOR_STM32_INC_MODBUS_INTERFACE_CONFIG_H_

#include "modbus.h"
#include "max485.h"
#include <string.h>

void modbus_port_init(MB_handler_t *handler, uint8_t slave_id, ModBus_Table_t *table);


#endif /* MODBUS_SLAVE_LIBRARY_FOR_STM32_INC_MODBUS_INTERFACE_CONFIG_H_ */

