<!-- Please do not change this logo with link -->

<a target="_blank" href="https://www.microchip.com/" id="top-of-page">
   <picture>
      <source media="(prefers-color-scheme: light)" srcset="images/mchp_logo_light.png" width="350">
      <source media="(prefers-color-scheme: dark)" srcset="images/mchp_logo_dark.png" width="350">
      <img alt="Microchip Technologies Inc." src="https://www.microchip.com/content/experience-fragments/mchp/en_us/site/header/master/_jcr_content/root/responsivegrid/header/logo.coreimg.100.300.png/1605828081463/microchip.png">
   </picture>
</a>

# Getting Started With the AVR32LA32 Microcontroller Using the Curiosity Nano Board and MCC Melody 

The AVR32LA32 Getting Started code example demonstrates the use of fundamental microcontroller peripherals, including GPIO, timer interrupts, external interrupt handling, and UART-based serial communication. This demonstration runs on the AVR32LA32 Curiosity Nano board and uses the on-board mechanical switch to dynamically alternate the LED blink rate between two predefined intervals: 2 seconds (default) and 400 milliseconds.

The example highlights real-time user input handling using external GPIO interrupts, timer reconfiguration during runtime and visual feedback through both the on-board LED and MPLAB® Data Visualizer terminal.

**Note:** This code example is developed using both MPLAB tools for Visual Studio Code® (VS Code®) and MPLAB® X IDE.

## Related Documentation

