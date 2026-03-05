# ModusToolbox&trade; Power Suite TP-PFC Interleaved Converter Reference Code Example

This code example demonstrates how to use the ModusToolbox&trade; Power Suite PFC Library to build the TP-PFC interleaved power converter.

[View this README on GitHub.](https://github.com/Infineon/mtb-example-pwrlib-pfc)

## Requirements

- [ModusToolbox&trade;](https://www.infineon.com/modustoolbox)
- Programming language: C
- Associated parts: [PSOC&trade; Control series](https://www.infineon.com/products/microcontroller/32-bit-psoc-arm-cortex/32-bit-psoc-control-arm-cortex-m33-mcu/psoc-control-c3-main-line)


## Supported toolchains (make variable 'TOOLCHAIN')

See RELEASE.md


## Supported kits (make variable 'TARGET')

- [PSOC&trade; Control C3M5 Digital Power Control Card](https://www.infineon.com/evaluation-board/KIT-PSC3M5-CC1) (`KIT-PSC3M5-CC1`) + [Low-voltage interleaved totem-pole PFC expansion board](https://www.infineon.com/evaluation-board/KIT-PSC3-PFC1) (`KIT_PSC3_PFC1`)


## Hardware setup

This example uses the board's default configuration. See the kit user guide to ensure that the board is configured correctly.


## Software setup

See the [ModusToolbox&trade; tools package installation guide](https://www.infineon.com/ModusToolboxInstallguide) for information about installing and configuring the tools package.

This example requires no additional software or tools.


## Operation

1. Connect the board to your PC using the provided USB cable through the on-board JLink USB connector
2. Select the application project in the Project Explorer
3. In the **Quick Panel**, scroll down, and click <b>\<Application Name> Program</b>
4. After programming, the application starts automatically

### Monitor/control using Power Suite GUI

* Connect either the USB0010 or USB008 device to the PC using USB cable, and to the Control Card using 3 wires (GND, CLK, and SDA)
* Launch the Power Suite GUI (...ModusToolbox/packs/ModusToolbox-Power-Suite-Early-Access-Pack/tools/power-suite-gui/Power Suite GUI.exe)
* Click the 'PMB' button at the top, it will show PMBus commands
* VOUT_COMMAND write e.g. 37 (slightly different from the initial/default voltage)
* ON_OFF_CONFIG write 0x9 and observe the app switched to PMBus control: there are 37V at PFC output (the VOUT_COMMAND value)

<b>Note:</b> Double-click the ‘Live Read’ checkbox at the bottom to refresh the Vout/Iout values
* To on/off the PFC operation write OPERATION 0x80/0x00 correspondingly

<b>Note:</b> OPERATION=0x00 (off) will work with any ON_OFF_CONFIG value, but OPERATION=0x80 (on) will work only with ON_OFF_CONFIG=0x9 (PMBus control)
* ON_OFF_CONFIG write 0x1 and observe the app switched to internal control: there is initial/default voltage at PFC output


## Debugging

You can debug the example to step through the code.

<b>Note:</b> the PFC control loops cannot be step-by-step debugged on the fly with active live power conversion - this is a real-time process.

Use the <b>\<Application Name> Debug (JLink)</b> configuration in the **Quick Panel**. For details, see the "Program and debug" section in the [Eclipse IDE for ModusToolbox&trade; user guide](https://www.infineon.com/MTBEclipseIDEUserGuide).


## Related resources

Resources  | Links
-----------|----------------------------------
Code examples  | [Using ModusToolbox&trade;](https://github.com/Infineon/Code-Examples-for-ModusToolbox-Software) on GitHub
Device documentation | [PSOC&trade; Control datasheet](https://www.infineon.com/assets/row/public/documents/30/49/infineon-psoc-control-c3-mainline-psc3p5xd-psc3m5xd-datasheet-datasheet-en.pdf)
Development kits | Select your kits from the [Evaluation board finder](https://www.infineon.com/cms/en/design-support/finder-selection-tools/product-finder/evaluation-board)
Libraries on GitHub  | [mtb-pwrlib-pfc](https://github.com/Infineon/mtb-pwrlib-pfc) – Power Suite PFC Library <br> [mtb-pdl-cat1](https://github.com/Infineon/mtb-pdl-cat1) – Peripheral Driver Library (PDL) <br> [mtb-hal-psc3](https://github.com/Infineon/mtb-hal-psc3) – Hardware Abstraction Layer (HAL) library <br> [retarget-io](https://github.com/Infineon/retarget-io) – Utility library to retarget STDIO messages to a UART port <br> [mtb-pmbus](https://github.com/Infineon/mtb-pmbus) - PMBus middleware <br> [emeeprom](https://github.com/Infineon/emeeprom) - Emulated EEPROM library
Tools  | [ModusToolbox&trade;](https://www.infineon.com/modustoolbox) – ModusToolbox&trade; software is a collection of easy-to-use libraries and tools enabling rapid development with Infineon MCUs for applications ranging from wireless and cloud-connected systems, edge AI/ML, embedded sense and control, to wired USB connectivity using PSOC&trade; Industrial/IoT MCUs, AIROC&trade; Wi-Fi and Bluetooth&reg; connectivity devices, XMC&trade; Industrial MCUs, and EZ-USB&trade;/EZ-PD&trade; wired connectivity controllers. ModusToolbox&trade; incorporates a comprehensive set of BSPs, HAL, libraries, configuration tools, and provides support for industry-standard IDEs to fast-track your embedded application development<br>


## Other resources

Infineon provides a wealth of data at [www.infineon.com](https://www.infineon.com) to help you select the right device, and quickly and effectively integrate it into your design.


## Document history

Document title: *ModusToolbox&trade; Power Suite TP-PFC Interleaved Converter Code Example*

 Version | Description of change
 ------- | ---------------------
 1.0.0   | Pre-production version of reference code example
<br>


All referenced product or service names and trademarks are the property of their respective owners.

The Bluetooth&reg; word mark and logos are registered trademarks owned by Bluetooth SIG, Inc., and any use of such marks by Infineon is under license.

PSOC&trade;, formerly known as PSoC&trade;, is a trademark of Infineon Technologies. Any references to PSoC&trade; in this document or others shall be deemed to refer to PSOC&trade;.

---------------------------------------------------------

© 2026, Infineon Technologies AG, or an affiliate of Infineon Technologies AG.
