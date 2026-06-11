####################################################################
# Automatically-generated file. Do not edit!                       #
####################################################################

set(SDK_PATH "/Users/sebas/.silabs/slt/installs/conan/p/simpl35774a752829c/p")
set(COPIED_SDK_PATH "simplicity_sdk_2025.12.3")
set(PKG_PATH "/Users/sebas/.silabs/slt/installs")

add_library(slc OBJECT
    "${SDK_PATH}/../../wisec552428a457111/p/components/board/silabs/src/rsi_board.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/core/chip/src/iPMU_prog/iPMU_dotc/ipmu_apis.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/core/chip/src/iPMU_prog/iPMU_dotc/rsi_system_config_917.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/core/chip/src/rsi_deepsleep_soc.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/core/chip/src/rsi_ps_ram_func.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/core/chip/src/startup_si91x.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/core/chip/src/system_si91x.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/core/common/src/rsi_debug.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/core/common/src/sl_si91x_stack_object_declare.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/core/common/src/syscalls.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/core/config/src/rsi_nvic_priorities_config.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/cmsis_driver/GSPI.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/cmsis_driver/UDMA.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/cmsis_driver/USART.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/hardware_drivers/rgb_led/src/sl_si91x_rgb_led.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/hardware_drivers/si70xx_sensor/src/sl_si91x_si70xx.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/hardware_drivers/veml6035/src/sl_si91x_veml6035.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/peripheral_drivers/src/aux_reference_volt_config.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/peripheral_drivers/src/clock_update.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/peripheral_drivers/src/rsi_adc.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/peripheral_drivers/src/rsi_crc.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/peripheral_drivers/src/rsi_dac.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/peripheral_drivers/src/rsi_egpio.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/peripheral_drivers/src/rsi_gspi.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/peripheral_drivers/src/rsi_opamp.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/peripheral_drivers/src/rsi_qspi.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/peripheral_drivers/src/rsi_sysrtc.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/peripheral_drivers/src/rsi_timers.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/peripheral_drivers/src/rsi_udma.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/peripheral_drivers/src/rsi_udma_wrapper.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/peripheral_drivers/src/rsi_usart.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/service/clock_manager/src/sl_si91x_clock_manager.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/service/sleeptimer/src/sl_sleeptimer_hal_si91x_sysrtc.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/systemlevel/src/rsi_bod.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/systemlevel/src/rsi_ipmu.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/systemlevel/src/rsi_pll.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/systemlevel/src/rsi_rtc.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/systemlevel/src/rsi_temp_sensor.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/systemlevel/src/rsi_time_period.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/systemlevel/src/rsi_ulpss_clk.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/unified_api/src/rsi_d_cache.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/unified_api/src/sl_si91x_adc.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/unified_api/src/sl_si91x_bjt_temperature_sensor.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/unified_api/src/sl_si91x_dma.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/unified_api/src/sl_si91x_driver_gpio.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/unified_api/src/sl_si91x_gspi.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/unified_api/src/sl_si91x_i2c.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/unified_api/src/sl_si91x_psram.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/unified_api/src/sl_si91x_psram_handle.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/unified_peripheral_drivers/src/sl_si91x_peripheral_gpio.c"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/unified_peripheral_drivers/src/sl_si91x_peripheral_i2c.c"
    "${SDK_PATH}/platform_common/platform/common/src/sl_assert.c"
    "${SDK_PATH}/platform_common/platform/common/src/sl_syscalls.c"
    "${SDK_PATH}/platform_core/platform/common/src/sl_core_cortexm.c"
    "${SDK_PATH}/platform_core/platform/service/sl_main/src/sl_main_init.c"
    "${SDK_PATH}/platform_core/platform/service/sl_main/src/sl_main_init_memory.c"
    "${SDK_PATH}/platform_core/platform/service/sl_main/src/sl_main_process_action.c"
    "${SDK_PATH}/platform_core/platform/service/sleeptimer/src/sl_sleeptimer.c"
    "../app.c"
    "../autogen/sl_event_handler.c"
    "../autogen/sl_i2c_init.c"
    "../autogen/sl_si91x_rgb_led_instances.c"
    "../main.c"
)

