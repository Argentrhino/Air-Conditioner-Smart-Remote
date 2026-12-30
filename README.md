# Air-Conditioner-Smart-Remote
This project is a custom touchscreen wall mounted IR remote run by an ESP32. It is tailored to the Mitsubishi Heavy Industries SRK63ZEA-S/SRK71ZEA-S/SRK80ZEA-S.

I made it because the original remote controller that came with the unit is really old and is starting to fail. It is also quite annoying to cycle through the options of flap directions, modes and fan speed. I will solve this problem by using intuitive pop-up menus where I can directly select my preferred option.

Features:
Intuitive touchscreen UI.
Remote control side temperature and humidity sensor that reports to the screen.
Colour coded temperature number that corresponds to the mode.
Menus that are easy to navigate.
Separate wired IR module so that positioning is not a problem.

Some images of my project:
![alt text](<Screenshots/Full Enclosed Assembly.png>)
![alt text](<Screenshots/Assembly - Lids Off.png>)
[More can be found here:](Screenshots)

Schematic:
This project has 2 sheets because it is made up of a main controller unit and an IR module.
Main Unit:
![alt text](<Screenshots/Main Unit Schematic.png>)

IR Module:

![alt text](<Screenshots/IR Module Schematic.png>)

PCBs:
Main Unit:
![alt text](<Screenshots/Main Unit PCB.png>)

IR Module:

![alt text](<Screenshots/IR Module PCB.png>)



There is also a simple wiring diagram for the project that involves 4 core cables crimped to header plugs.
![alt text](<Screenshots/Wiring Diagram.png>)

How it works:
The wall mounted touchscreen controller is powered by USB-C and a SHT41 temperature and humidity sensor board connects to that main unit. Then, a separate IR module with a demodulator and emitter is mounted with double sided tape on the A/C unit pointed at its receiver. The demodulator is used to decode the current remote's IR signals during the start of the build phase. Just in case someone in the family uses the original IR remote because of convenience, it will also receive that signal and update its stored state. 

Project status and caveats:
With the firmware, I have completed as much as I can without the hardware, including control logic and most of the UI. However, some parts including the drivers for the IR module, display and sensor module are still works in progress because the hardware is needed to capture the IR signals and test the firmware. The UI is currently a rough version and it will be refined and icons will be implemented during the build phase as it is not possible to know how the icons will behave without the actual screen.



The ESP32 CAD model which I got off GrabCAD to insert into my Fusion 360 model is for reference only, as the pin count is incorrect, I am only using it to help me judge the thickness of the assembly to make the case. There isn't an available model for the exact FireBeetle ESP32C6 I am using.

Also, the dimensions in the models are not guaranteed to be accurate as they are measured to the scale given by the drawing sheets from the product websites. I will take accurate caliper measurements after I have my hardware to work with.
AI USAGE DECLARATION: I used AI to assist me in writing the firmware and to identify bugs in my code. I also used it for troubleshooting platformio issues. The button hitbox coordinates were made by AI, as I did not know how to do them and I had no idea of how it would turn out. I did it during the design phase so that I would have something on screen to test once I start to build.


Bill of Materials:

