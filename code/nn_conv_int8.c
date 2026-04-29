/*
 * CMSIS-NN INT8 convolution + max-pool example
 *
 * Single 3x3 conv layer over a 16x16x3 input, followed by 2x2 max-pool.
 * Hand-tuned with CMSIS-NN, gets ~4-6x speedup over plain C on Cortex-M4
 * and ~10x on Cortex-M55 with Helium.
 */

#include "arm_nnfunctions.h"

/* ---------- buffers (typically built by an offline quantizer) ---------- */
#define IN_H   16
#define IN_W   16
#define IN_C    3
#define OUT_C   8
#define K       3
#define POOL    2

static int8_t  in_data  [IN_H * IN_W * IN_C];
static int8_t  fil_data [OUT_C * K * K * IN_C];
static int32_t bias     [OUT_C];
static int32_t mult     [OUT_C];
static int32_t shift    [OUT_C];
static int8_t  out_data [IN_H * IN_W * OUT_C];
static int8_t  pooled   [(IN_H/POOL) * (IN_W/POOL) * OUT_C];
static int8_t  scratch  [4096];

void run_conv_layer(void)
{
    cmsis_nn_context ctx = { scratch, sizeof scratch };

    cmsis_nn_conv_params conv_params = {
        .input_offset  = -128,
        .output_offset =   12,
        .stride        = { 1, 1 },
        .padding       = { 1, 1 },
        .dilation      = { 1, 1 },
        .activation    = { -128, 127 },
    };
    cmsis_nn_per_channel_quant_params quant = { mult, shift };

    cmsis_nn_dims in_dims  = { 1, IN_H, IN_W, IN_C };
    cmsis_nn_dims fil_dims = { OUT_C, K, K, IN_C };
    cmsis_nn_dims bia_dims = { 1, 1, 1, OUT_C };
    cmsis_nn_dims out_dims = { 1, IN_H, IN_W, OUT_C };

    arm_convolve_s8(&ctx, &conv_params, &quant,
                    &in_dims,  in_data,
                    &fil_dims, fil_data,
                    &bia_dims, bias,
                    &out_dims, out_data);

    /* 2x2 max-pool */
    cmsis_nn_pool_params pool_params = {
        .stride     = { POOL, POOL },
        .padding    = { 0, 0 },
        .activation = { -128, 127 },
    };
    cmsis_nn_dims pool_dims = { 1, POOL, POOL, 1 };
    cmsis_nn_dims pooled_dims = { 1, IN_H/POOL, IN_W/POOL, OUT_C };

    arm_max_pool_s8(&ctx, &pool_params,
                    &out_dims,    out_data,
                    &pool_dims,
                    &pooled_dims, pooled);
}