target_include_directories(slc PUBLIC
   "../config"
   "../autogen"
   "../."
    "${SDK_PATH}/platform_common/platform/common/inc"
    "${SDK_PATH}/cmsis/Core/Include"
    "${SDK_PATH}/platform_core/platform/common/inc"
    "${SDK_PATH}/platform_core/platform/service/sl_main/inc"
    "${SDK_PATH}/platform_core/platform/service/sl_main/src"
    "${SDK_PATH}/platform_core/platform/service/sleeptimer/inc"
    "${SDK_PATH}/platform_core/platform/service/sleeptimer/src"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/cmsis_driver/CMSIS/Driver/Include"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/cmsis_driver"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/core/common/inc"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/unified_api/inc"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/rom_driver/inc"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/core/chip/inc"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/peripheral_drivers/inc"
    "${SDK_PATH}/../../wisec552428a457111/p/components/board/silabs/inc"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/core/config"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/service/sl_log/inc"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/service/clock_manager/inc"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/unified_peripheral_drivers/inc"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/hardware_drivers/si70xx_sensor/inc"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/hardware_drivers/rgb_led/inc"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/hardware_drivers/veml6035/inc"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/service/sleeptimer/inc"
    "${SDK_PATH}/../../wisec552428a457111/p/components/device/silabs/si91x/mcu/drivers/systemlevel/inc"
)

target_compile_definitions(slc PUBLIC
    "SL_COMPONENT_CATALOG_PRESENT=1"
    "SL_CODE_COMPONENT_CORE=core"
    "SL_CODE_COMPONENT_SLEEPTIMER=sleeptimer"
    "SIWG917M111MGTBA=1"
    "SLI_SI917=1"
    "SLI_SI917B0=1"
    "SLI_SI91X_MCU_ENABLE_FLASH_BASED_EXECUTION=1"
    "SLI_SI91X_MCU_EXTERNAL_LDO_FOR_PSRAM=1"
    "SI917_DEVKIT=1"
    "SLI_SI91X_MCU_COMMON_FLASH_MODE=1"
    "SLI_SI91X_MCU_CONFIG_RADIO_BOARD_BASE_VER=1"
    "SLI_SI91X_MCU_CONFIG_RADIO_BOARD_VER2=1"
    "SL_BOARD_NAME=\"BRD2605A\""
    "SL_BOARD_REV=\"A02\""
    "__FREERTOS_OS_WISECONNECT=1"
    "SLI_SI91X_MCU_PSRAM_APS6404L_SQH=1"
    "SLI_SI91X_MCU_PSRAM_PRESENT=1"
    "SL_SI91X_REQUIRES_INTF_PLL=1"
    "CLOCK_ROMDRIVER_PRESENT=1"
    "ULPSS_CLOCK_ROMDRIVER_PRESENT=1"
    "SL_SI91X_BOARD_INIT=1"
    "SRAM_BASE=0x0cUL"
    "SRAM_SIZE=0x2fc00UL"
    "SLI_CODE_CLASSIFICATION_DISABLE=1"
    "SLI_SI91X_MCU_ENABLE_IPMU_APIS=1"
    "SL_SI91X_SOC_MODE=1"
    "CRC_ROMDRIVER_PRESENT=1"
    "SL_SI91X_D_CACHE_ENABLE=1"
    "QSPI_ROMDRIVER_PRESENT=1"
    "TIMER_ROMDRIVER_PRESENT=1"
    "DEBUG_ENABLE=1"
    "DEBUG_UART=1"
    "ENABLE_DEBUG_MODULE=1"
    "SL_SI91X_SI917_RAM_MEM_CONFIG=1"
    "UDMA_ROMDRIVER_PRESENT=1"
    "__STATIC_INLINE=static inline"
    "GSPI_CONFIG=1"
    "GSPI_MULTI_SLAVE=1"
    "SL_SI91X_GSPI_DMA=1"
    "SL_SI91X_I2C_DMA=1"
    "SI917=1"
    "SLI_SI91X_MCU_INTERFACE=1"
    "TA_DEEP_SLEEP_COMMON_FLASH=1"
    "SI917_RGB_DRIVER_OLD=1"
    "SI91X_PLATFORM=1"
    "SI91X_SYSRTC_PRESENT=1"
    "SL_SLEEP_TIMER=1"
    "__WEAK=__attribute__((weak))"
    "PLL_ROMDRIVER_PRESENT=1"
)

