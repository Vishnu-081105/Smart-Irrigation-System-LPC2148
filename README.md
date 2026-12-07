# Smart Irrigation System using LPC2148

## Project Overview
This project implements a Smart Irrigation System using the LPC2148 ARM7 microcontroller. It monitors input conditions and controls a water pump automatically based on the detected soil condition.

## Objectives
- Automate the irrigation process using a microcontroller.
- Monitor temperature and input conditions.
- Control a water pump based on soil condition.
- Display system information using an LCD.

## Hardware Components
- LPC2148 Microcontroller
- LM35 Temperature Sensor
- Potentiometer for analog input
- LCD Display
- Water Pump
- Supporting circuit components

## Software and Tools
- Embedded C
- Keil µVision
- Proteus
- LPC214x device header

## Working Principle
1. The LPC2148 reads analog inputs through its ADC channels.
2. The LM35 provides temperature-related input.
3. A digital input represents the soil condition.
4. The controller evaluates the soil condition.
5. The water pump is activated when the soil input indicates a dry condition.
6. The LCD displays the system information.

## Key Features
- Automatic pump control
- ADC-based analog input reading
- LCD interfacing
- Embedded C implementation
- LPC2148 microcontroller-based design

## Applications
- Automated irrigation systems
- Smart agriculture
- Embedded control applications

## Future Improvements
- Integration of an actual analog soil moisture sensor
- Wireless monitoring
- Remote pump control
- Real-time data monitoring

## Note
The current implementation uses a digital input to represent the soil condition. The potentiometer provides an analog input, and the project can be extended with an actual soil moisture sensor.
