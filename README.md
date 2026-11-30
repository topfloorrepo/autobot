# Autobot

Obstacle-avoidance rover firmware for the STM32 NUCLEO-L476RG. The rover uses an HC-SR04 ultrasonic sensor on a scanning servo and two geared DC motors driven by a TB6612FNG.

## Build and run

1. In STM32CubeIDE, import this directory with **File → Import → General → Existing Projects into Workspace**.
2. Select the Release configuration and build the project. The build produces `Release/autobot.elf`.
3. Program the Nucleo through ST-LINK. Press the blue user button to start the three-second countdown.
4. Open the ST-LINK virtual serial port at 115200 baud, 8N1, to see the movement commands and stop reasons.

The [firmware guide](Autobot%20Firmware%20Guide.docx) covers the pinout, timer configuration, driving sequence, and source files.
