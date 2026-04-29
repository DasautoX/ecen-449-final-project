/*
 * CMSIS-RTOS v2 demo
 *
 * Two threads share one message queue. The same code runs unchanged on top
 * of Keil RTX5, FreeRTOS, ThreadX or Zephyr, the kernel is selected at
 * link time, not at source time.
 */

#include "cmsis_os2.h"
#include "Driver_USART.h"

extern ARM_DRIVER_USART Driver_USART2;

static osMessageQueueId_t msg_q;

/* ---------- producer thread, blink + push ---------- */
static void blink_thread(void *arg) {
    (void)arg;
    uint32_t count = 0;
    while (1) {
        /* GPIO_Toggle(); */
        osMessageQueuePut(msg_q, &count, 0, 0);
        count++;
        osDelay(500);                           /* 500 ms */
    }
}

/* ---------- consumer thread, drain queue, log ---------- */
static void log_thread(void *arg) {
    (void)arg;
    uint32_t msg;
    char     buf[16];
    while (1) {
        if (osMessageQueueGet(msg_q, &msg, NULL, osWaitForever) == osOK) {
            int n = snprintf(buf, sizeof buf, "tick %lu\r\n",
                             (unsigned long)msg);
            Driver_USART2.Send(buf, n);
        }
    }
}

int main(void) {
    osKernelInitialize();
    msg_q = osMessageQueueNew(8, sizeof(uint32_t), NULL);

    osThreadNew(blink_thread, NULL, NULL);
    osThreadNew(log_thread,   NULL, NULL);

    osKernelStart();                            /* never returns */
    while (1) { }
}
