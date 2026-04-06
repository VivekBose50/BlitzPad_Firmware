🥋 BlitzPad Firmware:

Embedded firmware for BlitzPad, a reaction-based training system designed for Taekwondo practice.
Built using ESP32 and PlatformIO, the system handles real-time input processing, game logic, and user feedback.


🚀 Features:

	•	🎮 Game Engine
	•	State-based gameplay (code entry → countdown → play → game over)
	•	Score tracking and timing logic
	•	Event-driven design
	•	🔢 Input Handling
	•	Matrix keypad for player input
	•	Pressure pad detection for hit sensing
	•	💡 Output System
	•	LED strip feedback
	•	LCD display for instructions and score
	•	Sound effects via DFPlayer
	•	🌐 Network Layer
	•	WiFi connectivity via ESP32
	•	Modular network interface for external integrations
	•	Designed to sync with external services (handled in separate repository)

🧠 Architecture:

InputHandler   →   BlitzGameEngine   →   OutputController
                         ↓
                   NetworkManager

  •	BlitzGameEngine: Core logic and state transitions
	•	InputHandler: Reads keypad and sensors
	•	OutputController: Handles LCD, LEDs, and sound
	•	NetworkManager: Handles connectivity (WiFi abstraction layer)
	•	main.cpp: Orchestrates module interaction (no business logic)



💡 Tech Stack:

 • Microcontroller: ESP32
 • Framework: Arduino (PlatformIO)
 • Language: C++ (C++17)

 • Embedded Concepts:
   • Event-driven architecture
   • State machine design
   • Modular firmware design
   • Real-time input handling

 • Hardware Integration:
   • Custom pressure sensors (Velostat-based)
   • GPIO / ADC interfacing
   • LED strip control
   • Serial communication (DFPlayer)

 • Connectivity:
   • WiFi (ESP32)
   • HTTP / cloud integration (via separate web repo)

 • Tools:
   • PlatformIO
   • Git / GitHub


🔧 Hardware Design & Prototype

The BlitzPad system was built as a complete physical prototype:

 🧩 Custom Circuit Assembly:
   • Soldered prototype board with ESP32-based design
   • Clean wiring and modular layout for reliability

🔌 Modular Pad Connectivity:
   • USB connectors used to attach 4 external pads
   • Enables easy assembly, replacement, and transport

 🦶 Pressure Sensor Pads:
   • Custom-built using Velostat sheets sandwiched between aluminium foil layers
   • Acts as force-sensitive resistors (FSR-like behavior)
   • Designed for durability and responsiveness during training

 💡 Integrated LED Feedback:
   • LED strips attached directly to each pad
   • Provides immediate visual feedback during gameplay

 📦 Enclosure:
   • All electronics packaged in a compact box
   • Designed for portability and real-world usage


🧠 System Perspective

This project is not just firmware—it is a complete embedded system, combining:

 • Hardware design (sensor fabrication + circuit assembly)  
 • Firmware development (real-time logic + modular architecture)  
 • System integration (I/O + networking + user interaction)


🔌 Hardware Components
	•	ESP32 development board
	•	Pressure pads (FSR sensors)
	•	Matrix keypad
	•	LED strip (WS2812 or similar)
	•	LCD display
	•	DFPlayer Mini (audio module)
	•	Speaker


🛠️ Setup
	1.	Install PlatformIO
	2.	Clone this repository
	3.	Create a BlitzConfig.h file from the include/BlitzConfig_template.h with your credentials
  4.  Build with command: pio run
  5.  Upload


🌍 Related Repository

The web-based leaderboard and cloud integration are handled separately:
https://github.com/VivekBose50/BoseBlitzPadFirebaseWebApp


👤 Author

Vivek Bose