#ifndef POC_I2C_SCAN_H
#define POC_I2C_SCAN_H

#include "main.h"
#include <stdbool.h>

/* Releases codec /RESET (PE0), probes 7-bit addresses 0x08..0x77 on the bus and
 * prints every ACK. Returns true when the TLV320AIC3104 (0x18) answered.
 * Leaves /RESET released; codec_app_start() re-applies its own reset sequence. */
bool poc_i2c_scan(I2C_HandleTypeDef *i2c);

#endif