| Part | Type | Quantity | Unit price (AUD) | Line total (AUD) | Link | Vendor | Funding | Notes |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| FireBeetle 2 ESP32-C6 | Part | 1 | 12.95 | 12.95 | https://core-electronics.com.au/firebeetle-2-esp32-c6-iot-development-board-supports-wi-fi-6-bluetooth-5-solar-powered.html | Core Electronics | Grant | |
| 3.5" Capacitive Touch Display | Part | 1 | 16.90 | 16.90 | https://www.elecrow.com/3-5-ips-spi-lcd-capacitive-touch-module-st7796-driver-320-480-resolution.html | Elecrow | Grant | |
| IR Demodulator | Part | 2 | 3.75 | 7.50 | https://core-electronics.com.au/ir-receiver-diode-tsop38238.html | Core Electronics | Grant | |
| IR Emitter | Part | 2 | 1.75 | 3.50 | https://www.jaycar.com.au/5mm-infrared-transmitting-led/p/ZD1945?srsltid=AY6E962s1COqcwpIlUHQhaW6TCFMQYwyu6qOJHjmToScevKKSotzAFHw | Jaycar | Paying myself | |
| Temperature and Humidity sensor | Part | 1 | 10.80 | 10.80 | https://core-electronics.com.au/adafruit-sensirion-sht41-temperature-humidity-sensor-stemma-qt-qwiic.html | Core Electronics | Grant | |
| 4 Pin 0.1in Header with Crimp Pins - 2.54mm Pitch | Part | 2 | 0.90 | 1.80 | https://www.jaycar.com.au/4-pin-0-1in-header-with-crimp-pins-2-54mm-pitch/p/HM3404 | Jaycar | Paying myself | |
| 4 pin 90 degree header | Part | 3 | 0.50 | 1.50 | https://www.jaycar.com.au/4-pin-0-1in-90-degree-locking-header-2-54mm-pitch-single/p/HM3424 | Jaycar | Paying myself | |
| 2N3904 NPN transistor | Part | 2 | 0.75 | 1.50 | https://www.jaycar.com.au/2n3904-npn-transistor/p/ZT2326 | Jaycar | Paying myself | |
| 100nF ceramic capacitor pack of 2 | Part | 1 | 0.55 | 0.55 | https://www.jaycar.com.au/100nf-50vdc-ceramic-capacitors-pack-of-2/p/RC5360?srsltid=AY6E960rblGVmxNSY3YDq7kISqitrebOzGd9CaK-2LDLynW7W7LIzE6s | Jaycar | Paying myself | |
| 10uF electrolytic capacitor | Part | 2 | 0.55 | 1.10 | http://jaycar.com.au/10uf-50v-bipolar-electrolytic-capacitor/p/RY6810?gad_source=1&gad_campaignid=23154998342&gbraid=0AAAAAD0dvLYD_8Vx0KHqv484pZTpMMAc0&gclid=CjwKCAiA54PZBhAqEiwAqaOYd1S5d9aikt-8_43XQijgpVdGsdh0zcRMdedNHjaiiut_HKU_w9JMWBoCYvMQAvD_BwE | Jaycar | Paying myself | |
| JST SH 4-pin Cable | Part | 1 | 0.85 | 0.85 | https://core-electronics.com.au/added/?product=54077 | Core Electronics | Grant | |
| 4.7uF capacitor electrolytic | Part | 2 | 0.55 | 1.10 | http://jaycar.com.au/4-7uf-50v-bipolar-electrolytic-capacitor/p/RY6806?srsltid=AY6E960BEF2F7bOGHLxlg_olEuZWwB6SJq3eH-4F1s7zS8OMTXZT9o-m | Jaycar | Paying myself | |
| Elecrow Shipping | Shipping | 1 | 14.58 | 14.58 | [Elecrow Cart](Screenshots/Elecrow.png) | Elecrow | Grant | |
| Assorted Resistor Value Pack | Part | 1 | 2.95 | 2.95 | https://core-electronics.com.au/600-pack-of-1-4-watt-1-resistors-30-values-20-of-each.html | Core Electronics | Grant | |
| Core Electronics Shipping | Shipping | 1 | 6.25 | 6.25 | [Core Electronics Cart](Screenshots/Core%20Electronics.png) | Core Electronics | Grant | |
| 4 Core Cable/metre | Part | 3 | 0.95 | 2.85 | https://www.jaycar.com.au/4-core-alarm-cable/p/WB1590?gad_source=1&gad_campaignid=23154998342&gbraid=0AAAAAD0dvLYFomoW1SJfByzroAJelWsTh&gclid=Cj0KCQiAorPZBhDGARIsALE1dIbrZelV9KhRIeTdtdwKW1Kl-qwvYX_3zf4yvlT4il_kEw_5XwFsl9IaAqZiEALw_wcB | Jaycar | Paying myself | |
| Case 4 Pieces | 3D printed | 1 | 8.05 | 8.05 | [3D Print Quote](Screenshots/3D%20Print%20Quote.png) | JLC3DP | Grant | |
| Main Unit | PCB | 1 | 4.00 | 4.00 | [Main Unit Quote](Screenshots/Main%20Unit%20Quote.png) | JLCPCB | Grant | |
| IR Module | PCB | 1 | 4.00 | 4.00 | [IR Module Quote](Screenshots/IR%20Module%20Quote.png) | JLCPCB | Grant | |
| JLC Shipping | Shipping | 1 | 11.52 | 11.52 | [Cart Total](Screenshots/Cart%20Total.png) | JLCPCB | Grant | |
| Total | | | | 114.25 | | | | |
| Grant total | | | | 100.35 | | | | |