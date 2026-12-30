---
title: "Smart A/C Remote"
github: "https://github.com/Argentrhino/Air-Conditioner-Smart-Remote"
description: "It is a touchscreen IR remote run by an ESP32 which will have an infrared LED to control my Mitsubishi A/C indoor unit. I am building it to replace the remote control it came with as it is an older unit and the remote controller is failing and hard to use.  It involves 2 custom PCBs and I will design cases for both the remote main unit and IR module."
created_at: "2026-12-08"
total_time: "32h 30m"
---

# December 9, 2026: I drew the schematic for my PCB

I used KiCad to draw up the schematic for the PCB of my air conditioner remote which will involve an ESP32 with a 3.5" touchscreen display. I have connected all the circuits and the footprint for all but the ESP32 have been assigned. It was a long process because I have never used KiCad before, but after familiarising myself with the functions, I managed to create this design. Something that really helped was the ERC which automatically checked for errors in the design. for the GND wire on the display, it kept showing an error because the input pin wasn't driven by a power output, so after doing some research I found that I had to use the PWR_FLAG which allowed the ERC to ignore that as it indicated that the power source came from elsewhere. So far, there are no errors in the schematic. However, I do not know where to find or how to make a footprint for the FireBeetle ESP32-C6.
I will add a temperature and maybe a humidity sensor if necessary tomorrow for the dry mode on the A/C.

