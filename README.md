# Teensy 4.1 Baremetal Example

Minimal bare-metal example for the **Teensy 4.1** (NXP i.MX RT1062).  
Demonstrates basic setup without Arduino or other frameworks.

## Features

- Cortex-M7 startup and vector table
- Minimal `ResetHandler` example
- Simple GPIO/peripheral initialization (customizable)

## Requirements

- ARM GCC Toolchain (`arm-none-eabi-gcc`)
- Teensy Loader CLI (optional, for flashing)
- Teensy 4.1 board

## Build

```bash
make
```

The output ELF and BIN files will be in the `build/` directory.

## Flashing

```bash
teensy_loader_cli --mcu=IMXRT1062 build/your_project.bin
```

Replace `your_project.bin` with your build output.

## Notes

- Uses direct register access — no HAL/SDK required
- Modify `startup.s` and `main.c` for your application logic

## Credits

- [ARM GCC Toolchain](https://developer.arm.com/Tools%20and%20Software/GNU%20Toolchain)
- [Teensy 4.1](https://www.pjrc.com/store/teensy41.html)
- [Teensy Loader CLI](https://www.pjrc.com/teensy/loader_cli.html)
- [Teensy Core Library by Paul Stoffregen](https://github.com/PaulStoffregen/cores)