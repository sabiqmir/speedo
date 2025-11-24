# ESP32 Bike Speedometer with Web Dashboard

A feature-rich ESP32-based bike speedometer that displays speed and distance on an OLED screen and provides a web-based dashboard with GPS trip tracking.

## Features

### Hardware Display (OLED)
- Real-time speed display (km/h)
- Total distance traveled (km)
- Wi-Fi connection status and IP address

### Web Dashboard
- **Real-time Data Display**: Speed and distance updated every 500ms
- **GPS Trip Tracking**: Track your route using smartphone's GPS
- **Interactive Map**: Visualize your path on OpenStreetMap using Leaflet.js
- **Start/Stop Controls**: Easy trip management
- **Responsive Design**: Works on desktop and mobile browsers

## Hardware Requirements

- **ESP32 Development Board**
- **SSD1306 OLED Display** (128x64, I2C)
- **Hall Effect Sensor** (for wheel rotation detection)
- **Magnet** (attached to wheel spoke)

### Wiring

| Component | ESP32 Pin |
|-----------|-----------|
| Hall Sensor Signal | GPIO 4 |
| Hall Sensor VCC | 3.3V |
| Hall Sensor GND | GND |
| OLED SDA | GPIO 21 (default I2C SDA) |
| OLED SCL | GPIO 22 (default I2C SCL) |
| OLED VCC | 3.3V |
| OLED GND | GND |

## Software Requirements

- [PlatformIO](https://platformio.org/) (recommended) or Arduino IDE
- ESP32 board support
- Required libraries (automatically installed via PlatformIO):
  - Adafruit SSD1306
  - Adafruit GFX Library

## Installation & Setup

### 1. Clone the Repository
```bash
git clone https://github.com/sabiqmir/speedo.git
cd speedo
```

### 2. Configure Wi-Fi Credentials

Edit `src/main.cpp` and update the Wi-Fi credentials:

```cpp
#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"
```

### 3. Adjust Wheel Circumference

Measure your bike wheel circumference in meters and update:

```cpp
#define WHEEL_CIRCUMFERENCE 2.1  // meters
```

To measure: Use a measuring tape to measure the distance around your tire, or use the formula: `circumference = π × diameter`

### 4. Build and Upload

#### Using PlatformIO (Recommended)
```bash
# Install PlatformIO if not already installed
pip install platformio

# Build the project
pio run

# Upload to ESP32
pio run --target upload

# Monitor serial output
pio device monitor
```

#### Using Arduino IDE
1. Install ESP32 board support
2. Install required libraries (Adafruit SSD1306, Adafruit GFX)
3. Copy the contents of `src/main.cpp` to a new sketch
4. Select your ESP32 board
5. Upload

## Usage

### 1. Power On
- The ESP32 will connect to your configured Wi-Fi network
- The OLED display will show the connection status and IP address

### 2. Access Web Dashboard
- Open a web browser on your smartphone or computer
- Navigate to the IP address shown on the OLED display
- Example: `http://192.168.1.100`

### 3. Start Trip Tracking
1. Click the "Start Trip" button on the web dashboard
2. Allow browser location access when prompted
3. The map will show your current location and track your path
4. Speed and distance update in real-time

### 4. Stop Trip
- Click "Stop Trip" to end GPS tracking
- Your route remains visible on the map

## How It Works

### Speed Calculation
- Hall sensor detects each wheel rotation
- Speed is calculated based on:
  - Number of rotations per second
  - Wheel circumference
  - Converted to km/h

### Distance Tracking
- Cumulative distance based on wheel rotations
- Persists until ESP32 is reset

### GPS Tracking
- Uses browser's Geolocation API
- Works best outdoors with clear sky view
- Requires smartphone or device with GPS
- Does not drain ESP32 battery (GPS is on the client device)

## Troubleshooting

### Wi-Fi Connection Issues
- Verify SSID and password are correct
- Ensure ESP32 is within range of Wi-Fi network
- Check if network uses 2.4GHz (ESP32 doesn't support 5GHz)

### OLED Display Not Working
- Check I2C connections (SDA, SCL)
- Verify OLED address is 0x3C (common default)
- Try I2C scanner sketch to detect display

### GPS Not Working
- Ensure browser has location permission
- Use HTTPS or localhost for browser security
- GPS works best outdoors
- Some browsers require secure context for geolocation

### Speed Inaccurate
- Verify wheel circumference measurement
- Check Hall sensor alignment with magnet
- Ensure magnet passes close to sensor

## Customization

### Change Update Intervals
Edit these values in the code:
```cpp
setInterval(updateData, 500);  // Dashboard data update (ms)
```

### Modify Display Layout
The OLED display update is in the `updateDisplay()` function

### Change Web Server Port
```cpp
WebServer server(80);  // Change 80 to desired port
```

## Technical Details

- **Microcontroller**: ESP32
- **Wi-Fi Mode**: Station (STA)
- **Web Server**: AsyncWebServer on port 80
- **Display Protocol**: I2C
- **Sensor Type**: Hall Effect (Digital)
- **Map Provider**: OpenStreetMap
- **Mapping Library**: Leaflet.js 1.9.4

## License

MIT License - Feel free to modify and use for your projects

## Contributing

Contributions are welcome! Please feel free to submit a Pull Request.

## Author

Mir Sabiq Niyaz

## Acknowledgments

- Adafruit for excellent display libraries
- OpenStreetMap contributors
- Leaflet.js team