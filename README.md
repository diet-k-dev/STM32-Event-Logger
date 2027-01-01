STM32 Embedded Event Logger

A bare-metal embedded C project developed on the STM32 NUCLEO-G474RE development board.
This project demonstrates a modular event logging system that captures events, assign 
sequential IDs and millisecond timestamps, stores event records in RAM, and retrieves
event information through a UART serial interface.

Features
* Direct-register programming using CMSIS device headers (without STM32 HAL).
* GPIO configuration and EXTI interrupt handling
* Button debouncing
* SysTick-based millisecond timekeeping
* Event identification, validation and timestamping
* Fixed-capacity RAM event buffer (10 records)
* UART communication through LPUART1
* Serial commands for event retrieval and event count
* Command input overflow handling
* Event buffer reset upon system restart

Hardware
* STM32 NUCLEO-G474RE development board
* Onboard USER button (PC13)
* Onboard green LED (PA5)
* ST-LINK Virtual COM Port

The onboard USER button serves as the current demonstration input. Each debounced 
button press simulates an ON/OFF state transition. The event logger itself remains 
independent of this specific input and application.

Event Logging and UART Commands
Each event record contains:
* Event ID
* Event Type
* Timestamp in milliseconds

The UART console supports the following commands:
GET_COUNT           Displays the total number of recorded events
GET_EVENTS          Displays the recorded event IDs, types and timestamps.

The event buffer stores up to 10 records. Additional events are rejected when full. 
All records are held in RAM and cleared upon reset.

Development Environment
* Windows 11
* Visual Studio Code
* Arm GNU Toolchain
* STM32CubeProgrammer
* Git

Project Structure
Core/Inc            Module header files
Core/Src            Application and peripheral implementation
Drivers/CMSIS       CMSIS core headers
Drivers/STM32G4     STM32G4 device headers
Startup             Startup assembly and vector table
System              System initialization
Linker              Linker script

Project Status
Core firmware implementation and initial hardware functional testing completed on 
the STM32 NUCLEO-G474RE

Future Improvements
* Support additional event input sources and event types.
* Expand event logging capabilities
* Explore STM32 HAL-based peripheral implementations for comparison.




