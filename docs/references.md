# References

Prior work surveyed during the design of this project.

**[1]** *Design and Development of Robotic Arm.* 2016 International Conference on Circuits, Controls, Communications and Computing (I4C).
An assistive 5-DOF robotic arm for the elderly and people with special needs, built on an Arduino MEGA2560 and driven through a graphical user interface. Forward and inverse transformations are simulated to check the algorithm's precision.

**[2]** *Design of Hand Glove for Wireless Gesture Control of Robot.* International Journal of Pure and Applied Mathematics, Vol. 114 No. 8, 2017, pp. 69–79. ISSN 1311-8080.
A wheel-based robot controlled by hand gestures using an accelerometer, flex sensors, and metal contacts between the glove's fingers, linked over an RF module. Recognises up to four distinct motions. The accelerometer gives glove position on three axes; flex sensors report per-finger bend.

**[3]** *Real-Time Robotic Hand Control Using Hand Gestures.* 2010 Second International Conference on Machine Learning and Computing.
Controls a robotic hand via gestures made in front of a camera. Four modules: real-time gesture capture, feature extraction, pattern matching for recognition, and command execution. Uses a plain video camera rather than instrumented gloves.

**[4]** *A Robotic Hand-Arm Teleoperation System Using Human Arm/Hand with a Novel Data Glove.* Proceedings of the 2015 IEEE Conference on Robotics and Biomimetics, Zhuhai, China, December 6–9, 2015.
The "Yoba" data glove — 18 low-cost inertial and magnetic measurement units, 15 on the finger joints and 3 on palm, upper arm, and forearm — capturing arm and hand motion together and relaying commands to the robot over Bluetooth.

**[5]** *Design and the Mechanism of Controlling a Robotic Arm.* Senior Project, Syrian Private University, Faculty of Computer & Informatics Engineering.
A robotic arm driven by mapping potentiometers on a remote directly onto servos, on an ATMEGA328p. The potentiometers convert mechanical motion into electrical pulses that the Arduino translates for the servos.

**[6]** *Robotic Hand Controlled by Glove Using Wireless Communication.* Bachelor thesis, KTH Royal Institute of Technology.
Closest prior work to this project. A controller glove with five flex sensors, an Arduino Nano, an IMU for wrist rotation, a 9 V supply, and an nRF24L01 transmitter, driving a 3D-printed hand with an Arduino Uno, an nRF24L01 receiver, six servos, and 9 V and 5 V supplies.

**[7]** *Efficient and Feasible Gesture Controlled Robotic Arm.* Proceedings of the Second International Conference on Intelligent Computing and Control Systems (ICICCS 2018). IEEE Xplore Part Number CFP18K74-ART; ISBN 978-1-5386-2842-3.
Combines computer vision with sensors and actuators. Hand gestures are captured by camera, converted to coordinates, and translated by the microcontroller into servo angles.

**[8]** *Simple Robotic Hand in Motion Using Arduino Controlled Servos.* International Journal of Science and Research (IJSR), March 2017.
A prosthetic hand designed in SolidWorks and controlled by flex sensors on a glove, one sensor per servo, on an Arduino Uno with SG90 servos and fishing-line tendons. The architecture this project follows most directly.

**[9]** *Robotic Arm Control Through Human Arm Movement Using Accelerometer.* Asian Journal of Electrical Sciences, ISSN 2249-6297, Vol. 5 No. 1, 2016, pp. 36–39.
A three-axis accelerometer strapped to the user's arm drives a robotic arm. PIC microcontrollers at both ends, with hand movements encoded as 4-bit digital data and sent over GPRS transceivers.

## What this project took from them

References [6] and [8] establish the core architecture used here: five flex sensors on a glove, one servo per finger, nylon tendons, SG90s, and an Arduino mapping analog bend onto servo angle. This project's contribution over them is a fully custom Fusion 360 hand and forearm designed for ABS printing, and an emphasis on parts cost.

References [2], [4], and [9] all add inertial sensing for wrist and arm orientation. That is deliberately out of scope here — this build actuates fingers only.

References [3] and [7] take the vision-based route instead of an instrumented glove. That removes the glove but adds a camera, a compute budget, and a line-of-sight constraint, none of which suit the hazardous-environment use case that motivated this project.
