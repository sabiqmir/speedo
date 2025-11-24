# Hardware Setup

## Bill of Materials (BOM)

| Component | Quantity | Notes |
|-----------|----------|-------|
| ESP32 Development Board | 1 | Any ESP32 board (DevKit, NodeMCU, etc.) |
| SSD1306 OLED Display | 1 | 128x64, I2C interface, 0.96" or 1.3" |
| Hall Effect Sensor | 1 | Digital output (e.g., A3144, SS441A) |
| Neodymium Magnet | 1 | 5-10mm diameter, attach to wheel spoke |
| Jumper Wires | Several | Male-to-male or male-to-female |
| Breadboard (optional) | 1 | For prototyping |
| Power Source | 1 | USB power bank or 5V battery |
| Enclosure (optional) | 1 | To protect electronics |

## Wiring Diagram

```
ESP32 Pinout:
                                    +-------------+
                                    |    ESP32    |
                                    |             |
                    +---------------+     USB     +---------------+
                    |               |             |               |
                    |               +-------------+               |
                    |                                             |
    Hall Sensor     |                                             |    OLED Display
    +---------+     |                                             |    +---------+
    |         |     |                                             |    |         |
    | Signal  +-----+ GPIO 4                         GPIO 21 +----+----+ SDA     |
    |         |     |                                         |   |    |         |
    | VCC     +-----+ 3.3V                           GPIO 22 +----+----+ SCL     |
    |         |     |                                         |   |    |         |
    | GND     +-----+ GND                            3.3V +-------+----+ VCC     |
    |         |     |                                         |   |    |         |
    +---------+     |                                GND +--------+----+ GND     |
                    |                                         |   |    |         |
                    +-----------------------------+           |   |    +---------+
                                                  |           |   |
                                              +---+---+       |   |
                                              | Power |       |   |
                                              |  5V   +-------+   |
                                              | (USB) |           |
                                              +---+---+           |
                                                  |               |
                                                  +---------------+
```

## Detailed Connection Table

### OLED Display (SSD1306) → ESP32

| OLED Pin | ESP32 Pin | Description |
|----------|-----------|-------------|
| VCC | 3.3V | Power supply |
| GND | GND | Ground |
| SDA | GPIO 21 | I2C Data line (default) |
| SCL | GPIO 22 | I2C Clock line (default) |

**Note**: Some ESP32 boards may use different default I2C pins. Check your board's documentation.

### Hall Effect Sensor → ESP32

| Hall Sensor Pin | ESP32 Pin | Description |
|-----------------|-----------|-------------|
| VCC | 3.3V | Power supply |
| GND | GND | Ground |
| Signal/OUT | GPIO 4 | Digital output signal |

**Note**: If using a 5V Hall sensor with 5V output, add a voltage divider or use a level shifter before GPIO 4.

### Power Supply

- **Option 1**: USB power (5V) via micro-USB or USB-C on ESP32
- **Option 2**: Battery pack (5V) connected to 5V and GND pins
- **Option 3**: LiPo battery (3.7V) with proper voltage regulator

## Physical Installation

### 1. Hall Sensor Mounting

**Position on Bike Frame:**
- Mount near the front or rear wheel
- Secure to fork, chainstay, or seatstay
- Position about 2-5mm away from where magnet will pass
- Use zip ties, adhesive tape, or 3D-printed mount

**Tips:**
- Keep sensor away from brake discs and moving parts
- Ensure sensor is perpendicular to magnet's path
- Test sensor triggering before final mounting

### 2. Magnet Placement

**Attach to Wheel Spoke:**
- Position magnet on a spoke
- Align so it passes close to Hall sensor
- Secure with zip tie or adhesive
- Test by spinning wheel slowly

**Alignment Check:**
- Spin wheel and verify sensor detects each rotation
- Adjust distance if needed (closer = more reliable)
- Ensure magnet doesn't hit sensor or frame

### 3. ESP32 and OLED Placement

**Handlebar Mount:**
- Use handlebar mount or phone holder
- Position OLED for easy viewing while riding
- Protect from rain (use waterproof case if needed)
- Ensure USB cable has slack for steering

**Frame Mount:**
- Attach to top tube or down tube
- Use velcro straps or custom mount
- Position away from moving parts and water splashes

### 4. Cable Management

- Route wires along frame to avoid tangling
- Use zip ties or cable clips to secure
- Keep wires away from moving parts (wheels, pedals, chain)
- Leave slack at pivot points (handlebars, suspension)

