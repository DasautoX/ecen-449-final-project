# ECEN 449 Final Project, Topic 9: CMSIS

**Common Microcontroller Software Interface Standard**
Texas A&M University at Qatar, Spring 2026.

## Layout

```
presentation/index.html     React + Framer Motion deck (single file, runs in any browser)
code/main.c                 CMSIS-Core + CMSIS-Driver + CMSIS-DSP demo
code/rtos_demo.c            CMSIS-RTOS v2 producer/consumer demo
code/nn_conv_int8.c         CMSIS-NN INT8 convolution + max-pool
```

## Run the slides

Just open `presentation/index.html` in any modern browser, no install needed.
React 18, Framer Motion 11 and the fonts (Space Grotesk, Inter, JetBrains Mono)
are loaded from CDNs.

Navigation: `←` / `→` / `Space` / `PageUp` / `PageDown` / `Home` / `End`.

## Slide outline (30 slides, 15 min)

1.  Title (TAMUQ + course branding)
2.  Outline
3.  The portability problem CMSIS solves
4.  Cortex-M ecosystem table (vendors + cores)
5.  What CMSIS is
6.  Brief history (timeline visual)
7.  The CMSIS layered stack (architecture diagram)
8.  The eleven components (Core, Driver, DSP, NN, RTOS, Pack, SVD, DAP, Zone, Toolbox, View / Stream)
9.  CMSIS-Core overview
10. CMSIS-Core code example
11. CMSIS-Driver, vendor unification (animated 3-into-1 morph)
12. CMSIS-Driver code example (USART)
13. CMSIS-DSP overview
14. CMSIS-DSP code (256-point FFT)
15. CMSIS-NN overview
16. CMSIS-NN code (INT8 convolution)
17. CMSIS-RTOS v2 overview
18. CMSIS-RTOS v2 code
19. CMSIS-Pack
20. SVD, DAP, Zone, Toolbox
21. Anatomy of a CMSIS project (Arm-side vs vendor-side trees)
22. Performance, DSP/NN speedup chart
23. Headline numbers (animated metrics)
24. CMSIS vs vendor HALs (comparison table)
25. Real-world usage
26. Limitations
27. Best practices
28. Future direction
29. Key takeaways
30. References + thank you

## References

See slide 30 of the deck.
