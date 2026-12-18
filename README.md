# 🌟 Night Light 🌟

A star nightlight that glows when you get out of bed. A sensor box by the bed sends your distance to the star, the star gets brighter, and Woodstock swings up to say hello!.

![North Star demo](media/demo.gif)

Made by Arisha Lari, Nicole Medeiros and Sanjidah Jahan.

**Blog post:** [add link]
**Demo video:** [add link]

## How it works

The sensor box broadcasts a zone every 200 ms. The lights and motor boards react to it.

| Zone | Distance | Lights | Woodstock |
|---|---|---|---|
| 0 | over 150 cm | dim | hidden |
| 1 | 30–150 cm | brighter | lands |
| 2 | under 30 cm | full brightness for 10 s, then fades | lands |

The light stays one warm color; only the brightness changes.

## Materials

- 3 x TTGO T-Display ESP32s
- HC-SR04 ultrasonic sensor
- 2 x NeoPixel strip
- SG90 servo
- 2 x 1 kΩ resistors, half breadboard, jumper wires
- 4 x heat-set inserts, 4 x screws
- Clear vinyl sheet
- White paint
- Gifting tissue paper
- 3D printed parts in `cad/`

## Wiring

![Fritzing diagram](media/finalfritz.png)

## Setup

1. Install the **esp32** board package and the **Adafruit NeoPixel** and **ESP32Servo** libraries.
2. Upload the three sketches in `code/` to their boards (`ultrasonic-sensor` goes on the sensor box, `neopixel` and `woodstock` goes inside the star enclosure)

## Assembly

**Sensor box**
1. 3D print the sensor box 
2. Press the heat-set inserts into the 4 corner posts with a soldering iron.
3. Put the breadboard and ESP32 in the base, with the USB cable out the side hole.
4. Push the sensor through the two holes in the lid and screw the lid on with screws.

**Star**
1. 3D print the star enclosure, Snoopy, Woodstock, and the servo arm.
2. Glue Snoopy on the star's upper right arm.
3. Slide a cutout of the vinyl sheet (the shape of the star) into the front and the side panels (shaped like rectangles) into the rails behind each window.
4. Put the NeoPixel sticks inside the star, facing out.
5. Press the servo into its holder on the back plate, with the shaft through the hole.
6. Glue Woodstock to the servo arm and then attach to the servo motor.
7. Fill the light with gifting tissue paper to diffuse the light evenly, and then press the back plate into the frame.
8. Run the wires out through the USB notch to the lights and motor ESP32s.

## AI disclosure

xxxx
