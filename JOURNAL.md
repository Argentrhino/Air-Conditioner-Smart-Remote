---
title: "Smart A/C Remote"
github: "https://github.com/Argentrhino/Air-Conditioner-Smart-Remote"
description: "It is a touchscreen IR remote run by an ESP32 which will have an infrared LED to control my Mitsubishi A/C indoor unit. I am building it to replace the remote control it came with as it is an older unit and the remote controller is failing and hard to use. "
created_at: "2026-12-08"
total_time: "3h"
---

# December 9, 2026: I drew the schematic for my PCB
<!-- fabricate:entry 5586 -->

I used KiCad to draw up the schematic for the PCB of my air conditioner remote which will involve an ESP32 with a 3.5" touchscreen display. I have connected all the circuits and the footprint for all but the ESP32 have been assigned. It was a long process because I have never used KiCad before, but after familiarising myself with the functions, I managed to create this design. Something that really helped was the ERC which automatically checked for errors in the design. for the GND wire on the display, it kept showing an error because the input pin wasn't driven by a power output, so after doing some research I found that I had to use the PWR_FLAG which allowed the ERC to ignore that as it indicated that the power source came from elsewhere. So far, there are no errors in the schematic. However, I do not know where to find or how to make a footprint for the FireBeetle ESP32-C6.

![](https://fabricate.hackclub-assets.com/87b7a4594f35532d087fa1a8266622c5e488df953c238f92965fc31cb406214b/image-png/Screenshot%202026-12-09%20at%209.19.41%E2%80%AFpm.png)

**Total time spent: 3h**
