---
title: "Smart A/C Remote"
github: "https://github.com/Argentrhino/Air-Conditioner-Smart-Remote"
description: "It is a touchscreen IR remote run by an ESP32 which will have an infrared LED to control my Mitsubishi A/C indoor unit. I am building it to replace the remote control it came with as it is an older unit and the remote controller is failing and hard to use. "
created_at: "2026-12-08"
total_time: "13h 30m"
---

# December 9, 2026: I drew the schematic for my PCB
<!-- fabricate:entry 5586 -->

I used KiCad to draw up the schematic for the PCB of my air conditioner remote which will involve an ESP32 with a 3.5" touchscreen display. I have connected all the circuits and the footprint for all but the ESP32 have been assigned. It was a long process because I have never used KiCad before, but after familiarising myself with the functions, I managed to create this design. Something that really helped was the ERC which automatically checked for errors in the design. for the GND wire on the display, it kept showing an error because the input pin wasn't driven by a power output, so after doing some research I found that I had to use the PWR_FLAG which allowed the ERC to ignore that as it indicated that the power source came from elsewhere. So far, there are no errors in the schematic. However, I do not know where to find or how to make a footprint for the FireBeetle ESP32-C6.
I will add a temperature and maybe a humidity sensor if necessary tomorrow for the dry mode on the A/C.

![](https://fabricate.hackclub-assets.com/87b7a4594f35532d087fa1a8266622c5e488df953c238f92965fc31cb406214b/image-png/Screenshot%202026-12-09%20at%209.19.41%E2%80%AFpm.png)

**Total time spent: 2h 30m**

# December 10, 2026: I completed the schematic and started the PCB.
<!-- fabricate:entry 5735 -->

Today, I completed the schematic by adding a temperature and humidity sensor to the air conditioner smart remote. I also created a custom footprint for the FireBeetle ESP32C6 using the footprint editor in KiCad. I used that footprint on my PCB and I got the dimensions from the product Wiki page through Core Electronics. With the help of Bluebeam Revu, I was able to use its measure tool to set a scale with the given overall dimensions and I was able to determine the centre to centre distance between pins and the centre to centre distance between rows, so the footprint is accurate. I also started putting all the components on the PCB but I am still working on arranging them in a practical way so that cables can be run out of the remote controller unit. The IR emitter and the IR demodulator will be housed separately connected by a cable run and taped to the AC unit. The demodulator will be used during finalising of the firmware and it can also update the smart controller's internal stored state when the original half broken controller is used by someone in my family.The process today went rather smoothly overall.

![](https://fabricate.hackclub-assets.com/078dc3b1cc35cbd975181dfdb2dc9ede7932ec7253b161170d7e8622d8239b13/image-png/Screenshot%202026-12-10%20at%2010.20.13%E2%80%AFpm.png)
![](https://fabricate.hackclub-assets.com/e8544dea71d1f6de0dfd77169676a260d40e9ad4b451d2ee8196767e6b3728b5/image-png/Screenshot%202026-12-10%20at%2010.20.42%E2%80%AFpm.png)

**Total time spent: 2h 30m**

# December 12, 2026: Completed the PCB and refined
<!-- fabricate:entry 5961 -->

The PCB was finally completed, routing and all! I refined the footprint of the ESP32 to take the USB-C port into account and the footprint now completely matches its dimensions. I did the same for my 3.5" touch display panel so that once it is fixed to the PCB, it will be aligned properly. All these measurements were taken with the help of the measuring tool in Bluebeam Revu. I also added 2 4.7k pull up resistors for the display signal lines so that just in case the display lacks them, I can solder them on afterwards and stop it from misbehaving. Routing the PCB traces was quite a puzzle as I had to distribute the traces between the front and back side so that I could fit all the traces. In the end, I managed to get the PCB traces connected properly and I did a filled zone for GND. However, a few pads were not connected properly because of space and clearance issues so I had to bridge them directly to the GND terminal on the ESP32 using traces and vias. It was a fun learning experience and in the end I managed to pass the design rules checker in KiCad.

![](https://fabricate.hackclub-assets.com/2f7ee638a9c7f0860fa415aec9b42ce01c882d1dfd1836da763821458601c8da/image-png/Screenshot%202026-12-12%20at%2010.00.44%E2%80%AFam.png)
![](https://fabricate.hackclub-assets.com/afde416dbe0cf2fb91cbfc73e6c32c5aa1d500f8b1389aab46562ec327cf607f/image-png/Screenshot%202026-12-12%20at%2010.01.17%E2%80%AFam.png)

**Total time spent: 3h**

# December 13, 2026: Slight PCB tweaks and coded basic functions of RC.
<!-- fabricate:entry 6093 -->

I tweaked the PCB traces slightly in KiCad to remove ground via, and I also added labels for the resistor values to help me when soldering. I coded some basic functions for the remote control in Visual Studio code and these functions include flap positions, saving the current state, and the basic functions of the IR modules. Initially, I got AI to generate a sample firmware and it took a while of prompting but after seeing the overcomplicated code that went nowhere which I did not comprehend, I threw all of it out the window and deleted that chat and started from scratch, It was slightly confusing at first as I had to code the logic to work like the official remote control for the AC unit but the user manual which showed the remote control functions helped a lot. The code is a framework as of now, and  the infrared codes will be added after I start building as I don't have any of the hardware right now. I am learning C/C++ with the assistance of AI as I make this project, but it only teaches me the things I need such as syntax and what different things in C/C++ do and I wrote all the code and came up with the logic in my own simple terms.

![](https://fabricate.hackclub-assets.com/c21c98fd5358a0c7e46356f5ae9f38b9ce237d4e1faf84e5910eaecbe193278c/image-png/Screenshot%202026-12-13%20at%2010.39.16%E2%80%AFam.png)
![](https://fabricate.hackclub-assets.com/21e2e9e47d830edf6bebb4a500f9e10c401e3dd4e1a756d70a0c1ed052201806/image-png/Screenshot%202026-12-13%20at%209.38.27%E2%80%AFpm.png)

**Total time spent: 4h**

# December 14, 2026: Coded the basic logic of RC.
<!-- fabricate:entry 6249 -->

I refined the logic for the remote control such as temperature control, fan speed, flaps and louvres and mode. I coded it so that these settings would be saved for each mode so your preferences can be kept separate from other modes. I also made sure to copy the temperature offset instead of an absolute set temperature from the remote control's behaviour. It starts at 0 which is the current temperature and goes to +6 or -6. I also made sure that behaviour is exclusive to auto and that there is no temperature control for fan mode. I also coded in the high power and economy settings.

![](https://fabricate.hackclub-assets.com/796504235beeb9c2c64457c137139f1491364b187b0a1a92426d8224e06e9e2a/image-png/Screenshot%202026-12-14%20at%209.27.48%E2%80%AFpm.png)

**Total time spent: 1h 30m**
