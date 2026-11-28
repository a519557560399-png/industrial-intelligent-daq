
# Industrial Intelligent Data Acquisition System (DAQ)

**Developed by:** Adarsh  
**Institution:** M. S. Ramaiah Institute of Technology  
**Domain:** Embedded Systems and Industrial Automation

## Project Overview

An industrial data acquisition system developed using two complementary implementations:

1. Embedded C software prototype using Code::Blocks.
2. ESP32 firmware simulation using Wokwi.

## Key Features

- Sensor data acquisition and validation
- Moving average filtering
- RMS calculations
- Circular buffer implementation
- Structured packet generation
- XOR checksum verification
- Communication error detection and retransmission
- Fault detection and alarm monitoring
- CSV-style data logging

## Technologies Used

- Embedded C
- ESP32
- Code::Blocks
- Wokwi
- DHT22
- MPU6050

## Testing

- Verified five acquisition cycles in the C software prototype.
- Detected five intentionally corrupted packets.
- Successfully retransmitted all five packets.
- Tested pressure fault activation and recovery in Wokwi.

## Project Implementations

### 1. Code::Blocks
Software-based Embedded C prototype using manually entered sensor data.

### 2. ESP32 – Wokwi
ESP32 firmware simulation using DHT22, MPU6050 and potentiometers representing pressure and flow inputs.

## Note

The ESP32 implementation was tested in Wokwi simulation. Physical industrial hardware validation has not been performed.

## Project Files

- [CodeBlocks Embedded C](CodeBlocks_Embedded_C/)
- [ESP32 Wokwi Implementation](ESP32_Wokwi/)
- [Project Documentation](Documentation/Industrial_Intelligent_DAQ_Project_Report.docx)
