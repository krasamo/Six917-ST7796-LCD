/***************************************************************************/ /**
                                                                               * @file app.c
                                                                               * @brief Top level application functions
                                                                               *******************************************************************************
                                                                               * # License
                                                                               * <b>Copyright 2023 Silicon Laboratories Inc. www.silabs.com</b>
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
#include "app.h"
#include <stdio.h>
#include <sl_status.h>
#include <sl_gpio_board.h>
#include <sl_sleeptimer.h>
#include <sl_si91x_gspi_common_config.h>
#include <sl_si91x_psram.h>
#include <sl_si91x_psram_handle.h>
#include <mipi_dbi.h>
#include <mipi_dbi_spi.h>
#include <lvgl.h>
#include "sensors/humidity_sensor.h"
#include "sensors/light_sensor.h"
// #include "sensors/rgb_led.h"

#define LVGL_TIMER_PERIOD 1

sl_status_t PSRAM_init(void);
sl_status_t ST7796_init(void);
sl_status_t ST7796_set_addr_window(uint16_t x, uint16_t y, int16_t w, uint16_t h);
sl_status_t send_command(uint8_t command, const uint8_t *data, uint8_t len);
sl_status_t write_pixels(uint16_t *color, uint32_t len);
sl_status_t write_display(const void *framebuf, size_t framebuf_len, mipi_dbi_transfer_complete_callback_t callback);
sl_status_t lvgl_display_init(void);
void lvgl_tick_timer_callback(sl_sleeptimer_timer_handle_t *timer, void *data);
void init_lvgl(void);
void disp_flush(lv_disp_drv_t *disp_drv, const lv_area_t *area, lv_color_t *color_p);
void draw_hello_world(void);

static sl_sleeptimer_timer_handle_t lvgl_tick_timer;
static uint16_t *framebuffer1 = (uint16_t *)PSRAM_BASE_ADDRESS;
static uint16_t *framebuffer2 = (uint16_t *)PSRAM_BASE_ADDRESS + (DISPLAY_WIDTH * DISPLAY_HEIGHT * sizeof(lv_color_t));

static lv_disp_draw_buf_t draw_buf;
static lv_disp_drv_t disp_drv;

static struct mipi_dbi_device mipi_dbi_device;
static uint16_t dma_buffer[MAX_FRAMEBUFFER_PIXEL_COUNT];

MIPI_DBI_SPI_INTERFACE_DEFINE(mipi_config,
                              SL_GSPI_BITRATE,
                              SL_GSPI_MODE_0,
                              SL_GSPI_MASTER_HW_OUTPUT,
                              SL_GSPI_MASTER_CS0__PORT,
                              SL_GSPI_MASTER_CS0__PIN,
                              HP,
                              SL_SI91X_GPIO_10_PIN);

lv_obj_t * label_humidity_sensors = NULL;
lv_obj_t * label_tempeature_sensors = NULL;
lv_obj_t * label_white_light_sensors = NULL;
lv_obj_t * label_ambient_light_sensors = NULL;
void draw_hello_world(void)
{
    LV_IMG_DECLARE(krasamo_llc_logo);

    /* 1. Create a Main Container (Vertical Stack) */
    lv_obj_t *main_cont = lv_obj_create(lv_scr_act());
    lv_obj_set_size(main_cont, lv_pct(100), lv_pct(100));
    lv_obj_set_flex_flow(main_cont, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(main_cont, 10, 0); // Outer padding
    lv_obj_set_style_pad_row(main_cont, 15, 0); // Space BETWEEN rows
    lv_obj_align(main_cont, LV_ALIGN_CENTER, 0, 0);

    /* 2. Create the First Row */
    lv_obj_t *row1 = lv_obj_create(main_cont);
    lv_obj_set_size(row1, lv_pct(100), krasamo_llc_logo.header.h);
    lv_obj_set_flex_flow(row1, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_border_width(row1, 0, 0);
    lv_obj_set_style_pad_all(row1, 0, 0);

    /* Elements for Row 1 */
    lv_obj_t *krasamo_logo_img = lv_img_create(row1);
    lv_img_set_src(krasamo_logo_img, &krasamo_llc_logo);
    // lv_obj_align(krasamo_logo_img, LV_ALIGN_TOP_MID, 0, 18);
    lv_obj_set_style_align(krasamo_logo_img, LV_ALIGN_TOP_MID, 0);
    lv_obj_add_flag(krasamo_logo_img, LV_OBJ_FLAG_FLOATING);



    /* 3. Create the Second Row */
    lv_obj_t *row2 = lv_obj_create(main_cont);
    lv_obj_set_size(row2, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_style_border_width(row2, 0, 0);
    lv_obj_set_style_pad_all(row2, 0, 0);

    lv_obj_t *label_hola_unimet = lv_label_create(row2);
    lv_label_set_long_mode(label_hola_unimet, LV_LABEL_LONG_SCROLL_CIRCULAR); /*Circular scroll*/
    lv_obj_set_width(label_hola_unimet, 284);
    lv_label_set_text(label_hola_unimet, "Krasamo's Prototype");
    lv_obj_set_style_text_font(label_hola_unimet, &lv_font_montserrat_24, 0);
    lv_obj_align(label_hola_unimet, LV_ALIGN_TOP_MID, 0, 38);
    lv_obj_set_flex_align(row2, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    // Force the "Left" button to stay at the far left regardless of flex center
    // lv_obj_set_style_align(krasamo_logo_img, LV_ALIGN_LEFT_MID, 0);
    // lv_obj_add_flag(krasamo_logo_img, LV_OBJ_FLAG_FLOATING);


    lv_obj_t *row3= lv_obj_create(main_cont);
    lv_obj_set_size(row3, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_style_border_width(row3, 0, 0);
    lv_obj_set_style_pad_all(row3, 0, 0);
    label_humidity_sensors = lv_label_create(row3);
    lv_label_set_long_mode(label_humidity_sensors, LV_LABEL_LONG_WRAP);
    lv_label_set_text(label_humidity_sensors, "Relative humidity: 0");

    lv_obj_t *row4= lv_obj_create(main_cont);
    lv_obj_set_size(row4, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_style_border_width(row4, 0, 0);
    lv_obj_set_style_pad_all(row4, 0, 0);
    label_tempeature_sensors = lv_label_create(row4);
    lv_label_set_long_mode(label_tempeature_sensors, LV_LABEL_LONG_WRAP);
    lv_label_set_text(label_tempeature_sensors, "Ambient tempeature: 0 C"); 

    lv_obj_t *row5= lv_obj_create(main_cont);
    lv_obj_set_size(row5, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_style_border_width(row5, 0, 0);
    lv_obj_set_style_pad_all(row5, 0, 0);
    label_white_light_sensors = lv_label_create(row5);
    lv_label_set_long_mode(label_white_light_sensors, LV_LABEL_LONG_WRAP);
    lv_label_set_text(label_white_light_sensors, "White light: 0 lux"); 

    lv_obj_t *row6= lv_obj_create(main_cont);
    lv_obj_set_size(row6, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_style_border_width(row6, 0, 0);
    lv_obj_set_style_pad_all(row6, 0, 0);
    label_ambient_light_sensors = lv_label_create(row6);
    lv_label_set_long_mode(label_ambient_light_sensors, LV_LABEL_LONG_WRAP);
    lv_label_set_text(label_ambient_light_sensors, "Ambient light: 0 lux"); 
}

/*******************************************************************************
 * Initialize application.
 ******************************************************************************/
void app_init(void)
{
    sl_status_t status = SL_STATUS_OK;
    if (PSRAM_init() != SL_STATUS_OK)
    {
        printf("PSRAM_init faild 0x%02lX\r\n", status);
        return;
    }
    light_sensor_init();
    humidity_sensor_init();

    // init MIPI driver
    status = mipi_dbi_device_init(&mipi_dbi_device, (const struct mipi_dbi_config *)&mipi_config);
    if (status != SL_STATUS_OK)
    {
        printf("mipi_dbi_device_init 0x%02lX\r\n", status);
        return;
    }
    printf("mipi dbi device init done\r\n");

    if (ST7796_init() != SL_STATUS_OK)
    {
        printf("ST7796_init faild 0x%02lX\r\n", status);
        return;
    }
    sl_sleeptimer_start_periodic_timer_ms(&lvgl_tick_timer,
                                          LVGL_TIMER_PERIOD,
                                          lvgl_tick_timer_callback,
                                          NULL,
                                          0,
                                          0);
    printf("Start sleep timer %dms\r\n", LVGL_TIMER_PERIOD);
    init_lvgl();

    draw_hello_world();
}

static int ticks_acc = 0;
/*******************************************************************************
 * App ticking function.
 ******************************************************************************/

int circular_index = 0;
uint32_t huminity = 0;
int32_t temperature = 0;
float32_t white_light = 0.0f;
float32_t ambient_light = 0.0f;

void app_process_action(void)
{
    lv_timer_handler_run_in_period(5);
    if (ticks_acc > 15 && label_ambient_light_sensors != NULL)
    {
        uint32_t temp_huminity = 0;
        int32_t temp_temperature = 0;
        float32_t temp_white_light = 0.0f;
        float32_t temp_ambient_light = 0.0f;

        printf("%d\n\r", circular_index);
        switch (circular_index)
        {
        case 1:
            humidity_read(&temp_huminity, &temp_temperature);


            if (temp_huminity != huminity) {
                huminity = temp_huminity;
                lv_label_set_text_fmt(label_humidity_sensors, "Relative humidity: %ld%%", huminity);
            }
            
            if (temp_temperature != temperature) {
                temperature = temp_temperature;
                lv_label_set_text_fmt(label_tempeature_sensors, "Ambient tempeature: %ld C", temperature); 
            }
            break;
        case 2:
            white_light_read(&temp_white_light);
            printf("%f\n\r", temp_white_light);
            if (temp_white_light != white_light) {
                white_light = temp_white_light;
                lv_label_set_text_fmt(label_white_light_sensors, "White light: %ld lux", (uint32_t)white_light); 
            }
            break;
        case 3:
            ambient_light_read(&temp_ambient_light);
            if (temp_ambient_light != ambient_light) {
                ambient_light = temp_ambient_light;
                lv_label_set_text_fmt(label_ambient_light_sensors, "Ambient light: %ld lux", (uint32_t)ambient_light); 
            }
            break;
        default:
            circular_index = 0;
            break;
        }
        circular_index += 1;

        // lv_label_set_text_fmt(label_sensors, "Relative humidity: %ld%%\nBoard Tempeature: %ld C\nWhite light: %ld lux\nAmbient light: %ld lux",huminity, temperature, (uint32_t)white_light, (uint32_t)ambient_light );
        ticks_acc = 0;
    }
    ticks_acc += 1;
}

void lvgl_tick_timer_callback(sl_sleeptimer_timer_handle_t *timer,
                              void *data)
{
    (void)timer;
    (void)data;

    lv_tick_inc(LVGL_TIMER_PERIOD);
}

sl_status_t PSRAM_init(void)
{
    sl_status_t status = SL_STATUS_OK;
    status = sl_si91x_psram_uninit();
    if (status != SL_STATUS_OK)
    {
        return status;
    }
    printf("psram uninit done\r\n");

    // Initialize PSRAM. Just to throw an error if the PSRAM is not present
    status = sl_si91x_psram_init();
    if (status != PSRAM_SUCCESS)
    {
        return status;
    }
    printf("psram init done\r\n");
    return status;
}

sl_status_t ST7796_init(void)
{
    const uint8_t col_16bit = 0x55;
    const uint8_t memCtrl = 0x55;

    sl_status_t status = SL_STATUS_OK;
    status = send_command(ST7796_SWRESET, NULL, 0);
    if (status != SL_STATUS_OK)
    {
        return status;
    }
    sl_sleeptimer_delay_millisecond(150);
    status = send_command(ST7796_SLPOUT, NULL, 0);
    if (status != SL_STATUS_OK)
    {
        return status;
    }
    sl_sleeptimer_delay_millisecond(10);
    status = send_command(ST7796_COLMOD, &col_16bit, 1);
    if (status != SL_STATUS_OK)
    {
        return status;
    }
    sl_sleeptimer_delay_millisecond(10);
    status = send_command(ST7796_MADCTL, &memCtrl, 1);
    if (status != SL_STATUS_OK)
    {
        return status;
    }
    sl_sleeptimer_delay_millisecond(10);
    status = send_command(ST7796_INVOFF, NULL, 0);
    if (status != SL_STATUS_OK)
    {
        return status;
    }
    sl_sleeptimer_delay_millisecond(10);
    status = send_command(ST7796_NORON, NULL, 0);
    if (status != SL_STATUS_OK)
    {
        return status;
    }
    sl_sleeptimer_delay_millisecond(10);
    status = send_command(ST7796_DISPON, NULL, 0);
    if (status != SL_STATUS_OK)
    {
        return status;
    }
    sl_sleeptimer_delay_millisecond(10);
    printf("ST7796 display init done\r\n");

    // rotate 90deg
    uint8_t madctl = ST7796_MADCTL_MV | ST7796_MADCTL_RGB;
    status = send_command(ST7796_MADCTL, &madctl, 1);
    if (status != SL_STATUS_OK)
    {
        return status;
    }
    sl_sleeptimer_delay_millisecond(10);
    printf("ST7796 rotate done\r\n");

    return status;
}

sl_status_t send_command(uint8_t command,
                         const uint8_t *data,
                         uint8_t len)
{
    return mipi_dbi_device.api->command_write(
        &mipi_dbi_device,
        command,
        data, len);
}

sl_status_t ST7796_set_addr_window(uint16_t x, uint16_t y, int16_t w, uint16_t h)
{
    sl_status_t status;
    uint16_t x1 = x + w - 1;
    uint16_t y1 = y + h - 1;
    uint8_t posx[4] = {x >> 8, x & 0xFF, x1 >> 8, x1 & 0xff};
    uint8_t posy[4] = {y >> 8, y & 0xFF, y1 >> 8, y1 & 0xff};

    status = send_command(ST7796_CASET, posx, 4);
    if (SL_STATUS_OK != status)
    {
        return status;
    }

    status = send_command(ST7796_RASET, posy, 4);
    if (SL_STATUS_OK != status)
    {
        return status;
    }

    // Write to display RAM
    return send_command(ST7796_RAMWR, NULL, 0);
}

static volatile uint8_t block_write_pixels = 0;
void write_pixels_transfer_complete_callback(void)
{
    block_write_pixels = false;
}

sl_status_t write_pixels(uint16_t *color, uint32_t len)
{
    uint32_t i, n, size;
    sl_status_t status;

    if (!len)
    {
        return SL_STATUS_INVALID_PARAMETER;
    }
    for (n = 0; n < len; n += MAX_FRAMEBUFFER_PIXEL_COUNT)
    {
        while (block_write_pixels)
            ;
        if (n + MAX_FRAMEBUFFER_PIXEL_COUNT <= len)
        {
            size = MAX_FRAMEBUFFER_PIXEL_COUNT;
        }
        else
        {
            size = len - n;
        }

        for (i = 0; i < size; i++)
        {
            dma_buffer[i] = (*color) >> 8 | ((uint16_t)((*color) & 0xff) << 8);
            color++;
        }
        block_write_pixels = true;
        status = write_display(dma_buffer,
                               size * 2,
                               write_pixels_transfer_complete_callback);
        if (SL_STATUS_OK != status)
        {
            block_write_pixels = false;
            return SL_STATUS_IO;
        }
    }

    while (block_write_pixels)
        ;
    return SL_STATUS_OK;
}

sl_status_t write_display(const void *framebuf, size_t framebuf_len, mipi_dbi_transfer_complete_callback_t callback)
{
    struct mipi_dbi_display_buffer_descriptor desc;

    desc.buf_size = framebuf_len;

    return mipi_dbi_device.api->write_display(
        &mipi_dbi_device,
        (const uint8_t *)framebuf,
        &desc,
        PIXEL_FORMAT_RGB_565,
        callback);
}

void init_lvgl()
{
    lv_init();
    lv_disp_draw_buf_init(&draw_buf, (lv_color_t *)framebuffer1, framebuffer2, DISPLAY_WIDTH * DISPLAY_HEIGHT);
    lv_disp_drv_init(&disp_drv);

    disp_drv.hor_res = DISPLAY_WIDTH;
    disp_drv.ver_res = DISPLAY_HEIGHT;
    disp_drv.flush_cb = disp_flush;
    disp_drv.draw_buf = &draw_buf;

    lv_disp_drv_register(&disp_drv);
}

void disp_flush(lv_disp_drv_t *disp_drv, const lv_area_t *area, lv_color_t *color_p)
{
    uint16_t w = area->x2 - area->x1 + 1;
    uint16_t h = area->y2 - area->y1 + 1;
    ST7796_set_addr_window(area->x1, area->y1, w, h);
    write_pixels((uint16_t *)color_p, w * h);
    // (x1 >= 0) && (x1 < DISPLAY_WIDTH) && (x2 >= 0) && (x2 < DISPLAY_WIDTH) && (y1 >= 0) && (y1 < DISPLAY_HEIGHT) && (y2 >= 0) && (y2 < DISPLAY_HEIGHT) && (x2 >= x1) && (y2 >= y1)
    lv_disp_flush_ready(disp_drv);
}
