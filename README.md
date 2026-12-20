# FPV RC Tracked Car with Arduino and nRF24 Controller

![Photo of the finished printed tracked car: two print-in-place tracks, the camera case on its servo pan mount, the radio antenna and two toggle switches](images/cover.jpg)

A small tracked rover you print, wire and drive from a printed handheld controller, with a live camera view on your phone or PC. An Arduino Uno and an L298N driver run two TT gear motors through printed rubber-free tracks; a pair of nRF24L01 radios carries the joystick values from the Arduino Nano controller. A 5.8 GHz camera on a small servo pans left and right with the second stick.

Remix of [3D Printed Arduino FPV RC Tracked Car With Controller](https://www.instructables.com/3D-Printed-Arduino-FPV-RC-Tracked-Car-With-Control/) by Morrisl4, updated/refurbished for modern use. Print files unchanged.

## Install and build guide

The two sketches the guide loads are in `firmware/`: `TrackedCar_Hawkridge` for the Arduino Uno in the car and `Controller_Hawkridge` for the Arduino Nano in the controller, adapted from the author's sketches. They compile (Arduino AVR core 1.8.8, RF24 1.4.11, Servo 1.2.2), but Hawkridge has not yet run them on a physical build. Always load a matching pair: the Hawkridge sketches do not talk to the original ones. The 15 print files are in `print-files/`. The original files are in `source/upstream/`: the STL files and the author's two sketches in `files/`, and the author's step photos in `images/`.

This is a small tracked rover and its handheld controller, both printed. In the car, an Arduino Uno reads joystick values from an
nRF24L01 radio and drives two TT gear motors through an L298N driver; each motor turns a printed drive gear that pulls a
print-in-place track. A 5.8 GHz camera with its own transmitter sits in a small case on a servo, so you can pan the view. The
controller is an Arduino Nano on a mini breadboard with two joysticks and a second nRF24L01 radio, powered by four AA cells.
You watch the camera on an Android phone or a PC through a small USB 5.8 GHz receiver.

Plan a weekend. You need a 3D printer with a bed of at least 210 x 210 mm (the bottom chassis is 141 x 202 mm) that can print
ABS for the two camera case parts.

Firmware note: the folder `firmware/` in this repository holds Hawkridge copies of the author's two sketches. They send all
three joystick values in one radio packet, keep the car still until the controller talks to it, and stop the motors when no
packet arrives for half a second. They compile for the Uno and the Nano; Hawkridge has not run them on a physical build. The
author's original sketches are in the repository too; the two versions do not talk to each other, so always load a matching pair.

### What you need

The Bill of Material lists every part with links. In short:

- Car: Arduino Uno, L298N driver, two TT gear motors (1:48), SG90 servo, NRF24L01+PA+LNA radio, two 3.7 V 1000 mAh LiPo packs,
  two mini toggle switches, a 10 uF capacitor, jumper wires, foam tape and cable ties.
- Camera: 5.8 GHz all-in-one camera with transmitter, a third 3.7 V LiPo pack, the 5.8 GHz USB receiver for your phone or PC.
- Controller: Arduino Nano, mini breadboard, NRF24L01+PA+LNA radio on a 3.3 V adapter board, two joystick modules, two 10 k
  potentiometers, a mini toggle switch, a 4 x AA holder and four AA alkaline cells, eight M3 x 20 screws and nuts.
- A 1S LiPo USB charger, JST PH 2.0 leads, PLA and ABS filament.
- Tools: soldering iron, wire stripper, multimeter, small screwdrivers.

A note on the camera radio: 5.8 GHz video transmitters are regulated. In the US most all-in-one FPV cameras may only be used
with an amateur radio licence; other countries have their own power and band rules. Check the rules where you drive.

### 1. Load the sketches

Do this first, while the boards are still easy to reach.

1. Install the Arduino IDE (version 2) from https://www.arduino.cc/en/software.
2. In the Library Manager install **RF24** by TMRh20 (version 1.4.11 was used for the test compile) and **Servo** (1.2.2).
3. Download this repository (Code > Download ZIP). Open `firmware/TrackedCar_Hawkridge/TrackedCar_Hawkridge.ino`, choose board
   **Arduino Uno**, pick the port and upload.
4. Open `firmware/Controller_Hawkridge/Controller_Hawkridge.ino`, choose **Arduino Nano**. Most Nano clones need
   **Processor: ATmega328P (Old Bootloader)**; if the upload times out, switch between the two processor options. Upload.
5. Open the Serial Monitor at 9600 baud on the Nano: moving the sticks changes the LXJ, LYJ and RYJ numbers (about 0 to
   1023, near 512 at rest).

### 2. Print the parts

All parts print in PLA except the two camera case parts.

| Part | Qty | Material | Notes |
|---|---|---|---|
| Bottom Chassis | 1 | PLA | supports |
| Top Chassis | 1 | PLA | supports |
| Radio Cover | 1 | PLA | |
| Drive Gear | 2 | PLA | |
| Chain Gear | 2 | PLA | |
| Roller | 4 | PLA | |
| Track or Track (flat) | 2 | PLA | hinges facing up, no supports |
| Top FPV Case | 1 | ABS | the camera gets warm enough to soften PLA |
| Bottom FPV Case | 1 | ABS | |
| RC Controller Top Case | 1 | PLA | tilted 45 degrees, supports |
| RC Controller Bottom Case | 1 | PLA | tilted 45 degrees, supports |
| Potentiometer Cover | 2 | PLA | |

Each track prints in one piece with 20 linked segments. Lay it flat with the hinge pins facing up and print without supports.
When it comes off the bed, flex every joint back and forth until the track bends freely. Chain.stl and Chain (Flat).stl are
single segments for test prints only: do not try to build a track from loose segments.

### 3. Prepare the batteries and leads

1. Set the 1S charger to LiPo 4.2 V (not LiHV 4.35 V). JST PH 2.0 polarity differs between sellers: before the first charge,
   check with the multimeter that the pack's red wire lands on the charger's plus. Charge all three packs. A full pack reads
   4.2 V on the multimeter; stop driving below about 3.5 V.
2. Car power: solder the two pack leads in series through one toggle switch (pack 1 minus to GND, pack 1 plus to pack 2 minus,
   pack 2 plus to the middle pin of the switch, an outer pin to the supply wire). Use JST PH 2.0 leads so each pack unplugs for
   charging. The series pair gives about 7.4 V.
3. Camera power: the third pack goes to the camera through the second toggle switch (plus through the switch, minus straight).
4. Check with the multimeter before anything else is connected: about 7.4 to 8.4 V on the car supply, 3.7 to 4.2 V on the
   camera supply, and the polarity of both.

### 4. Build the tracks and drive

1. Push the shaft of each TT motor into a Drive Gear (the double-flat bore keeps it from slipping).
2. Fit the motors in the rear of the bottom chassis so the gears sit outside the side walls. Hold each motor with two cable ties.
3. Slide the two Chain Gears onto the front pegs and the four Rollers onto the four lower pegs. The pegs are moulded on the
   sides of the bottom chassis; no screws are needed. If a part is tight, scrape the print
   ridges out of its bore until it spins freely.
4. Wrap a track around each side so its teeth sit in the drive and chain gears. Turn a gear by hand: the track should run
   all the way round without catching.

### 5. Wire the car

Mount the Uno, the L298N and the radio on foam tape inside the chassis, with the radio under the Radio Cover and its antenna
outside. Use jumper wires.

| From (Uno) | To | Note |
|---|---|---|
| D5 | L298N ENA | remove the ENA jumper |
| D2 | L298N IN1 | |
| D3 | L298N IN2 | |
| D4 | L298N IN3 | |
| D7 | L298N IN4 | |
| D6 | L298N ENB | remove the ENB jumper |
| 3.3 V | nRF24 VCC | 10 uF capacitor across VCC and GND at the module (plus to VCC) |
| GND | nRF24 GND | |
| D9 | nRF24 CSN | |
| D8 | nRF24 CE | |
| D11 | nRF24 MOSI | |
| D13 | nRF24 SCK | |
| D12 | nRF24 MISO | |
| 5 V | servo red | |
| GND | servo brown | |
| D10 | servo orange (signal) | |

| From | To | Note |
|---|---|---|
| L298N OUT1 / OUT2 | motor 1 | swap the two wires if that track runs backwards |
| L298N OUT3 / OUT4 | motor 2 | |
| car supply (switched, 7.4 V) | L298N 12V terminal and Uno VIN | |
| pack minus | L298N GND and Uno GND | all grounds together |

Leave the 5 V regulator jumper on the L298N fitted. Fit the two toggle switches in the 7 mm holes at the rear of the top chassis.

### 6. Mount the camera

1. Slide the camera into the Top FPV Case with the lens in the 11 mm window and the antenna through the slot. Close it with the
   Bottom FPV Case.
2. Fix the case to the servo horn, then press the horn onto the servo with the camera facing forward while the servo sits in
   its middle position (switch on once and let the sketch centre it, then fit the horn).
3. Run the camera lead to its pack and switch.

### 7. Build the controller

1. Screw each joystick module onto the four posts in the controller bottom case: M3 x 20 screws go up from underneath through
   the 15 mm posts and the module, with a nut on top. Two diagonal screws per module are enough if a hole does not line up.
2. Fit the two potentiometers and the toggle switch in the top case with their nuts, and press the Potentiometer Covers on.
3. Press the Nano and the radio adapter board into the mini breadboard; plug the radio into the adapter.
4. Wire it:

| From (Nano) | To | Note |
|---|---|---|
| 5 V | right stick +5V, left stick +5V, both pots (one outer pin) | |
| GND | sticks GND, pots (other outer pin), adapter GND | |
| A4 / A5 | right stick VRx / VRy | |
| A0 / A1 | left stick VRx / VRy | |
| A3 / A2 | right / left pot wiper | read only; spare inputs |
| D2 / D3 | right / left stick SW | optional |
| 5 V | radio adapter VCC | the adapter makes 3.3 V for the radio |
| D9 / D8 | adapter CSN / CE | |
| D11 / D13 / D12 | adapter MOSI / SCK / MISO | |
| AA pack plus via toggle | Nano VIN | AA pack minus to GND |

Do not feed the PA+LNA radio from the Nano 3V3 pin: on most Nano clones it cannot supply enough current and the link drops.

### 8. Set up the video

1. Switch the camera on. Its display or LED shows the channel; note it.
2. Plug the 5.8 GHz USB receiver into the phone (with an OTG adapter if needed) or the PC. On Android use a UVC camera app that
   the receiver's seller names; on a PC it appears as a webcam in any camera or recording app (OBS works).
3. Let the receiver scan, or set it to the camera's channel. Keep the camera antenna and the receiver antenna upright.

### 9. First drive

1. Lift the car so the tracks are off the table. Switch the car on with the controller still off: nothing may move.
2. Switch the controller on. Push the left stick forward and back: both tracks turn together. Push it sideways: the car turns.
   Move the right stick: the camera pans.
3. Switch the controller off while a track is turning: the motors stop within about half a second.
4. If a track runs backwards, swap that motor's two wires on the L298N. If forward and steering feel swapped, rotate the joystick
   module or swap the A0 and A1 wires.
5. Put the car down and drive. Charge the packs when the car slows down or a pack reads 3.5 V.

### Troubleshooting

- **Nothing moves, Serial Monitor on the car shows LXJ 512 all the time.** No packets arrive: check CE/CSN, the 3.3 V supply and
  the capacitor at the car radio, the adapter on the controller radio, and that both boards run the Hawkridge pair.
- **Motors buzz but do not turn at small stick movements.** The car sketch ignores speeds below 140 of 255 so the motors do not
  hum; push the stick further. The value is in the sketch if your motors need a different threshold.
- **Car resets when the motors start.** The packs are low, or the motors share a weak lead. Charge both packs and use short, thick
  supply wires.
- **Track jumps off a gear.** Check that the rollers turn freely and that every track joint flexes; reprint a track with the hinges
  facing up if joints are fused.
- **No picture.** Camera and receiver must be on the same channel; the camera case must be ABS so it does not soften; check the
  camera pack voltage.
- **Controller stops after a while.** Four AA alkaline cells give 6 V at VIN; replace them when they drop below about 5.4 V.
  Rechargeable NiMH cells give too little.

## Bill of Material and build guide (PDF)

- **Bill of Material (web page):** [open in the browser](https://toolknox.github.io/hawkridge-fpv-rc-tracked-car-arduino/bill-of-material.html) - click straight through to each part.
- More Hawkridge builds: [browse every project with its parts list](https://toolknox.github.io/?utm_source=github&utm_medium=readme&utm_campaign=fpv-rc-tracked-car-arduino)
- [Bill of Material (PDF)](docs/FPV%20RC%20Tracked%20Car%20with%20Arduino%20and%20nRF24%20Controller%20-%20Bill%20of%20Material.pdf) - every part to buy, with shop links.
- [Build Guide (PDF)](docs/FPV%20RC%20Tracked%20Car%20with%20Arduino%20and%20nRF24%20Controller%20-%20Build%20Guide.pdf)

## Repository contents

- `firmware/` - the two Arduino sketches the guide loads (`TrackedCar_Hawkridge/` for the car, `Controller_Hawkridge/` for the controller), adapted from the author's sketches, CC BY-NC-SA 4.0.
- `print-files/` - the 15 print files (STL): top and bottom chassis, radio cover, top and bottom camera case, drive gear, chain gear, roller, the track in two versions plus two single test segments, the controller top and bottom case and the potentiometer cover, unchanged from the original.
- `source/upstream/` - the files attached to the original Instructable (`Instructables, published 2020-09-03, last modified 2020-11-14`): the STL files and the author's sketches `Tracked Car Code.ino` and `Controller Code.ino` in `files/`, and the author's step photos in `images/`.
- `docs/` - this build guide as Markdown and PDF, the Bill of Material PDF, the upstream file manifest with hashes, the Instructable record and the licence record.
- `images/` - cover image.

## Credits and license

Original design, files and photos: Morrisl4, 3D Printed Arduino FPV RC Tracked Car With Controller - https://www.instructables.com/3D-Printed-Arduino-FPV-RC-Tracked-Car-With-Control/ (`Instructables, published 2020-09-03, last modified 2020-11-14`).

Creative Commons Attribution-NonCommercial-ShareAlike 4.0 International (CC BY-NC-SA 4.0) - see `LICENSE.md`. The original Instructable, 3D Printed Arduino FPV RC Tracked Car With Controller, with its print files, sketches and photos, was published by Morrisl4 under CC BY-NC-SA 4.0 (Instructables licence record in `docs/upstream-license.txt` and `docs/upstream-instructable.json`). This remix, including the adapted sketches in `firmware/`, is shared under the same licence: credit the original author, non-commercial use only, and share changes under the same terms.

Changes in this repository: Hawkridge copies of both sketches that send all three joystick values in one radio packet, keep the car still until the controller talks to it and stop the motors when no packet arrives for half a second; a 3.3 V adapter board for the controller radio and a 10 uF capacitor at the car radio; a 5.8 GHz USB receiver for phone or PC video in place of the original screen receiver and video grabber; a Bill of Material with US-available parts; and a rewritten build guide. Print files and original sketches unchanged.