target_link_libraries(slc PUBLIC
    "-Wl,--start-group"
    "gcc"
    "c"
    "m"
    "nosys"
    "-Wl,--end-group"
)
target_compile_options(slc PUBLIC
    $<$<COMPILE_LANGUAGE:C>:-mcpu=cortex-m4>
    $<$<COMPILE_LANGUAGE:C>:-mthumb>
    $<$<COMPILE_LANGUAGE:C>:-mfpu=fpv4-sp-d16>
    $<$<COMPILE_LANGUAGE:C>:-mfloat-abi=softfp>
    $<$<COMPILE_LANGUAGE:C>:-Wall>
    $<$<COMPILE_LANGUAGE:C>:-Wextra>
    $<$<COMPILE_LANGUAGE:C>:-Os>
    $<$<COMPILE_LANGUAGE:C>:-fdata-sections>
    $<$<COMPILE_LANGUAGE:C>:-ffunction-sections>
    $<$<COMPILE_LANGUAGE:C>:-fomit-frame-pointer>
    $<$<COMPILE_LANGUAGE:C>:-g>
    $<$<COMPILE_LANGUAGE:C>:--specs=nano.specs>
    "$<$<COMPILE_LANGUAGE:C>:SHELL:-Wall -Werror>"
    $<$<COMPILE_LANGUAGE:C>:-Wno-error=deprecated-declarations>
    $<$<COMPILE_LANGUAGE:C>:-mcpu=cortex-m4>
    $<$<COMPILE_LANGUAGE:C>:-fno-lto>
    $<$<COMPILE_LANGUAGE:CXX>:-mcpu=cortex-m4>
    $<$<COMPILE_LANGUAGE:CXX>:-mthumb>
    $<$<COMPILE_LANGUAGE:CXX>:-mfpu=fpv4-sp-d16>
    $<$<COMPILE_LANGUAGE:CXX>:-mfloat-abi=softfp>
    $<$<COMPILE_LANGUAGE:CXX>:-fno-rtti>
    $<$<COMPILE_LANGUAGE:CXX>:-fno-exceptions>
    $<$<COMPILE_LANGUAGE:CXX>:-Wall>
    $<$<COMPILE_LANGUAGE:CXX>:-Wextra>
    $<$<COMPILE_LANGUAGE:CXX>:-Os>
    $<$<COMPILE_LANGUAGE:CXX>:-fdata-sections>
    $<$<COMPILE_LANGUAGE:CXX>:-ffunction-sections>
    $<$<COMPILE_LANGUAGE:CXX>:-fomit-frame-pointer>
    $<$<COMPILE_LANGUAGE:CXX>:-g>
    $<$<COMPILE_LANGUAGE:CXX>:--specs=nano.specs>
    "$<$<COMPILE_LANGUAGE:CXX>:SHELL:-Wall -Werror>"
    $<$<COMPILE_LANGUAGE:CXX>:-Wno-error=deprecated-declarations>
    $<$<COMPILE_LANGUAGE:CXX>:-mcpu=cortex-m4>
    $<$<COMPILE_LANGUAGE:CXX>:-fno-lto>
    $<$<COMPILE_LANGUAGE:ASM>:-mcpu=cortex-m4>
    $<$<COMPILE_LANGUAGE:ASM>:-mthumb>
    $<$<COMPILE_LANGUAGE:ASM>:-mfpu=fpv4-sp-d16>
    $<$<COMPILE_LANGUAGE:ASM>:-mfloat-abi=softfp>
    "$<$<COMPILE_LANGUAGE:ASM>:SHELL:-x assembler-with-cpp>"
)

set(post_build_command ${POST_BUILD_EXE} postbuild "./sl_ST7796_display.slpb" --parameter build_dir:"$<TARGET_FILE_DIR:sl_ST7796_display>")
set_property(TARGET slc PROPERTY C_STANDARD 17)
set_property(TARGET slc PROPERTY CXX_STANDARD 17)
set_property(TARGET slc PROPERTY CXX_EXTENSIONS OFF)

target_link_options(slc INTERFACE
    -mcpu=cortex-m4
    -mthumb
    -mfpu=fpv4-sp-d16
    -mfloat-abi=softfp
    -T${CMAKE_CURRENT_LIST_DIR}/../autogen/linkerfile_psram_SoC.ld
    --specs=nano.specs
    "SHELL:-Xlinker -Map=$<TARGET_FILE_DIR:sl_ST7796_display>/sl_ST7796_display.map"
    -fno-lto
    -Wl,--gc-sections
    "SHELL:-u _printf_float"
)

# BEGIN_SIMPLICITY_STUDIO_METADATA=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=END_SIMPLICITY_STUDIO_METADATA