- [AVR32LA32 Product Page](https://www.microchip.com/en-us/product/avr32la32?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_AVR-LA&utm_content=avr32la32-cnano-getting-started-vscode-mcc-github&utm_bu=MCU08)
- [AVR32LA32 Data Sheet](https://ww1.microchip.com/downloads/aemDocuments/documents/MCU08/ProductDocuments/DataSheets/AVR32LA14-20-28-32-DataSheet-DS40002684.pdf)
- [AVR32LA32 Examples on Microchip MPLAB Discover](https://mplab-discover.microchip.com/v2?dsl=avr32la32)
- [AVR32LA32 Curiosity Nano User Guide](https://ww1.microchip.com/downloads/aemDocuments/documents/MCU08/ProductDocuments/UserGuides/AVR32LA32-CNANO-UserGuide-DS50004120.pdf)
- [Getting Started With the AVR®LA Family](https://ww1.microchip.com/downloads/aemDocuments/documents/MCU08/ApplicationNotes/ApplicationNotes/GettingStarted-AVR-LA-Family-DS.pdf)

## Software Used

- [MPLAB® Tools for Microsoft® Visual Studio Code (VS Code)](https://www.microchip.com/en-us/tools-resources/develop/mplab-tools-vs-code?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_AVR-LA&utm_content=avr32la32-cnano-getting-started-vscode-mcc-github&utm_bu=MCU08) v1.2.5 or newer       
- [MPLAB® X IDE](https://www.microchip.com/en-us/tools-resources/develop/mplab-x-ide?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_AVR-LA&utm_content=avr32la32-cnano-getting-started-vscode-mcc-github&utm_bu=MCU08) v6.30.0 or newer
- [MPLAB® XC8](https://www.microchip.com/en-us/tools-resources/develop/mplab-xc-compilers?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_AVR-LA&utm_content=avr32la32-cnano-getting-started-vscode-mcc-github&utm_bu=MCU08) v3.10.0 or newer
- [MPLAB® Code Configurator (MCC)](https://www.microchip.com/en-us/tools-resources/configure/mplab-code-configurator?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_AVR-LA&utm_content=avr32la32-cnano-getting-started-vscode-mcc-github&utm_bu=MCU08) v5.7.0 or newer 
- [MPLAB® Data Visualizer](https://www.microchip.com/en-us/tools-resources/debug/mplab-data-visualizer?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_AVR-LA&utm_content=avr32la32-cnano-getting-started-vscode-mcc-github&utm_bu=MCU08)
- MCC Melody UART Driver v1.10.3
- MCC Melody UART PLIB v1.0.0
- MCC Melody TCB0 PLIB v1.0.2

## Hardware Used

- [AVR32LA32 Curiosity Nano Evaluation Kit ](https://www.microchip.com/en-us/development-tool/ev24d63a?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_AVR-LA&utm_content=avr32la32-cnano-getting-started-vscode-mcc-github&utm_bu=MCU08)

## Block Diagram

<p align="left">
  <img width=800 height=auto src="images/BlockDiagram.png">
  <br><strong>Figure 1.</strong> Block Diagram<br><br>
</p>

## Overview

This code example enables users to change the LED blink interval between **2 seconds (default)** and **400 milliseconds** at runtime using the on-board mechanical switch. The selected LED blink interval is displayed on the Data Visualizer terminal using a Universal Asynchronous Receiver and Transmitter (UART) communication interface. 

<p align="left">
  <img width=800 height=500 src="images/Program_Demonstration.gif">
  <br><strong>Figure 2.</strong> Program Demonstration<br><br>
</p>

**Note:** Refer to the _Getting Started With VS Code®_ and _Getting Started With MPLAB® X IDE_ sections of the _Getting Started With the AVR® LA Family_ application note for step-by-step instructions on how to generate the project using the MPLAB Tools for VS Code and MPLAB X IDEs, respectively.  

## Operation
<ol>
<li> At start-up, the timer (TCB0) is configured to generate an interrupt every 1 second. Each timer interrupt toggles the LED state, resulting in:
<ul>
<li> ON time: 1 second </li>
<li> OFF time: 1 second </li>
<li> Total blink interval: 2 seconds </li>
<li> The default LED blink interval (2 seconds) is printed on the Data Visualizer terminal </li> 
</ul>
</li>
<li> Switch interaction
<ul>
<li> Pressing the on-board mechanical switch generates a GPIO falling-edge interrupt</li>
<li> Upon detecting this event, the application evaluates the current timer compare value</li>
<li> Based on the active timer period:
<ul>
<li> If the current period corresponds to 1s, the timer is reconfigured to a 200 ms period </li>
<li> If the current period corresponds to 200 ms, the timer is reconfigured to a 1s period</li>
</ul>
<li> The timer operation resumes with the updated compare value</li>
<li> This produces equal ON and OFF times corresponding to the selected timer period:
<ul>
<li> 1s ON/1s OFF → 2s total interval </li>
<li> 200 ms ON/200 ms OFF → 400 ms total interval </li>
</ul>
</ul>
</li>
<li> Resulting behavior 
<ul>
<li> The LED continues toggling at the newly-selected rate </li>
<li> The updated blink interval is displayed on the terminal via UART after every switch press </li>
</ul><br>
<p align="left">
<img width="500" height="600" src="images/Flowchart.jpg">
<br><strong>Figure 3.</strong> Flow Diagram<br><br>
</p>
</li>
</ol>


## Running the Example Project

Use the following steps to run the code example and interact with the device.
<ol>
<li><strong>Powering the Board</strong>
<ul>
<li> Connect the AVR32LA32 Curiosity Nano to your PC using a USB Type-C® cable</li>
</ul>
</li>
<li><strong>Opening the Data Visualizer Terminal</strong>
<ul>
<li> Refer to <a href = "https://github.com/microchip-pic-avr-examples/avr32la32-cnano-getting-started-vscode-mcc#Using-MPLAB-Data-Visualizer"> Using MPLAB® Data Visualizer</a> section for details on using the MPLAB Data Visualizer</li>
</ul>
<li>Interacting with the program, after programming the device
<ul>
<li> The on-board LED blinks with a 2s interval by default </li>
<li> The default blink interval is displayed on the Data Visualizer terminal<br><br>
<p align="left">
<img width="auto" height="auto" src="images/Default_Message.png">
<br><strong>Figure 4.</strong> Default Terminal Message<br><br>
</p></li>
<li> Press the on-board mechanical switch to alternate the blink interval: 
<ul>First press: Changes from 2s to 400 ms</ul>
<ul> Next press: Changes from 400 ms back to 2s </ul></li>   
<li> For each switch press event, the LED blink interval toggles and the currently selected blink interval is displayed on the Data Visualizer terminal<br><br>
<p align="left">
<img width="auto" height="auto" src="images/Terminal_Output.png">
<br><strong>Figure 5.</strong> Terminal Output<br><br>
</p>
</li>
</ul>
</li>
</ol>

## Using MPLAB® Data Visualizer

<ol>
<li> Launch MPLAB Data Visualizer. <br>
<ul>
<li> In the MPLAB® X IDE, click the icon shown in the below image to launch MPLAB® Data Visualizer. <br><br>
<p align="left">
  <img width=750 height=auto src="images/DV_Icon.png">
  <br><strong>Figure 6.</strong> Launching MPLAB® Data Visualizer in MPLAB® X IDE<br><br>
</p>
</li>
<li>  In the Microsoft® Visual Studio Code (VS Code) command palette, type `>MPLAB: Data Visualizer` to launch MPLAB® Data Visualizer.<br><br>
<p align="left">
  <img width=auto height=auto src="images/VSCODE_DV_Launch.png">
  <br><strong>Figure 7.</strong> Launching MPLAB® Data Visualizer in MPLAB® X IDE<br><br>
</p>
</li>
</ul>
<li> Select the COM port corresponding to the Curiosity Nano in the drop-down menu of the Source field in the terminal window.<br><br>
<p align="left">
  <img width=800 height=auto src="images/DV_ComPort_Select.png">
  <br><strong>Figure 8.</strong> Selecting the Input Source for the Terminal<br><br>
</p>
</li>
<li> Set the baud rate to 115200 by clicking on settings icon next to the COM port.</li>
<li> Click the play icon to view the UART Communication in the terminal window.<br><br>
<p align="left">
  <img width=auto height=auto src="images/DV_Baudrate.png">
  <br><strong>Figure 9.</strong> COM Port and Baud Rate Selection for the Terminal Window<br><br>
</p>
</li>
</ol>

## Project Configuration

All peripheral configurations for this example are generated using the MPLAB® Code Configurator (MCC) for the AVR32LA32 microcontroller. The peripheral configuration is shown in the following table.
Refer to the [Software Used](https://github.com/microchip-pic-avr-examples/avr32la32-cnano-getting-started-vscode-mcc#software-used) section to install the required tools.<br>

Additional Links: [MCC Melody Technical Reference](https://onlinedocs.microchip.com/oxy/GUID-5A03F818-B7FC-4062-9792-57D08543B586-en-US-11/GUID-10A4FBC4-93BE-4328-89DF-48B768D60424.html)

|Sr. No.| Peripheral | Configuration | Usage |
|--|--|--|--|
| 1 | Clock Control |*CLKCTRL Settings:* <br> Clock Selection — Internal high-frequency oscillator <br>Prescaler Enable — Disable <br> Main Clock — 20 MHz <br>| System Clock |
| 2 | USART0 |**USART0**<br> *Configuration Settings:*<br> Requested Baudrate — 115200 <br>Parity — None <br> Data size — 8 bit <br> Stop bits — 1 <br> Redirect printf to UART — Enable <br><br> **UART0_Peripheral** <br> *Hardware Settings:* <br>Enable USART Transmitter — Enable <br> Enable USART Receiver — Enable <br> |Used for sending and receiving data from terminal |
| 3| TCB0 |*Hardware Settings:* <br> Enable Timer — Enable <br> Clock Selection — DIV1024 <br> Counter size — 16-bit<br>Timer Mode — INT <br> Timer Clock — 19531 Hz<br> Requested Timeout (s) — 1 <br><br> *Interrupt Settings:* <br> Generate ISR — Enable <br> Enable Capture or Timeout Interrupt — Enable| Used for LED blinking frequency control|

<br><br>The following table details the pin configuration for the Pins peripheral in the Pins window.

|Peripheral | Function | Pin Name | Pin Direction | Custom Name | Start High | Pull Up | Input/Sense Configuration|
|-----------|----------|----------|---------------|-------------|------------|---------|--------------------------|
| USART0 | TXD | PC1 | Output | IO_PC1 | Yes | No | Interrupt disabled |
| USART0 | RXD | PC2 | Input  | IO_PC2 | No  | No | Interrupt disabled |
| Pins   | GPIO| PC0 | Input  | SW0    | No  | Yes| Sense falling edge |
| Pins   | GPIO| PF5 | Output | LED0   | No  | No | Interrupt disabled |

**Note:** Lock the pins in the **Pin Grid View** tab of MCC, as mentioned in the above table prior to opening the Pins window. 

## Conclusion

This example demonstrates an introductory application to the AVR32LA32 microcontroller by combining GPIO, timer peripherals and UART communication in an interactive application. It showcases dynamic runtime control of the LED blink interval using a mechanical switch. The example highlights core embedded concepts such as timer-based control and event-driven behavior, providing a starting point for development on the AVR32LA32 Curiosity Nano.