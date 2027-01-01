# Build and Flash Instructions

## 1. Requirements

- Visual Studio Code
- Arm GNU Toolchain
- STM32CubeProgrammer
- STM32 NUCLEO-G474RE development board

Ensure the Arm GNU Toolchain `bin` directory is added to the system PATH.

Verify installation using PowerShell:

```powershell
arm-none-eabi-gcc --version
arm-none-eabi-objcopy --version
```

## 2. Clone the Repository

git clone [repository-url]
cd STM32-Event-Logger

## 3. Build the Firmware

Create the `Build` directory if it does not exist.

### Compile source files

Each C source file is compiled separately into an object file.

Example for `main.c`:

arm-none-eabi-gcc `
    -mcpu=cortex-m4 `
    -mthumb `
    -DSTM32G474xx `
    -IDrivers/CMSIS/Include `
    -IDrivers/STM32G4/Include `
    -ICore/Inc `
    -c .\Core\Src\main.c `
    -o .\Build\main.o

Repeat the compilation process for the remaining C source files:

- `system_stm32g4xx.c`
- `runtime_hooks.c`
- `systick.c`
- `button.c`
- `event_logger.c`
- `lpuart.c`
- `led.c`
- `event_console.c`

The startup assembly file must also be assembled into an object file.

### Link object files

After compiling and assembling all required files, link them into the firmware ELF:

arm-none-eabi-gcc `
    -mcpu=cortex-m4 `
    -mthumb `
    -nostartfiles `
    -T .\Linker\STM32G474RE.ld `
    "-Wl,-Map=Build/STM32-Event-Logger.map" `
    .\Build\startup.o `
    .\Build\system.o `
    .\Build\main.o `
    .\Build\runtime_hooks.o `
    .\Build\systick.o `
    .\Build\button.o `
    .\Build\event_logger.o `
    .\Build\lpuart.o `
    .\Build\led.o `
    .\Build\event_console.o `
    -o .\Build\STM32-Event-Logger.elf

### Generate HEX firmware image

Convert the ELF file into Intel HEX format:

arm-none-eabi-objcopy -O ihex `
    .\Build\STM32-Event-Logger.elf `
    .\Build\STM32-Event-Logger.hex

## 4. Flash the Firmware

1. Connect the STM32 NUCLEO-G474RE board through USB.
2. Open STM32CubeProgrammer.
3. Connect through ST-LINK.
4. Select `Build/STM32-Event-Logger.hex`.
5. Program the device.
6. Verify the programming operation.
7. Run or reset the board.

## 5. UART Serial Monitor

Configure your serial monitor as follows:

| Setting | Value |
|---|---|
| Port | ST-LINK Virtual COM Port |
| Baud rate | 115200 |
| Data bits | 8 |
| Parity | None |
| Stop bits | 1 |
| Flow control | None |
| Line ending | New Line (`\n`) |

## 6. Available Commands

| Command | Description |
|---|---|
| `GET_COUNT` | Displays the total number of recorded events. |
| `GET_EVENTS` | Displays recorded event IDs, types, and timestamps. |

## 7. Notes

- Event records are stored in RAM.
- The event buffer holds up to 10 records.
- Additional events are rejected when the buffer is full.
- Resetting the board clears the event history.
- The onboard USER button is the current demonstration input.
