# tiva-led-button-control – LED Blink Rate Controlled by Buttons (TM4C123)

Changes the blink rate of the red LED with the on-board buttons on the TM4C123GH6PM, using direct register access (`GPIO_PORTF_*_R`).

## What it does

- **PF1 (red LED)** blinks periodically (start: 500 ms).
- **SW2 (PF0)** **decreases** the period by 100 ms on each press (minimum 100 ms).
- **SW1 (PF4)** **increases** the period by 100 ms on each press (maximum 500 ms).
- Buttons are edge detected; holding a button counts as a single press.
- PF0 is unlocked with `GPIO_PORTF_LOCK_R`; the buttons use internal pull-ups.

## Files

| File | Description |
|------|-------------|
| `main.c` | GPIO setup and main loop |
| `tm4c123gh6pm_startup_ccs.c` | Startup code and interrupt vector table |
| `tm4c123gh6pm.cmd` | Linker command file |
| `targetConfigs/` | Target / debug connection settings |

## Requirements

- **Board:** Texas Instruments Tiva C LaunchPad (EK-TM4C123GXL, TM4C123GH6PM)
- **IDE:** Code Composer Studio 12.8 (TI ARM compiler 20.2.7.LTS)
- **Library:** TivaWare C Series 2.2.0.295 (`C:\ti\TivaWare_C_Series-2.2.0.295`)

## Build and run

1. Clone the repository: `git clone <repo-url>`
2. In CCS, import the folder with **File → Import → Code Composer Studio → CCS Projects**.
3. If TivaWare is installed somewhere else, update the *Include Options* and *File Search Path* entries in the project properties.
4. Build with **Build** (Ctrl+B), then flash the board with **Debug** (F11).
