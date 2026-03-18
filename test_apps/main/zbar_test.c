#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#include "esp_jpeg_dec.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "zbar.h"

static const char *TAG = "zbar_test";

extern const uint8_t barcode_esp_jpg_start[] asm("_binary_barcode_esp_jpg_start");
extern const uint8_t barcode_esp_jpg_end[] asm("_binary_barcode_esp_jpg_end");

typedef struct {
    uint8_t *rgb_data;
    size_t width;
    size_t height;
} jpeg_image_t;

static void rgb888_to_y800(const uint8_t *rgb, uint8_t *gray, size_t width, size_t height)
{
    size_t pixels = width * height;
    for (size_t i = 0, j = 0; j < pixels; i += 3, j++) {
        uint8_t r = rgb[i];
        uint8_t g = rgb[i + 1];
        uint8_t b = rgb[i + 2];
        gray[j] = (uint8_t)((77 * r + 150 * g + 29 * b) >> 8);
    }
}

static bool decode_embedded_jpeg(jpeg_image_t *out_image)
{
    jpeg_error_t ret = JPEG_ERR_OK;
    jpeg_dec_handle_t jpeg_dec = NULL;
    jpeg_dec_io_t io = {
        .inbuf = (uint8_t *)barcode_esp_jpg_start,
        .inbuf_len = (int)(barcode_esp_jpg_end - barcode_esp_jpg_start),
    };
    jpeg_dec_header_info_t out_info = {0};
    jpeg_dec_config_t config = DEFAULT_JPEG_DEC_CONFIG();
    config.output_type = JPEG_PIXEL_FORMAT_RGB888;

    ret = jpeg_dec_open(&config, &jpeg_dec);
    if (ret != JPEG_ERR_OK) {
        ESP_LOGE(TAG, "jpeg_dec_open failed: %d", ret);
        return false;
    }

    ret = jpeg_dec_parse_header(jpeg_dec, &io, &out_info);
    if (ret != JPEG_ERR_OK) {
        ESP_LOGE(TAG, "jpeg_dec_parse_header failed: %d", ret);
        goto fail;
    }

    int outbuf_len = 0;
    ret = jpeg_dec_get_outbuf_len(jpeg_dec, &outbuf_len);
    if (ret != JPEG_ERR_OK || outbuf_len <= 0) {
        ESP_LOGE(TAG, "jpeg_dec_get_outbuf_len failed: %d len=%d", ret, outbuf_len);
        goto fail;
    }

    out_image->rgb_data = jpeg_calloc_align(outbuf_len, 16);
    if (!out_image->rgb_data) {
        ESP_LOGE(TAG, "failed to allocate jpeg output buffer");
        goto fail;
    }

    io.outbuf = out_image->rgb_data;
    ret = jpeg_dec_process(jpeg_dec, &io);
    if (ret != JPEG_ERR_OK) {
        ESP_LOGE(TAG, "jpeg_dec_process failed: %d", ret);
        goto fail;
    }

    out_image->width = out_info.width;
    out_image->height = out_info.height;
    jpeg_dec_close(jpeg_dec);
    return true;

fail:
    jpeg_free_align(out_image->rgb_data);
    out_image->rgb_data = NULL;
    jpeg_dec_close(jpeg_dec);
    return false;
}

void app_main(void)
{
    jpeg_image_t jpeg_image = {0};
    zbar_image_scanner_t *scanner = zbar_image_scanner_create();
    zbar_image_t *image = zbar_image_create();
    uint8_t *gray_data = NULL;

    if (!scanner || !image || !decode_embedded_jpeg(&jpeg_image)) {
        ESP_LOGE(TAG, "failed to prepare zbar scan");
        zbar_image_destroy(image);
        zbar_image_scanner_destroy(scanner);
        return;
    }

    gray_data = malloc(jpeg_image.width * jpeg_image.height);
    if (!gray_data) {
        ESP_LOGE(TAG, "failed to allocate grayscale buffer");
        jpeg_free_align(jpeg_image.rgb_data);
        zbar_image_destroy(image);
        zbar_image_scanner_destroy(scanner);
        return;
    }

    rgb888_to_y800(jpeg_image.rgb_data, gray_data, jpeg_image.width, jpeg_image.height);
    jpeg_free_align(jpeg_image.rgb_data);

    zbar_image_scanner_set_config(scanner, ZBAR_EAN13, ZBAR_CFG_ENABLE, 1);
    zbar_image_scanner_set_config(scanner, ZBAR_CODE128, ZBAR_CFG_ENABLE, 1);
    zbar_image_scanner_set_config(scanner, ZBAR_CODE39, ZBAR_CFG_ENABLE, 1);
    zbar_image_scanner_set_config(scanner, ZBAR_I25, ZBAR_CFG_ENABLE, 1);
    zbar_image_scanner_set_config(scanner, ZBAR_CODABAR, ZBAR_CFG_ENABLE, 1);
    zbar_image_scanner_set_config(scanner, ZBAR_DATABAR, ZBAR_CFG_ENABLE, 1);

    zbar_image_set_format(image, zbar_fourcc('Y', '8', '0', '0'));
    zbar_image_set_size(image, jpeg_image.width, jpeg_image.height);
    zbar_image_set_data(image, gray_data,
                        jpeg_image.width * jpeg_image.height,
                        zbar_image_free_data);

    int64_t t0 = esp_timer_get_time();
    int count = zbar_scan_image(scanner, image);
    int64_t t1 = esp_timer_get_time();
    ESP_LOGI(TAG, "scan finished, image=%ux%u symbol_count=%d time=%lld ms",
             (unsigned)jpeg_image.width, (unsigned)jpeg_image.height, count, (t1 - t0) / 1000);

    for (const zbar_symbol_t *symbol = zbar_image_first_symbol(image);
            symbol;
            symbol = zbar_symbol_next(symbol)) {
        ESP_LOGI(TAG, "decoded %s: %s",
                 zbar_get_symbol_name(zbar_symbol_get_type(symbol)),
                 zbar_symbol_get_data(symbol));
    }

    zbar_image_destroy(image);
    zbar_image_scanner_destroy(scanner);
}
