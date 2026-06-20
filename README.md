# CAN IoT Gateway — Temperature Monitoring System

A multi-node temperature monitoring system built with STM32 microcontrollers. Up to **6 sensor nodes** each read a temperature sensor and report back to a central **Gateway** that displays all readings on a small color LCD screen.

---

## What Does This System Do?

Imagine you want to monitor temperatures in 6 different rooms or locations at the same time. This project does exactly that:

- Each **sensor node** sits at a location, measures the temperature, and waits to be asked for its reading.
- A central **Gateway** device (the "master") asks each node for its data, collects the responses, and displays everything on a built-in screen — live and in real time.

The nodes and the gateway all talk to each other over a **CAN bus** — a robust wired communication standard originally designed for cars but widely used in industrial systems.

---

## How It Works — The Big Picture

```
[Node 1: LM35 sensor] ──┐
[Node 2: LM35 sensor] ──┤
[Node 3: LM35 sensor] ──┤──── CAN Bus (one shared wire pair) ────► [Gateway + LCD Screen]
[Node 4: LM35 sensor] ──┤
[Node 5: LM35 sensor] ──┤
[Node 6: LM35 sensor] ──┘
```

1. The **Gateway** calls out to Node 1: *"Hey Node 1, what's your temperature?"*
2. Node 1 wakes up, reads its sensor, and replies with the temperature value.
3. The Gateway displays it on the screen and moves on to Node 2, 3, … up to Node 6.
4. The whole cycle repeats continuously — the screen is always up to date.
5. If a node is powered off or disconnected, the Gateway shows **"OFF"** for that slot.

---

## Hardware Components

### Gateway (`CAN_IoT_Gateway`)

| Component | Purpose |
|-----------|---------|
| **STM32F401RBTx** | The main "brain" — an ARM Cortex-M4 microcontroller running at 16 MHz |
| **MCP2515** | A CAN controller chip that handles CAN bus communication (connected via SPI) |
| **ST7735 TFT LCD** | A small 1.8" color display that shows the temperature dashboard |

### Each Sensor Node (`CAN_Node`)

| Component | Purpose |
|-----------|---------|
| **STM32G030F6Px** | A small, low-cost ARM Cortex-M0+ microcontroller running at 16 MHz |
| **MCP2515** | Same CAN controller chip as in the gateway (connected via SPI) |
| **LM35 Temperature Sensor** | An analog sensor that outputs a voltage proportional to temperature |

---

## What You See on the Screen

When the Gateway is running, the LCD shows a live dashboard like this:

```
   IOT GATEWAY
NODE-1:  27
NODE-2:  31
NODE-3:  OFF
NODE-4:  25
NODE-5:  29
NODE-6:  OFF
```

- Numbers are temperature readings in **degrees Celsius**.
- **OFF** means that node is not connected or not responding.

---

## Communication Protocol

The nodes and gateway use the **CAN 2.0B** protocol with **standard (11-bit) message IDs**. Each node has a fixed address (ID):

| Node   | CAN ID (hex) |
|--------|-------------|
| Node 1 | `0x000`     |
| Node 2 | `0x001`     |
| Node 3 | `0x010`     |
| Node 4 | `0x011`     |
| Node 5 | `0x100`     |
| Node 6 | `0x101`     |

The Gateway sends a "request" message (8 bytes of zeros) addressed to a node's ID. The node that recognizes its own ID replies with the temperature packed into the first data byte of the response frame.

---

## Temperature Measurement

Each node uses an **LM35** sensor connected to the microcontroller's **ADC (Analog-to-Digital Converter)**:

1. The LM35 outputs a small voltage that goes up with temperature.
2. The STM32's 12-bit ADC converts that voltage into a number from `0` to `4095`.
3. The node converts it to degrees Celsius using:

   ```
   Temperature (°C) = (ADC_reading × 270) / 4096
   ```

4. The temperature is sent back to the Gateway inside a CAN message.

A built-in LED on each node blinks during measurement — it turns **OFF** while reading the sensor and back **ON** once the reply is sent.

---

## Project Structure

```
CAN_IoT/
├── CAN_IoT_Gateway/       # Firmware for the central Gateway board
│   └── Core/
│       ├── Inc/
│       │   ├── main.h     # Node IDs and pin definitions
│       │   ├── CANSPI.h   # CAN-over-SPI API
│       │   ├── MCP2515.h  # Low-level CAN chip driver
│       │   └── st7735.h   # LCD display driver
│       └── Src/
│           ├── main.c     # Main loop: poll nodes, collect data, update screen
│           ├── CANSPI.c   # CAN transmit/receive logic
│           ├── MCP2515.c  # SPI communication with MCP2515 chip
│           └── st7735.c   # LCD drawing routines
│
└── CAN_Node/              # Firmware for each sensor node board
    └── Core/
        ├── Inc/
        │   ├── main.h     # Pin definitions
        │   └── CANSPI.h   # CAN-over-SPI API
        └── Src/
            ├── main.c     # Wait for request → read ADC → send temperature
            ├── CANSPI.c   # CAN transmit/receive logic
            └── MCP2515.c  # SPI communication with MCP2515 chip
```

---

## Development Environment

- **IDE:** STM32CubeIDE (Eclipse-based, free from STMicroelectronics)
- **Language:** C (using STM32 HAL — Hardware Abstraction Layer)
- **Toolchain:** ARM GCC (bundled with STM32CubeIDE)
- **Configuration:** `.ioc` files (open with STM32CubeIDE or STM32CubeMX) describe the pin assignments and peripheral settings for each board

---

## Getting Started

### Prerequisites

1. Install [STM32CubeIDE](https://www.st.com/en/development-tools/stm32cubeide.html) (free download from ST).
2. Have the hardware: one Gateway board + one or more Node boards, all connected to a shared CAN bus (twisted-pair wire through MCP2515 transceivers).

### Building and Flashing

1. Open STM32CubeIDE.
2. **File → Import → Existing Projects into Workspace** and select the `CAN_IoT_Gateway` folder for the gateway, or `CAN_Node` for a sensor node.
3. Build the project (**Project → Build All**).
4. Connect your board via ST-LINK debugger.
5. Flash and run (**Run → Debug** or **Run**).

> **Note:** Flash the `CAN_Node` firmware onto every sensor node board. The Node ID is currently hardcoded as `0x000` in `CAN_Node/Core/Src/main.c` (line 50). To give different nodes unique IDs, change `NODE_ID` in each board's firmware before flashing, or wire up the GPIO pins described in the commented-out code (`PA5`, `PA11`, `PA12`) for hardware-selectable IDs.

---

## Key Files to Read First

| File | What it does |
|------|-------------|
| `CAN_IoT_Gateway/Core/Src/main.c` | Gateway main loop — the heart of the system |
| `CAN_Node/Core/Src/main.c` | Node main loop — sensor reading and CAN reply |
| `CAN_IoT_Gateway/Core/Inc/main.h` | Node ID assignments and pin names |
| `CAN_IoT_Gateway/Core/Src/CANSPI.c` | How CAN messages are sent and received |

---

## License

The CAN driver (MCP2515/CANSPI) is derived from Microchip Technology source code.
The STM32 HAL drivers are provided by STMicroelectronics under their standard license.
See individual `LICENSE.txt` files inside `Drivers/` for full terms.
