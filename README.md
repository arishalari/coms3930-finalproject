# 🌟 Night Light 🌟

A star-shaped interactive nightlight that gently glows when you get out of bed. A sensor box beside the bed detects how close someone is and sends that information to the star. As someone approaches, the star gets brighter, and Woodstock swings up to say hello!

![North Star demo](media/demo.gif)

Made by Arisha Lari, Nicole Medeiros, and Sanjidah Jahan.

**Blog post:** [https://sweet-pen-2cc.notion.site/Final-Project-Distance-Sensor-Night-Light-43a260a097a780f1977ef7492a19ad09]

**Demo video:** [add link]

## How it works

The project uses three ESP32 boards that communicate wirelessly through ESP-NOW. The sensor box uses an ultrasonic sensor to measure distance and sends a zone to the other two boards every 200 milliseconds. The boards inside the star receive this information and control the NeoPixel lights and servo motor.

- Zone 0 (over 150 cm): The lights stay very dim, and Woodstock remains hidden.
- Zone 1 (30–150 cm): The lights become brighter, and Woodstock pops up.
- Zone 2 (under 30 cm): The lights reach full brightness for 10 seconds before gradually fading, while Woodstock stays popped up.

The lights keep the same warm amber color throughout the interaction. Only the brightness changes depending on the detected distance.

## Materials

- 3 x TTGO T-Display ESP32s
- HC-SR04 ultrasonic sensor
- 2 x NeoPixel strips (8 LEDs each)
- SG90 servo
- 2 x 1 kΩ resistors
- Half breadboard
- Jumper wires
- 4 x heat-set inserts
- 4 x screws
- Clear vinyl sheet
- White paint
- Gift tissue paper
- 3D-printed parts (located in the cad/ folder)

## Wiring

The project uses three ESP32 boards: one for the ultrasonic sensor, one for the NeoPixels, and one for the SG90 servo.

The sensor ESP32 sends the detected distance zone wirelessly to the other two boards using ESP-NOW.

![Fritzing diagram](media/finalfritz.png)

## Setup

**Software and Libraries**

Before uploading the code, install the Arduino IDE and the ESP32 board package. You will also need to install the Adafruit NeoPixel and ESP32Servo libraries through the Arduino IDE Library Manager.

Once everything is installed, open the three Arduino sketches in the code/ folder.

**Uploading the Code**

Each ESP32 board has its own sketch that controls a different part of the project:

- Ultrasonic Sensor: Upload this code to the ESP32 inside the sensor box. It measures the distance and sends the detected zone to the other boards.
- NeoPixel: Upload this code to the ESP32 inside the star. It controls the lights and adjusts their brightness based on the detected zone.
- Woodstock: Upload this code to the other ESP32 inside the star. It controls the servo motor that moves Woodstock up and down.

Make sure the ESP-NOW settings are set up correctly so all three boards can communicate with each other.

**Power and Connections**

Connect the components based on the Fritzing circuit diagram. Double-check that the wires, power, and ground connections are in the correct places before powering on the project.

## Assembly

### Sensor Box

The sensor box was 3D printed and assembled by placing the breadboard and ESP32 inside the base. Four heat-set inserts were added to the corner posts using a soldering iron, and the ultrasonic sensor was fitted through the two holes in the lid. The lid was then secured with four screws, with the USB cable coming out through the side opening.

### Star Nightlight

For the star nightlight, the star enclosure, Snoopy, Woodstock, and the servo arm were 3D printed. We glued Snoopy onto the upper-right arm of the star. We also cut 2 star-shaped clear vinyl pieces to fit the front of the nightlight as well as 8 squares for the side panels that we slid them into. The two NeoPixel strips were put inside the star facing outward, and the SG90 servo was secured to its holder on the back plate. Woodstock was glued on the end of the servo arm so it could move up and down. We also added tissue paper inside to help spread the light more evenly, and then we attached the back plate to hide the wiring inside the enclosure.

## AI Support Used

We used Opus 5.5 for occasional coding help and troubleshooting throughout the project. It helped us understand how the three ESP32 boards communicate through ESP-NOW and how to update the code to control the ultrasonic sensor, NeoPixel lights, and servo motor. Most of our questions came up while testing the different parts of the nightlight and trying to get them to respond the way we wanted.

One challenge was getting the NeoPixels to display the warm amber color we wanted while changing brightness based on the distance detected by the sensor. We also worked on making the lights stay at full brightness for 10 seconds when someone gets close before gradually fading back to their normal brightness. Another part of the project involved getting the servo to move Woodstock based on the zones received through ESP-NOW.

**Two examples of prompts we used were:**

- "How can we make the NeoPixels stay at full brightness for 10 seconds before gradually fading back to their normal brightness?"

- "How can we make the servo move Woodstock based on the distance zones received through ESP-NOW?"

We used the explanations and suggestions to better understand the code and make our own adjustments. We then uploaded the sketches to the ESP32 boards and tested the nightlight, making additional changes whenever something did not work as expected.

## Credits

Created by Arisha Lari, Nicole Medeiros, and Sanjidah Jahan.

**GitHub Repository:** [https://github.com/arishalari/coms3930-finalproject](https://github.com/arishalari/coms3930-finalproject)
