# solar-tracker

Our project is a light-based tracking system designed to optimize the capture of light energy.
A light sensor will read the amount of light energy received and output this data as a running
figure onto an LCD display. Once the quality of light capture drops below a defined threshold
value, the system will reorient the sensors toward the direction of strongest light quality. This
system is reminiscent of dynamic solar panels that tilt and rotate themselves to follow the sun
throughout the day, maximizing energy generation.

# Objectives
- Design a solar tracking system using the PIC18F46K22 micro-controller
- Measure light intensity using light sensors
- Display real time sensor readings on an LCD screen and in a serial terminal via UART
- Implement motor control to automatically reorient the solar panel toward the strongest light source
- Demonstrate improved light collection compared to a fixed position solar panel

This project focuses on the design and implementation of a small scale solar tracking system 
using the PIC18F46K22 microncontroller, light sensors, an LCD display, and a motorized
rotation mechanism. The system will continuously monitor light intensity, display real time
sensor readings, and determine the direction of the strongest light source. Based on the sensor
inputs, the microcontroller will control a motor that repositions the solar panel to improve light
capture. The project includes sensor interfacing, motor control, LCD communication, UART communication, analog-to-digital conversion, embedded software 
development, and system integration. Testing will be conducted under controlled
lighting conditions to evaluate the system’s tracking performance and responsiveness.
