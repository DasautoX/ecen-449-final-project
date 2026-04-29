/*
 * CMSIS demo, Cortex-M4 (e.g. STM32F407)
 *
 * Shows three CMSIS layers in one file:
 *   1. CMSIS-Core    : SysTick, NVIC, intrinsics
 *   2. CMSIS-Driver  : vendor-neutral USART
 *   3. CMSIS-DSP     : 256-point FFT
 *
 * Build with any toolchain (GCC / Clang / Keil / IAR), CMSIS handles the
 * compiler abstraction.
 */

#include "stm32f4xx.h"            /* CMSIS-compliant device header   */
#include "Driver_USART.h"         /* CMSIS-Driver, peripheral API    */
#include "arm_math.h"             /* CMSIS-DSP, signal processing    */

/* ---------- 1. CMSIS-Core, system tick ---------- */
volatile uint32_t ticks_ms = 0;

void SysTick_Handler(void) {      /* standard CMSIS handler name */
    ticks_ms++;
}

static void core_init(void) {
    SystemInit();                                  /* CMSIS startup */
    SysTick_Config(SystemCoreClock / 1000);        /* 1 ms tick     */
    NVIC_SetPriorityGrouping(0);
    __enable_irq();
}

/* ---------- 2. CMSIS-Driver, vendor-neutral USART ---------- */
extern ARM_DRIVER_USART Driver_USART2;
static  ARM_DRIVER_USART *uart = &Driver_USART2;

static void uart_event(uint32_t event) {
    (void)event;                                   /* tx/rx complete  */
}

static void uart_open(uint32_t baud) {
    uart->Initialize  (uart_event);
    uart->PowerControl(ARM_POWER_FULL);
    uart->Control(ARM_USART_MODE_ASYNCHRONOUS |
                  ARM_USART_DATA_BITS_8       |
                  ARM_USART_STOP_BITS_1       |
                  ARM_USART_PARITY_NONE,
                  baud);
    uart->Control(ARM_USART_CONTROL_TX, 1);
}

/* ---------- 3. CMSIS-DSP, 256-point real FFT ---------- */
#define FFT_LEN 256
static arm_rfft_fast_instance_f32 fft;
static float32_t fft_out[FFT_LEN];
static float32_t fft_mag[FFT_LEN/2];

static uint32_t dominant_bin(float32_t *samples) {
    arm_rfft_fast_f32(&fft, samples, fft_out, 0);
    arm_cmplx_mag_f32(fft_out, fft_mag, FFT_LEN/2);

    float32_t peak; uint32_t peak_idx;
    arm_max_f32(fft_mag, FFT_LEN/2, &peak, &peak_idx);
    return peak_idx;
}

/* ---------- main ---------- */
int main(void) {
    core_init();
    uart_open(115200);
    arm_rfft_fast_init_f32(&fft, FFT_LEN);

    static float32_t window[FFT_LEN];

    while (1) {
        /* fill window with samples (e.g. ADC + DMA) */
        uint32_t bin = dominant_bin(window);
        (void)bin;

        __DSB();
        __WFI();                  /* sleep until next interrupt */
    }
}
