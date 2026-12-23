# ARM-Based-Real-Time-Digital-Automotive-Instrument-Cluster
Real-Time ARM-based Digital Automotive Instrument Cluster using Embedded C for vehicle parameter monitoring and display.

PROJECT OVERVIEW:
The ARM-Based Real-Time Digital Automotive Instrument Cluster is an embedded systems project designed to monitor and display essential vehicle parameters in real time using an ARM-based microcontroller and Embedded C.
The system uses two CAN-connected nodes to acquire vehicle data, transmit information and display important automotive parameters and status indicators.

PROJECT ARCHITECTURE
The project consists of two nodes:

Node A – Transmitter:
1) Reads temperature sensor values using ADC
2) Measures vehicle speed using an analog input.
3) Monitors fuel level using an ultrasonic sensor.
4) Detects headlight, indicator and central-lock switch operations through external interrupts.
5) Transmits sensor readings and switch status through CAN communication.

Node B – Receiver:
1) Receives vehicle information from Node A through CAN.
2) Extracts temperature, speed, fuel level and switch status.
3) Displays received information through UART serial communication.
4) Controls corresponding output indicators based on received status.

FEATURES
1) Real-time temperature monitoring.
2) Digital speed monitoring.
3) Fuel level measurement.
4) Ultrasonic sensor interfacing.
5) Headlight status indication.
6) Left and right indicator status monitoring.
7) Central locking status indication.
8) CAN-based communication between two ARM nodes.
9) UART-based serial data monitoring.
10) External interrupt-based switch control.

HARDWARE REQUIREMENTS
1) ARM LPC2129 Microcontroller Development Boards (2 nodes)
2) Temperature Sensor(LM 35)
3) Ultrasonic Sensor 
4) Potentiometer / Analog Input
5) LEDs for status indication
6) Switches
7) Connecting Wires and Power Supply

SOFTWARE REQUIREMENTS
1) Keil µVision IDE
2) Embedded C
3) ARM7 Development Environment
4) Serial Terminal Software
   
COMMUNICATION PROTOCOL
1) CAN (Controller Area Network) is used for communication between Node A and Node B.
2) CAN Controller: CAN1
3) Standard CAN Identifier: 0x100
4) Baud Rate: 125 kbps
5) Data Length: 8 bytes
The transmitted CAN data contains temperature, speed, fuel percentage and switch status information.

TECHNOLOGIES USED
1) ARM7 Architecture
2) Embedded C Programming
3) LPC2129 Microcontroller
4) ADC Interfacing
5) GPIO Programming
6) External Interrupts
7) Timer Programming
8) UART Communication
9) CAN Communication
10) Ultrasonic Sensor Interfacing