## Assembly Steps

### Step 1: Breadboard Prototype (Recommended)

1. Place ESP32 on breadboard
2. Connect OLED display using jumper wires
3. Connect Hall sensor using jumper wires
4. Power via USB
5. Test functionality before permanent mounting

### Step 2: Verify Connections

1. Double-check all wiring against diagram
2. Ensure no short circuits
3. Verify power supply polarity
4. Check Hall sensor orientation

### Step 3: Upload Code

1. Connect ESP32 to computer via USB
2. Configure Wi-Fi credentials in code
3. Upload firmware using PlatformIO or Arduino IDE
4. Monitor serial output for errors

### Step 4: Test Functionality

**OLED Display Test:**
- Power on ESP32
- Verify OLED shows boot messages
- Check for Wi-Fi connection status
- Confirm IP address is displayed

**Hall Sensor Test:**
- Open serial monitor
- Manually trigger sensor with magnet
- Watch for pulse count increments
- Verify speed calculation works

**Web Dashboard Test:**
- Connect device to same Wi-Fi
- Access IP address in browser
- Verify dashboard loads
- Check data updates

### Step 5: Bike Installation

1. Mount Hall sensor on frame
2. Attach magnet to spoke
3. Test sensor triggering by spinning wheel
4. Mount ESP32 and OLED in accessible location
5. Secure all cables
6. Connect to power source

### Step 6: Calibration

1. Measure wheel circumference accurately
2. Update value in code if needed
3. Re-upload if changes made
4. Test ride to verify speed accuracy

## Troubleshooting Hardware

### OLED Not Displaying

**Check:**
- ☑ Power connections (VCC, GND)
- ☑ I2C connections (SDA, SCL)
- ☑ I2C address (0x3C or 0x3D)
- ☑ Contrast setting
- ☑ Library compatibility

**Fix:**
- Try I2C scanner sketch
- Swap SDA/SCL if needed
- Test with different OLED if available

### Hall Sensor Not Detecting

**Check:**
- ☑ Power to sensor (3.3V, GND)
- ☑ Signal wire connected to GPIO 4
- ☑ Magnet polarity and alignment
- ☑ Distance between sensor and magnet

**Fix:**
- Bring magnet closer (1-3mm ideal)
- Test sensor with handheld magnet
- Verify sensor LED (if present) lights up
- Check sensor is correct type (digital output)

### Inaccurate Speed Readings

**Causes:**
- Incorrect wheel circumference value
- Multiple pulses per rotation (sensor too sensitive)
- Missed pulses (magnet too far)
- Debounce timing incorrect

**Fix:**
- Re-measure wheel circumference
- Adjust sensor-magnet distance
- Modify debounce delay in code if needed

### Wi-Fi Connection Issues

**Check:**
- ☑ Correct SSID and password
- ☑ 2.4GHz Wi-Fi (not 5GHz)
- ☑ ESP32 within range
- ☑ Router allows new devices

**Fix:**
- Use serial monitor to see Wi-Fi status
- Try connecting to different network
- Reduce distance to router
- Restart ESP32

## Safety Considerations

⚠️ **Important Safety Notes:**

1. **Waterproofing**: Use waterproof enclosures for outdoor use
2. **Cable Security**: Ensure no cables can tangle in wheels or chain
3. **Distraction**: Don't check display while riding - stop safely first
4. **Power**: Use appropriate voltage levels (don't exceed 3.3V on GPIO pins)
5. **Testing**: Thoroughly test before actual rides
6. **Mounting**: Ensure all components are securely mounted

## Optional Enhancements

### Waterproof Enclosure

- Use IP65 or better rated enclosure
- Cut opening for OLED display
- Use silicone sealant around edges
- Add desiccant pack inside to prevent condensation

### Battery Operation

- Use 5V power bank for portable operation
- Or use 18650 battery with boost converter
- Add on/off switch for convenience
- Monitor battery voltage (add voltage divider to GPIO)

### Additional Sensors

- Add DHT22 for temperature/humidity
- Add BMP280 for altitude tracking
- Add accelerometer for tilt/orientation
- Add battery voltage monitoring

### Improved Mounting

- 3D print custom mounts
- Use RAM mounts for adjustability
- Create integrated enclosure for all components
- Add vibration dampening foam

## Tools Required

- Soldering iron (if making permanent connections)
- Wire strippers
- Multimeter (for testing connections)
- Zip ties or velcro straps
- Screwdriver (for some mounts)
- Drill (if creating custom mounts)
