#include "poc_i2c_scan.h"
#include "poc_console.h"
#include "tlv320aic3104.h"

bool poc_i2c_scan(I2C_HandleTypeDef *i2c)
{
    bool codec_found = false;
    unsigned found = 0U;

    HAL_GPIO_WritePin(SAI_reset_GPIO_Port, SAI_reset_Pin, GPIO_PIN_SET);
    HAL_Delay(2U);

    poc_console_write("i2c: scanning I2C1 (PB6/PB7)\r\n");
    for (uint16_t address = 0x08U; address <= 0x77U; ++address)
    {
        if (HAL_I2C_IsDeviceReady(i2c, (uint16_t)(address << 1), 2U, 5U) == HAL_OK)
        {
            ++found;
            poc_console_printf("i2c: ACK at 0x%02X%s\r\n", (unsigned)address,
                               address == AIC3104_I2C_ADDRESS ? " (TLV320AIC3104)" : "");
            if (address == AIC3104_I2C_ADDRESS) codec_found = true;
        }
    }
    poc_console_printf("i2c: %u device(s), codec %s\r\n", found,
                       codec_found ? "found" : "MISSING");
    return codec_found;
}
