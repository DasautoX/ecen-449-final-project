# CMSIS — Voice-over Script

**ECEN 449 · Spring 2026 · Topic 09 · 6-minute presentation**

Two speakers. **Speaker A** narrates slides 1–7, **Speaker B** narrates slides 8–12.
Words per minute target ≈ 150. Read at a measured pace; pause on slide changes.

Total runtime: **5:55 – 6:00**.

---

## Speaker A — slides 1 to 7  (≈ 3:30)

### Slide 1 · Title  *(0:00 – 0:20)*

> Hello, and welcome. I'm *[name]*, and with me is *[name]*. We're presenting
> the **Common Microcontroller Software Interface Standard**, better known
> as **CMSIS**, for our ECEN 449 final project at Texas A&M University at Qatar.

### Slide 2 · Why & What  *(0:20 – 1:00)*

> Before CMSIS, every Cortex-M chip felt like its own platform. Each silicon
> vendor shipped its own startup code, its own register names, its own
> interrupt conventions. Switching from an STM32 to an NXP part meant
> rewriting half your firmware.
>
> Arm answered that pain in 2008 with **CMSIS** — an open, BSD-licensed
> software standard that every Cortex-M vendor implements against. Today
> ST, NXP, Nordic, Microchip, Renesas, even Raspberry Pi all comply.
> One firmware, one compiler convention, every chip.

### Slide 3 · The CMSIS layered stack  *(1:00 – 1:30)*

> CMSIS works because it's **layered**. At the bottom you have the silicon
> itself, then the vendor implementation. CMSIS-Core sits on top of that,
> giving you a uniform way to talk to NVIC, SysTick, the MPU, and intrinsics.
> Above that is CMSIS-Driver — vendor-neutral peripheral APIs.
> Then the high-level libraries, DSP, NN, and RTOS.
> And finally, **your application** — which stays portable as long as
> everything below it speaks CMSIS.

### Slide 4 · The eleven components  *(1:30 – 2:00)*

> CMSIS isn't one library, it's a **family of eleven components**.
> Core handles processor access. Driver covers peripherals. DSP and NN
> are hand-tuned signal-processing and neural-network kernels.
> RTOS v2 is a thread API. Pack is a software-distribution format.
> SVD describes registers for debuggers. DAP defines a debug-probe
> standard. Zone partitions TrustZone. Toolbox is the open-source
> command-line build system. View and Stream handle event recording.
> Each one solves a separate problem, and you pull in only what you need.

### Slide 5 · CMSIS-Core in code  *(2:00 – 2:30)*

> Here's CMSIS-Core in practice. We include `stm32f4xx.h` — that header
> is CMSIS-compliant, so it gives us `SystemInit`, `SystemCoreClock`,
> and the standard interrupt enums.
>
> One call to `SysTick_Config` sets up a one-millisecond tick.
> `NVIC_SetPriority` and `NVIC_EnableIRQ` are the same on every Cortex-M.
> The intrinsics — `__DSB`, `__WFI`, `__enable_irq` — work identically
> on GCC, Clang, Keil, and IAR. None of this would be portable
> without CMSIS.

### Slide 6 · CMSIS-Driver  *(2:30 – 3:00)*

> CMSIS-Driver tackles the **peripheral problem**. Each vendor has its
> own UART API — STM32's `HAL_UART_Transmit`, NXP's `USART_Transmit`,
> Nordic's `nrfx_uarte_tx`. Three different APIs for the same thing.
>
> CMSIS-Driver replaces all three with one function table — `Driver_USART`,
> with `Initialize`, `PowerControl`, `Control`, and `Send`. The vendor writes
> the implementation. **Your code never names the chip.** Switching MCUs
> becomes a header swap, not a rewrite.

### Slide 7 · CMSIS-DSP  *(3:00 – 3:30)*

