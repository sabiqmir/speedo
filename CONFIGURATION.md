# Configuration Guide

## Wi-Fi Setup

Before uploading the code to your ESP32, you need to configure your Wi-Fi credentials.

### Step 1: Edit main.cpp

Open `src/main.cpp` and find these lines near the top:

```cpp
#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"
```

### Step 2: Replace with Your Credentials

Replace the placeholder text with your actual Wi-Fi network name and password:

```cpp
#define WIFI_SSID "MyHomeWiFi"
#define WIFI_PASSWORD "MySecurePassword123"
```

**Important Notes:**
- Use 2.4 GHz Wi-Fi (ESP32 doesn't support 5 GHz)
- Keep the quotes around the values
- Wi-Fi credentials are case-sensitive

## Wheel Circumference Calibration

Accurate speed readings require the correct wheel circumference.

### Step 1: Measure Your Wheel

Choose one of these methods:

**Method A: Direct Measurement**
1. Mark a point on your tire with chalk
2. Mark the ground at that point
3. Roll the bike one complete rotation
4. Measure the distance between the two ground marks
5. This is your wheel circumference in meters

**Method B: Calculate from Diameter**
1. Measure the wheel diameter (in meters)
2. Use the formula: `circumference = π × diameter`
3. Example: 26" wheel ≈ 0.66m diameter → 2.07m circumference

### Step 2: Update the Code

Find this line in `src/main.cpp`:

```cpp
#define WHEEL_CIRCUMFERENCE 2.1  // meters
```

Replace `2.1` with your measured value.

### Common Wheel Sizes

| Wheel Size | Approximate Circumference |
|------------|---------------------------|
| 20" (BMX) | 1.59 m |
| 24" | 1.91 m |
| 26" (MTB) | 2.07 m |
| 27.5" | 2.20 m |
| 29" (29er) | 2.32 m |
| 700c (Road) | 2.10 m |

**Note:** Tire width and pressure affect the actual circumference slightly.

## Display Configuration

The default I2C address for the SSD1306 OLED is `0x3C`.

If your display uses a different address (like `0x3D`), change this line in `src/main.cpp`:

```cpp
if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
```

to:

```cpp
if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3D)) {
```

## Troubleshooting

### Finding I2C Address

If unsure of your OLED's I2C address, upload and run an I2C scanner sketch:

```cpp
#include <Wire.h>

void setup() {
  Serial.begin(115200);
  Wire.begin();
  Serial.println("\nI2C Scanner");
}

void loop() {
  byte error, address;
  int nDevices = 0;
  
  Serial.println("Scanning...");
  for(address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    error = Wire.endTransmission();
    
    if (error == 0) {
      Serial.print("I2C device found at address 0x");
      if (address < 16) Serial.print("0");
      Serial.println(address, HEX);
      nDevices++;
    }
  }
  
  if (nDevices == 0)
    Serial.println("No I2C devices found\n");
  else
    Serial.println("done\n");
    
  delay(5000);
}
```

### Verifying Wi-Fi Connection

Monitor the serial output (115200 baud) to see:
- Wi-Fi connection status
- Assigned IP address
- Web server startup messages

```bash
pio device monitor
```
