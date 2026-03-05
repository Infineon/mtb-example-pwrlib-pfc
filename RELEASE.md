# ModusToolbox&trade; Power Suite TP-PFC Interleaved Converter Reference Code Example 1.0.0 Release Notes

For a complete description refer to the [README.md](./README.md) and the [PFC Application Reference Guide](https://infineon.github.io/mtb-example-pwrlib-pfc/html/index.html)

## What's Included?

This is a pre-production preliminary asset release.
The documentation is not mature and comprehensive.
This is not recommended for production use, this is for demonstrational purposes only.

To view the full list of changes, refer to [Changelog section](https://infineon.github.io/mtb-example-pwrlib-pfc/html/index.html#section_pwrlib_changelog).

## Defect Fixes

Initial release

## Known Issues and Limitations

- The default Device Configurator resources configuration has two information messages related to the configuration of pins 7.0 and 7.1.
  The KIT_PSC3_PFC1 does not have pull-up resistors on the mikroBUS I2C that is being used for the PMBus connection; therefore, the MCU's pull-ups are used.
  
- This RCE is tuned to work with 24Vrms transformer. To work with other AC sources the controller might need to be additionally tuned.

- This RCE is tuned to work with ACC control mode. To work with RFC control mode the controller might need to be additionally tuned.

## Supported Software and Tools

This version of the PFC Power Conversion Library was validated for the compatibility with the following Software and Tools:

| Software and Tools                                      | Version |
| :---                                                    | :----:  |
| ModusToolbox Software Environment                       | 3.7.0   |
| mtb-pwrlib-pfc                                          | 1.0.0   |
| mtb-pdl-cat1                                            | 3.18.0  |
| mtb-hal-psc3                                            | 1.1.1   |
| mtb-pmbus                                               | 1.0.0   |
| emeeprom                                                | 2.60.0  |
| retarget-io                                             | 1.8.1   |
| GCC Compiler                                            | 14.2.1  |

## More information

For more information, refer to the following documents:

* [TP-PFC Interleaved Converter README.md](./README.md)
* [TP-PFC Interleaved Converter Reference Manual](https://infineon.github.io/mtb-example-pwrlib-pfc/html/index.html)
* [ModusToolbox Software Environment, Quick Start Guide, Documentation, and Videos](https://www.infineon.com/cms/en/design-support/tools/sdk/modustoolbox-software/)
* [ModusToolbox Device Configurator Tool Guide](https://www.infineon.com/dgdl/Infineon-ModusToolbox_Device_Configurator_Guide_4-UserManual-v01_00-EN.pdf?fileId=8ac78c8c7d718a49017d99ab297631cb)
* [Infineon](http://www.infineon.com)

---
© 2026, Infineon Technologies AG, or an affiliate of Infineon Technologies AG.
