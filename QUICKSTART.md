# Quick Start Guide

Get your ESP32 speedometer up and running in 5 minutes!

## Prerequisites

- ESP32 development board
- SSD1306 OLED display (I2C)
- Hall effect sensor
- Small magnet
- USB cable
- Computer with PlatformIO installed

## Steps

### 1. Hardware Setup (2 minutes)

Connect the components:

```
OLED Display → ESP32:
  VCC → 3.3V
  GND → GND
  SDA → GPIO 21
  SCL → GPIO 22

Hall Sensor → ESP32:
  VCC → 3.3V
  GND → GND
  Signal → GPIO 4
```

Attach magnet to a wheel spoke.

### 2. Software Setup (2 minutes)

**Clone and Configure:**

```bash
# Clone the repository
git clone https://github.com/sabiqmir/speedo.git
cd speedo

# Edit src/main.cpp and update these lines:
# Line 9:  #define WIFI_SSID "YOUR_WIFI_SSID"
# Line 10: #define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"
```

**Using a text editor:**
```bash
nano src/main.cpp
```

Replace `YOUR_WIFI_SSID` with your Wi-Fi name and `YOUR_WIFI_PASSWORD` with your Wi-Fi password.

Save and exit (Ctrl+X, then Y, then Enter in nano).

### 3. Upload Code (1 minute)

```bash
# Install PlatformIO if not already installed
pip install platformio

# Upload to ESP32
pio run --target upload

# Open serial monitor to see IP address
pio device monitor
```

**Expected Output:**
```
ESP32 Speedometer with Web Dashboard
Connecting to WiFi: YourWiFiName
.....
WiFi connected!
IP Address: 192.168.1.100
Web server started on port 80
```

Note the IP address shown!

### 4. Access Dashboard (30 seconds)

1. On your phone/computer, connect to the same Wi-Fi
2. Open browser
3. Go to the IP address (e.g., `http://192.168.1.100`)
4. You should see the dashboard!

### 5. Test & Calibrate (Optional)

**Test Sensor:**
- Spin the wheel slowly
- Watch speed on OLED change
- If no reading, adjust magnet-sensor distance

**Calibrate Wheel:**
- Measure your wheel circumference
- Update `WHEEL_CIRCUMFERENCE` in src/main.cpp (line 20)
- Re-upload if needed

## Troubleshooting Quick Fixes

### Can't Connect to Wi-Fi
```cpp
// Make sure you're using 2.4GHz Wi-Fi, not 5GHz
// Check SSID and password are correct
// ESP32 doesn't support special characters well in passwords
```

### OLED Not Working
```cpp
// Try changing I2C address in src/main.cpp line 389:
display.begin(SSD1306_SWITCHCAPVCC, 0x3D)  // Try 0x3D instead of 0x3C
```

### Hall Sensor Not Detecting
- Move magnet closer to sensor (2-5mm)
- Check wiring connections
- Test with handheld magnet first

### Can't Access Dashboard
- Verify you're on the same Wi-Fi network
- Check the IP address on the OLED display
- Try `http://` before the IP address

## Next Steps

- Read [CONFIGURATION.md](CONFIGURATION.md) for detailed setup
- Read [USAGE.md](USAGE.md) for dashboard features
- Read [HARDWARE.md](HARDWARE.md) for permanent installation

## Need Help?

Common issues and solutions:

| Problem | Solution |
|---------|----------|
| Upload fails | Press and hold BOOT button on ESP32 during upload |
| IP not showing | Check serial monitor at 115200 baud |
| Speed always 0 | Verify Hall sensor wiring and magnet alignment |
| Dashboard blank | Clear browser cache and reload |

## That's It!

You now have a working bike speedometer with GPS tracking! 🎉

Mount it on your bike and start tracking your rides!