> Then there's **CMSIS-DSP**, sixty-plus signal-processing kernels,
> hand-tuned with SIMD on Cortex-M4 and above.
>
> Look at how compact this is — a complete 256-point real FFT in eight
> lines. `arm_rfft_fast_init_f32` builds the twiddle tables.
> `arm_rfft_fast_f32` runs the transform. `arm_cmplx_mag_f32` gives you
> magnitudes. `arm_max_f32` finds the dominant frequency bin.
>
> No hand-written math, no inline assembly. And as we'll see next —
> these aren't just convenient, they're **dramatically faster** than
> rolling your own.

> *(Speaker A hands off here.)*

---

## Speaker B — slides 8 to 12  (≈ 2:30)

### Slide 8 · Performance — DSP and NN  *(3:30 – 4:10)*

> Thanks. Let's look at **how much** CMSIS-DSP and CMSIS-NN actually buy us.
>
> These bars compare plain-C reference implementations against the
> CMSIS versions, on a Cortex-M4 at 168 megahertz. A 256-point FFT goes
> from about thirteen-thousand cycles down to four-thousand —
> roughly a **3.3 times speed-up**. A 128-tap FIR filter is over **5×** faster.
> CMSIS-NN's INT8 convolution clocks in at almost **5×**, and the dense
> layer at nearly **5×** as well.
>
> On Cortex-M55 and M85 with Helium MVE, those numbers grow even further.
> This is why TFLite Micro and ST's X-CUBE-AI both target CMSIS-NN
> as their backend.

### Slide 9 · CMSIS-RTOS v2  *(4:10 – 4:50)*

> CMSIS also unifies real-time operating systems. **CMSIS-RTOS v2**
> is a thin API — threads, mutexes, semaphores, message queues, timers —
> that maps onto Keil's RTX5, FreeRTOS, ThreadX, or Zephyr.
>
> The code on the left works the same on all four kernels. You initialize
> the kernel, create your threads, and call `osKernelStart`.
> The choice of RTOS is made at **link time**, not at source time.
> Try a different scheduler? Re-link, don't re-write.

### Slide 10 · CMSIS vs. vendor HALs  *(4:50 – 5:20)*

> A common question is, **why not just use the vendor HAL?**
> STM32 HAL, NXP MCUXpresso, Nordic nrfx — they all exist.
>
> The answer is **scope**. Vendor HALs target one family. CMSIS targets
> all of them. In fact every vendor HAL is built **on top of**
> CMSIS-Core; you can't escape it. The closer you stay to the
> CMSIS layer, the easier it is to switch silicon when requirements change.
> CMSIS is the common denominator that makes the Cortex-M ecosystem cohere.

### Slide 11 · Key takeaways  *(5:20 – 5:45)*

> To summarize.
> CMSIS is Arm's open, BSD-licensed foundation for every Cortex-M project.
> It's a **family** of eleven components, not a single library.
> Core unifies the processor; Driver unifies peripherals.
> DSP and NN deliver three to six times speed-up over plain C.
> RTOS v2 lets one threading codebase run on four different kernels.
> And the bigger picture — **stay close to CMSIS, and changing MCUs costs
> a header swap, not a project rewrite.**

### Slide 12 · References & thank you  *(5:45 – 6:00)*

> Our references are listed on screen — the official CMSIS documentation,
> the CMSIS-DSP and CMSIS-NN repositories on GitHub, the CMSIS-Pack
> specification, and Joseph Yiu's textbook on Cortex-M processors.
>
> Thank you for watching. We're happy to take any questions.

---

## Pacing notes

| Section          | Slides | Speaker | Target |
|------------------|--------|---------|--------|
| Intro & context  | 1–4    | A       | 2:00   |
| Core + Driver + DSP | 5–7 | A       | 1:30   |
| Performance + RTOS | 8–9  | B       | 1:20   |
| Comparison + close | 10–12| B       | 1:10   |
| **Total**        | 12     |         | **6:00** |

- Allow ~1 second of silence on every slide change for the animation to land.
- Keep delivery conversational. Don't read; **explain**.
- Practice once with a stopwatch before recording — most teams come in 20–30 seconds long on the first take.
