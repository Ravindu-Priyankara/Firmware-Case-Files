# Firmware-Case-Files

Bare-metal, RTOS, and embedded firmware investigations with reproducible builds and Renode/QEMU/GDB traces.

## Cases

| Case | Target / Stack | Summary |
| :--- | :--- | :--- |
| [01-mongoose-freertos-socketset-null](./01-mongoose-freertos-socketset-null) | STM32F4 / FreeRTOS-Plus-TCP / Mongoose | Tracing unchecked `FreeRTOS_CreateSocketSet()` NULL return into `xEventGroupSetBits()` and scheduler list operations with `configASSERT` disabled. |