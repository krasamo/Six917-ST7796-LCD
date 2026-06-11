/***************************************************************************/ /**
 * @file humidity_sensor.c
 * @brief Humidity sensor
 *******************************************************************************
 * # License
 * <b>Copyright 2024 Silicon Laboratories Inc. www.silabs.com</b>
 *******************************************************************************
 *
 * The licensor of this software is Silicon Laboratories Inc. Your use of this
 * software is governed by the terms of Silicon Labs Master Software License
 * Agreement (MSLA) available at
 * www.silabs.com/about-us/legal/master-software-license-agreement. This
 * software is distributed to you in Source Code format and is governed by the
 * sections of the MSLA applicable to Source Code.
 *
 ******************************************************************************/
#include "rsi_debug.h"
#include "sl_si91x_si70xx.h"
#include "humidity_sensor.h"
#include "sl_sleeptimer.h"
#include "sl_si91x_driver_gpio.h"
#define USER_REG_1   0xBA                // writing data into user register
/*******************************************************************************
 ******************************  Data Types  ***********************************
 ******************************************************************************/
/*******************************************************************************
 *************************** LOCAL VARIABLES   *******************************
 ******************************************************************************/

void humidity_sensor_init(void)
{
  sl_status_t status;
  uint8_t firm_rev;
  uint32_t humidity;
  int32_t temperature;
  uint8_t value;

  // reset the sensor
  status = sl_si91x_si70xx_reset(SL_ULP_I2C, SI70XX_SLAVE_ADDR);
  if (status != SL_STATUS_OK) {
    printf("Sensor reset un-successful, Error Code: 0x%ld \r\n", status);
    return;
  }
    sl_sleeptimer_delay_millisecond(10);
  // Initializes sensor and reads electronic ID 1st byte
  status = sl_si91x_si70xx_init(SL_ULP_I2C, SI70XX_SLAVE_ADDR, SL_EID_FIRST_BYTE);
  if (status != SL_STATUS_OK) {
    printf("Sensor initialization un-successful, Error Code: 0x%02lX \r\n", status);
    return;
  }
    sl_sleeptimer_delay_millisecond(10);
  // Initializes sensor and reads electronic ID 2nd byte
  status = sl_si91x_si70xx_init(SL_ULP_I2C, SI70XX_SLAVE_ADDR, SL_EID_SECOND_BYTE);
  if (status != SL_STATUS_OK) {
    printf("Sensor initialization un-successful, Error Code: 0x%02lX \r\n", status);
    return;
  }
    sl_sleeptimer_delay_millisecond(10);
  // Get sensor internal firmware version of sensor
  status = sl_si91x_si70xx_get_firmware_revision(SL_ULP_I2C, SI70XX_SLAVE_ADDR, &firm_rev);
  if (status != SL_STATUS_OK) {
    printf("Sensor firmware version un-successful, Error Code: 0x%ld \r\n", status);
    return;
  }
    sl_sleeptimer_delay_millisecond(10);
  // write register data into sensor
  status = sl_si91x_si70xx_write_control_register(SL_ULP_I2C, SI70XX_SLAVE_ADDR, SL_RH_T_USER_REG, USER_REG_1);
  if (status != SL_STATUS_OK) {
    printf("Sensor user register 1 write data failed, Error Code: 0x%ld \r\n", status);
    return;
  }
  // Reads register data from sensor
  status = sl_si91x_si70xx_read_control_register(SL_ULP_I2C, SI70XX_SLAVE_ADDR, SL_RH_T_USER_REG, &value);
  if (status != SL_STATUS_OK) {
    printf("Sensor user register 1 read failed, Error Code: 0x%ld \r\n", status);
    return;
  }
    sl_sleeptimer_delay_millisecond(10);
  // Reads temperature from humidity from sensor
  status = sl_si91x_si70xx_read_temp_from_rh(SL_ULP_I2C, SI70XX_SLAVE_ADDR, &humidity, &temperature);
  if (status != SL_STATUS_OK) {
    printf("Sensor temperature read failed, Error Code: 0x%ld \r\n", status);
    return;
  }
  // measure humidity data from sensor
  status = sl_si91x_si70xx_measure_humidity(SL_ULP_I2C, SI70XX_SLAVE_ADDR, &humidity);
  if (status != SL_STATUS_OK) {
    printf("Sensor humidity read failed, Error Code: 0x%ld \r\n", status);
    return;
  }
    sl_sleeptimer_delay_millisecond(10);
  // measure temperature data from sensor
  status = sl_si91x_si70xx_measure_temperature(SL_ULP_I2C, SI70XX_SLAVE_ADDR, &temperature);
  if (status != SL_STATUS_OK) {
    printf("Sensor temperature read failed, Error Code: 0x%ld \r\n", status);
    return;
  }
    sl_sleeptimer_delay_millisecond(10);
  printf("Humidity sensor initialized\r\n");
}

sl_status_t humidity_read(uint32_t *humidity, int32_t *temperature)
{
  sl_status_t status  = sl_si91x_si70xx_measure_rh_and_temp(SL_ULP_I2C, SI70XX_SLAVE_ADDR, humidity, temperature);
  if (status != SL_STATUS_OK) {
    printf("Sensor temperature read failed, Error Code: 0x%ld \r\n", status);
  }
  return status;
}