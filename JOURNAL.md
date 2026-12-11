---
title: "Smart A/C Remote"
github: "https://github.com/Argentrhino/Air-Conditioner-Smart-Remote"
description: "It is a touchscreen IR remote run by an ESP32 which will have an infrared LED to control my Mitsubishi A/C indoor unit. I am building it to replace the remote control it came with as it is an older unit and the remote controller is failing and hard to use. "
created_at: "2026-12-08"
total_time: "4h 30m"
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

**Total time spent: 2h**