![](https://fabricate.hackclub-assets.com/87b7a4594f35532d087fa1a8266622c5e488df953c238f92965fc31cb406214b/image-png/Screenshot%202026-12-09%20at%209.19.41%E2%80%AFpm.png)

**Total time spent: 2h 30m**

# December 10, 2026: I completed the schematic and started the PCB.

Today, I completed the schematic by adding a temperature and humidity sensor to the air conditioner smart remote. I also created a custom footprint for the FireBeetle ESP32C6 using the footprint editor in KiCad. I used that footprint on my PCB and I got the dimensions from the product Wiki page through Core Electronics. With the help of Bluebeam Revu, I was able to use its measure tool to set a scale with the given overall dimensions and I was able to determine the centre to centre distance between pins and the centre to centre distance between rows, so the footprint is accurate. I also started putting all the components on the PCB but I am still working on arranging them in a practical way so that cables can be run out of the remote controller unit. The IR emitter and the IR demodulator will be housed separately connected by a cable run and taped to the AC unit. The demodulator will be used during finalising of the firmware and it can also update the smart controller's internal stored state when the original half broken controller is used by someone in my family.The process today went rather smoothly overall.

![](https://fabricate.hackclub-assets.com/078dc3b1cc35cbd975181dfdb2dc9ede7932ec7253b161170d7e8622d8239b13/image-png/Screenshot%202026-12-10%20at%2010.20.13%E2%80%AFpm.png)
![](https://fabricate.hackclub-assets.com/e8544dea71d1f6de0dfd77169676a260d40e9ad4b451d2ee8196767e6b3728b5/image-png/Screenshot%202026-12-10%20at%2010.20.42%E2%80%AFpm.png)

**Total time spent: 2h 30m**

# December 12, 2026: Completed the PCB and refined 

The PCB was finally completed, routing and all! I refined the footprint of the ESP32 to take the USB-C port into account and the footprint now completely matches its dimensions. I did the same for my 3.5" touch display panel so that once it is fixed to the PCB, it will be aligned properly. All these measurements were taken with the help of the measuring tool in Bluebeam Revu. I also added 2 4.7k pull up resistors for the display signal lines so that just in case the display lacks them, I can solder them on afterwards and stop it from misbehaving. Routing the PCB traces was quite a puzzle as I had to distribute the traces between the front and back side so that I could fit all the traces. In the end, I managed to get the PCB traces connected properly and I did a filled zone for GND. However, a few pads were not connected properly because of space and clearance issues so I had to bridge them directly to the GND terminal on the ESP32 using traces and vias. It was a fun learning experience and in the end I managed to pass the design rules checker in KiCad.

![](https://fabricate.hackclub-assets.com/2f7ee638a9c7f0860fa415aec9b42ce01c882d1dfd1836da763821458601c8da/image-png/Screenshot%202026-12-12%20at%2010.00.44%E2%80%AFam.png)
![](https://fabricate.hackclub-assets.com/afde416dbe0cf2fb91cbfc73e6c32c5aa1d500f8b1389aab46562ec327cf607f/image-png/Screenshot%202026-12-12%20at%2010.01.17%E2%80%AFam.png)

**Total time spent: 3h**

# December 13, 2026: Slight PCB tweaks and coded basic functions of RC.

I tweaked the PCB traces slightly in KiCad to remove ground via, and I also added labels for the resistor values to help me when soldering. I coded some basic functions for the remote control in Visual Studio code and these functions include flap positions, saving the current state, and the basic functions of the IR modules. Initially, I got AI to generate a sample firmware and it took a while of prompting but after seeing the overcomplicated code that went nowhere which I did not comprehend, I threw all of it out the window (now in TRASH folder of the repo) and deleted that chat and started from scratch, It was slightly confusing at first as I had to code the logic to work like the official remote control for the AC unit but the user manual which showed the remote control functions helped a lot. The code is a framework as of now, and  the infrared codes will be added after I start building as I don't have any of the hardware right now. I am learning C/C++ with the assistance of AI as I make this project, but it only teaches me the things I need such as syntax and what different things in C/C++ do and I wrote all the code and came up with the logic in my own simple terms.

![](https://fabricate.hackclub-assets.com/c21c98fd5358a0c7e46356f5ae9f38b9ce237d4e1faf84e5910eaecbe193278c/image-png/Screenshot%202026-12-13%20at%2010.39.16%E2%80%AFam.png)
![](https://fabricate.hackclub-assets.com/21e2e9e47d830edf6bebb4a500f9e10c401e3dd4e1a756d70a0c1ed052201806/image-png/Screenshot%202026-12-13%20at%209.38.27%E2%80%AFpm.png)

**Total time spent: 4h**

# December 14, 2026: Refined the basic logic of RC.

I refined the logic for the remote control such as temperature control, fan speed, flaps and louvres and mode. I coded it so that these settings would be saved for each mode so your preferences can be kept separate from other modes. I also made sure to copy the temperature offset instead of an absolute set temperature from the remote control's behaviour. It starts at 0 which is the current temperature and goes to +6 or -6. I also made sure that behaviour is exclusive to auto and that there is no temperature control for fan mode. I also coded in the high power and economy settings.

![](https://fabricate.hackclub-assets.com/796504235beeb9c2c64457c137139f1491364b187b0a1a92426d8224e06e9e2a/image-png/Screenshot%202026-12-14%20at%209.27.48%E2%80%AFpm.png)

**Total time spent: 1h 30m**

# December 15, 2026: Overhaul of PCB + filled out BOM

I decided that it wasn't a good idea to have all the components on one board as it would get too crowded, and it would be hard to position the unit so that the A/C can receive the IR signals. So, I made my own IR transceiver module and took the IR components off the main board. The main board will connect to that module with a 4 core cable and some headers. That way, I can position the remote wherever I like and the IR module will be in the optimal position. I also filled out the bill of materials. Some items were out of stock so I had to look for alternatives. The 600 pack of varied resistors is a great buy in my opinion as it has all the values I need and it is cheaper than purchasing the smaller individual value resistor packs of 8 separately at Jaycar. I don't know how to cut down my total cost as it is around $100 AUD. Doing research for my items was honestly a painful process and I'm happy with the progress as I have found some cheaper parts.

![](https://fabricate.hackclub-assets.com/2ae296ca1208fc528af959f8931260d1d33fd04aa5f6d17ffe61ee63c3c28dcd/image-png/Screenshot%202026-12-15%20at%209.23.14%E2%80%AFpm.png)
![](https://fabricate.hackclub-assets.com/ad40e039211482e0aad6ea24d8ca5a04130e90ae100a2ba616d7c8030af69247/image-png/Screenshot%202026-12-15%20at%209.22.53%E2%80%AFpm.png)
![](https://fabricate.hackclub-assets.com/fc37d994b88acb0236ce27f08d93ffd8a161d35ac7fb09c35b165e118543449b/image-png/Screenshot%202026-12-15%20at%209.49.08%E2%80%AFpm.png)

**Total time spent: 2h 30m**

# December 16, 2026: Coded stubs for the sensors and IR module, started UIs.

I coded some stubs for the hardware that I haven't got yet. They are mainly placeholders with some debug functions but that's it because I don't want to have code that I cannot test yet. I also started working on the UIs of the remote. It will have a local UI and a web UI that can be accessed remotely. However, it will be a long and painful process of making icons for the screen which I will hopefully start tomorrow.

![](https://fabricate.hackclub-assets.com/afd1e07ab331c3a26a46548fb653b1f6ec51c69e3b678eb23db42f18464a854e/image-png/Screenshot%202026-12-16%20at%209.56.29%E2%80%AFpm.png)

**Total time spent: 1h 30m**

# December 17, 2026: Made icons for the UI.

Designing the icons for the UI was a truly frustrating and tedious process. I used Pixelorama to make them and I used the drawing tools to help speed things up as the pencil tool was too difficult to control. It took much longer than expected but I'm happy with the outcome and quality. Honestly, this is even more infuriating than dealing with a hidden bug in my code and I want to avoid doing pixel art from here onwards.

![](https://fabricate.hackclub-assets.com/c3b9b9cced42c8cd7dd25859b61d747a721ec850b20818d6cef7d25b7b98c963/image-png/Screenshot%202026-12-17%20at%206.50.31%E2%80%AFpm.png)

**Total time spent: 2h**

# December 18, 2026: Refined UI and Web UI

I refined the interface so that instead of cycling through the options for mode, fan speed and flap positions, you can select them individually so it is a lot quicker. Because I have never coded a GUI before, I did the logic and used AI to generate the lines of coordinates for the hit boxes as I do not know how big they should reasonably be. I also got some assistance with the web requests as I have never made a web UI before. It was relatively straightforward to understand as it is built upon the control logic that I coded.

![](https://fabricate.hackclub-assets.com/83fe6dfe51a450d7e70cfcaf8ff788706ff4c109c7970d3fcca39dc3282e72e7/image-png/Screenshot%202026-12-18%20at%2010.30.15%E2%80%AFpm.png)

**Total time spent: 1h 30m**

# December 19, 2026: CAD for case and updated PCBs.

Well, it was a great thing that I caught this issue with my PCB. The display pin socket arrangement was upside down so if I were to plug things in once it is made, I would fry the display. It was a tedious process rerouting all these traces. After that, I designed the case in Fusion 360 for the remote. I still have to design a housing for the IR module that I made. I spent quite a long time today playing with measurements as I don't have the parts on hand, so this 3D model is for reference only and the exact dimensions are subject to changes once I measure up some dimensions with my calipers.

![](https://fabricate.hackclub-assets.com/d5cb82a5caffbbfea7c34d49696663bf3d74dee3646f72f328cc586bc45e72fb/image-png/Screenshot%202026-12-19%20at%205.57.54%E2%80%AFpm.png)

**Total time spent: 3h**

# December 23, 2026: Worked on the CAD for the remote's case.

I designed cases for the remote control and the separate IR module through Fusion 360. The dimensions are all nominal for now because I do not have the parts yet so I cannot take precise measurements with my calipers. The CAD is almost done all I need to do is to design the lid for the IR module case tomorrow and also design a vented compartment on top of the main remote for the SHT-45 sensor module. It was a long process as I had to keep checking dimensions with whatever these data sheets provided which were just a few overall dimensions I had to work with.

![](https://fabricate.hackclub-assets.com/f55d1b808279bd8a6564f5b08298f89bf79916103603d3f7cad98a63a2f543ef/image-png/Screenshot%202026-12-23%20at%2010.20.38%E2%80%AFpm.png)
![](https://fabricate.hackclub-assets.com/5f15d228ea1d912f8ed6aa00a9f9c9215253f067144e60d8def51c63e853fced/image-png/Screenshot%202026-12-23%20at%2010.22.48%E2%80%AFpm.png)

**Total time spent: 3h**

# December 24, 2026: Case CAD almost complete, refined code.

I completed the case for the IR module in Autodesk Fusion. It has appropriate cutouts for the demodulator, IR emitter, and 4 pin header to connect to the main unit. As for the main unit, I still have to figure out how I will house the temperature and humidity sensor. With the code, I updated some of the logic on the remote to be more menu based so that you can select the exact option you want like in fan speed and flap positions so you don't have to cycle through several options.

![](https://fabricate.hackclub-assets.com/3a4f1caae1be9371e781c9b36aae8ff3f02abb223b57804d2c69a7c3ea33d249/image-png/Screenshot%202026-12-24%20at%2010.26.27%E2%80%AFpm.png)
![](https://fabricate.hackclub-assets.com/9f720342c2970af55d66bb5a59d4b72932ee74018313cb1c54c38b72276d2eee/image-png/Screenshot%202026-12-24%20at%2010.26.36%E2%80%AFpm.png)
![](https://fabricate.hackclub-assets.com/7fea304e21b60cf36f73f344442df6226f174efa365d58a27b74b1f89e8caa72/image-png/Screenshot%202026-12-24%20at%2010.27.20%E2%80%AFpm.png)

**Total time spent: 1h**

# December 25, 2026: Quickly refined code.

I quickly went through the code and fixed some contradictions such as one file using the new mode selection while others using the older button that cycles through the list of modes. These changes all make the remote easier to use as I find cycling through the various options quite annoying.

![](https://fabricate.hackclub-assets.com/d8751a4f16e0d0fdcfd78e6ef42bcec8c00c02c5e0331c7695bbfeeca9a558d2/image-png/Screenshot%202026-12-25%20at%209.55.50%E2%80%AFpm.png)

**Total time spent: 30m**

# December 27, 2026: I refined the code and started on the documentation.

I refined the remote control's code to fix some issues with the UI, and I made sure that if a choice isn't made in a menu, or OK isn't pressed, it will cancel the change as a fail safe. I also started working on my README.md and I corrected some items in the BOM. I still need to include the costs for PCB fabrication.

![](https://fabricate.hackclub-assets.com/0feb6323a92b945424f2f8bc72d99c6c331a73c2b670674208cdc1110255c878/image-png/Screenshot%202026-12-27%20at%2010.37.52%E2%80%AFpm.png)

**Total time spent: 30m**

# December 30, 2026: I finalised the CAD and PCB files.

While checking the CAD and finalising it, I noticed a small issue, as I had the PCB in the wrong position when making the cutouts off projections, so the screw posts would be the wrong length and the whole assembly wouldn't fit together. It was quite a tedious process of updating referenced parts in Fusion as everything was dependent on each other. I edited the features and moved each cutout down by the 3mm I shifted the PCB by. I also exported the CAD files along with KiCad PCB and schematic gerber files. and organised my repository to make it easier to navigate.

![](https://fabricate.hackclub-assets.com/57e89b825372009912727f66171dca80759a8882e1d6dd434450c93e425ac42c/image-png/Full%20Enclosed%20Assembly.png)

**Total time spent: 1h 30m**

# December 30, 2026: Finalised design phase.

I took screenshots of my project and prepared all the files and organised them in my repository to prepare for submission. I found that I could use the SHT41 module instead of the SHT41 which saves me around another $10! I also wrote my README.md and updated my BOM. The BOM in the repository readme is more optimised than the CSV as it can directly lead to cart screenshots for the shipping rows, but in the Fabricate UI, it needs to be a web link starting with 'https://' so I just pasted the store's checkout link. The quotes are all included in the README as well. It was a tedious process verifying parts the BOM table and organising the files and I'm glad it's done.

![](https://fabricate.hackclub-assets.com/cd08e95e5a88c97f547dd0b4e035e700085f7e50f883811d9dffa8e05f4369c8/image-png/Screenshot%202026-12-30%20at%207.18.04%E2%80%AFpm.png)

**Total time spent: 2h**
