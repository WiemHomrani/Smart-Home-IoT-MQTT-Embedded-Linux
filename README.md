\# Smart Home IoT System | MQTT \& Embedded Linux



\### Connecting embedded devices through MQTT for intelligent home automation.



\## Overview



This project implements a Smart Home IoT system combining \*\*ESP32, MQTT communication, and Embedded Linux\*\* to monitor and control different home automation features.



The system integrates hardware-level control with Linux-based automation scripts, enabling communication between embedded devices and a virtual smart home environment.



\## Features



\- \*\*RGB Lighting Control:\*\* Control virtual RGB lighting through MQTT messages.

\- \*\*Garage Door Automation:\*\* Manage garage door operations using an ESP32 and servo motor.

\- \*\*Security System:\*\* Trigger security alerts based on keypad authentication.

\- \*\*Buzzer Alerts:\*\* Provide audible notifications for security events.

\- \*\*Distance Detection:\*\* Integrate distance sensing into the smart home system.

\- \*\*Linux Automation:\*\* Execute automation scripts and manage system services under Linux.

\- \*\*MQTT Communication:\*\* Exchange commands and control messages through MQTT topics.



\## Technologies \& Tools



| Category | Technologies |

|---|---|

| Microcontroller | ESP32-WROOM-32 |

| Communication Protocol | MQTT |

| Embedded Linux | Ubuntu / Linux |

| Programming | C/C++, Bash |

| MQTT Broker | Mosquitto |

| Automation | systemd |

| Hardware | RGB LED, SG90 Servo, Buzzer, Keypad, Distance Sensor |



\## System Architecture



The project is divided into two main components:



\*\*1. ESP32 – Embedded Hardware\*\*

\- Receives MQTT commands.

\- Controls RGB lighting.

\- Manages garage door and security-related hardware.

\- Publishes or processes system events.



\*\*2. Embedded Linux – Automation\*\*

\- Hosts the MQTT broker.

\- Runs Bash automation scripts.

\- Manages background services using systemd.

\- Handles virtual LED state through a Linux file.



\## MQTT Topics



| Topic | Purpose |

|---|---|

| `home/rgb/set` | RGB lighting control |

| `home/garage/door/set` | Garage door control |

| `home/alarm/set` | Security alarm control |



\## Project Structure



```text

SMART HOME LINUX - MQTT/

│

├── script arduino/

│   └── scriptarduino/

│       └── scriptarduino.ino

│

├── smart\_home.sh

├── start\_security\_listener.sh

├── security-listener.desktop

├── bashrc\_autoload.txt

├── smarthome.conf

└── README.md

```



\## How It Works



1\. The user sends a command through the MQTT communication system.

2\. The MQTT broker distributes the message to the subscribed devices or scripts.

3\. The ESP32 or Linux automation scripts process the command.

4\. The corresponding hardware or virtual component responds.



\## Learning Outcomes



Through this project, we explored:



\- MQTT communication and topic-based messaging.

\- ESP32 programming and hardware integration.

\- Embedded Linux system administration.

\- Bash scripting and automation.

\- Linux service management using systemd.

\- Integration of hardware and software components in an IoT environment.



\## Project Context



Academic project developed as part of an Embedded Systems / IoT assignment.



\*\*Focus:\*\* Smart Home Automation, MQTT Protocol, and Embedded Linux.



\---



\*Bringing embedded systems and intelligent automation together.\*

