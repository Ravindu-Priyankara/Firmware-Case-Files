# Reproduce

1. Fetch the pinned upstream repositories:
```sh
make deps
```

2. Model `FreeRTOS_CreateSocketSet()` returning `NULL` on allocation failure in `mongoose/mongoose.c`:

```c
mgr->ss = NULL; /* models FreeRTOS_CreateSocketSet() OOM failure */

```

3. Compile the firmware image:
```sh
make -j$(sysctl -n hw.ncpu)

```

## Build Notes

- **FreeRTOS-Plus-TCP `sa_family` vs. `sin_family`:** Depending on your FreeRTOS-Plus-TCP headers and build flags, compiling `mongoose.c` may fail with `'struct freertos_sockaddr' has no member named 'sa_family'; did you mean 'sin_family'?` (seen in `cesanta/mongoose` PR #3821, which maintainers closed without merging). If your build hits this, check your FreeRTOS-Plus-TCP version/macros or adjust `usa.sa.sa_family` -> `usa.sin.sin_family` locally in your repro tree.