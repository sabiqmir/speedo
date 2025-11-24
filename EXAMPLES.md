# Examples and Screenshots

## Dashboard Preview

The web dashboard provides a clean, modern interface for viewing your bike's speed and tracking your rides.

### Main Dashboard Features

**Speed and Distance Cards:**
- Large, easy-to-read speed display (km/h)
- Total distance tracker (km)
- Auto-updates every 500ms
- Beautiful gradient purple background
- Frosted glass effect cards

**Trip Controls:**
- Green "Start Trip" button to begin GPS tracking
- Red "Stop Trip" button to end tracking
- Status indicator showing tracking state and point count

**Interactive Map:**
- Full Leaflet.js powered map
- OpenStreetMap tile layer
- Orange path line showing your route
- Red marker at current position
- Zoom controls (+/-)
- Pan by dragging

## Example Use Cases

### Use Case 1: Daily Commute Tracking

```
Scenario: Track your route to work

1. Power on ESP32
2. Open dashboard on phone: http://192.168.1.100
3. Click "Start Trip" before leaving
4. Phone tracks GPS path automatically
5. ESP32 measures actual wheel rotations for accurate distance
6. View complete route on map when you arrive
7. Click "Stop Trip" to save the route
```

**Data Collected:**
- Actual distance: 5.2 km (from wheel sensor)
- Max speed: 28.5 km/h
- GPS points: 156
- Route visualization on map

### Use Case 2: Mountain Bike Trail

```
Scenario: Track your MTB ride on trails

1. Mount ESP32 on handlebar
2. Connect phone to ESP32's Wi-Fi
3. Access dashboard on phone
4. Start trip at trailhead
5. Keep phone in pocket - GPS tracks in background
6. Check speed on OLED during ride (safer than phone)
7. Review full trail route on map after ride
```

**Benefits:**
- No need to look at phone while riding
- OLED shows real-time speed from wheel sensor
- GPS tracks complete path for review later
- Works even in areas with spotty GPS signal

### Use Case 3: Group Ride Tracking

```
Scenario: Multiple riders viewing same data

Setup:
- One ESP32 on lead bike
- All riders connect to ESP32's Wi-Fi
- Each phone opens dashboard in browser

Features:
- All riders see same speed/distance from lead bike
- Each rider can track their own GPS path
- Different routes visible on each device
- Shared speed data helps maintain group pace
```

## Code Examples

### Customizing Update Interval

To change how often the dashboard refreshes speed/distance:

```javascript
// In src/main.cpp, find this line (around line 367):
setInterval(updateData, 500);  // Update every 500ms

// Change to 1000ms for slower updates:
setInterval(updateData, 1000);  // Update every 1 second

// Or 250ms for faster updates:
setInterval(updateData, 250);  // Update every 250ms
```

### Adjusting Speed Calculation

To modify debounce time or calculation:

```cpp
// In src/main.cpp, handleHallSensor function (around line 34):
void IRAM_ATTR handleHallSensor() {
  unsigned long currentTime = millis();
  if (currentTime - lastPulseTime > 50) {  // 50ms debounce
    pulseCount++;
    lastPulseTime = currentTime;
  }
}

// Increase debounce for noisy sensor:
if (currentTime - lastPulseTime > 100) {  // 100ms debounce
```

### Adding Custom Display Text

To add custom information on OLED:

```cpp
// In src/main.cpp, updateDisplay function (around line 65):
void updateDisplay() {
  display.clearDisplay();
  
  // Add your custom text here:
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("My Bike Computer");
  
  // Existing speed/distance code continues...
}
```

### Changing Map Style

To use a different map tile provider:

```javascript
// In src/main.cpp, find the tile layer definition (around line 254):
L.tileLayer('https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png', {
    attribution: '© OpenStreetMap contributors',
    maxZoom: 19
}).addTo(map);

// Change to dark mode:
L.tileLayer('https://tiles.stadiamaps.com/tiles/alidade_smooth_dark/{z}/{x}/{y}{r}.png', {
    attribution: '© Stadia Maps',
    maxZoom: 20
}).addTo(map);

// Change to satellite (requires API key):
L.tileLayer('https://server.arcgisonline.com/ArcGIS/rest/services/World_Imagery/MapServer/tile/{z}/{y}/{x}', {
    attribution: 'Tiles © Esri',
    maxZoom: 19
}).addTo(map);
```

## API Response Examples

### GET /api/data

Request:
```
GET http://192.168.1.100/api/data
```

Response:
```json
{
  "speed": 12.5,
  "distance": 3.47
}
```

**Fields:**
- `speed`: Current speed in km/h (float, 1 decimal)
- `distance`: Total distance in km (float, 2 decimals)

### JavaScript Fetch Example

```javascript
// Fetch current speed and distance
fetch('http://192.168.1.100/api/data')
  .then(response => response.json())
  .then(data => {
    console.log(`Speed: ${data.speed} km/h`);
    console.log(`Distance: ${data.distance} km`);
  })
  .catch(error => {
    console.error('Error:', error);
  });
```

### Python Example

```python
import requests
import time

ESP32_IP = "192.168.1.100"

while True:
    try:
        response = requests.get(f"http://{ESP32_IP}/api/data")
        data = response.json()
        print(f"Speed: {data['speed']} km/h, Distance: {data['distance']} km")
    except Exception as e:
        print(f"Error: {e}")
    
    time.sleep(1)  # Update every second
```

### Node.js Example

```javascript
const axios = require('axios');

const ESP32_IP = "192.168.1.100";

async function getSpeedData() {
    try {
        const response = await axios.get(`http://${ESP32_IP}/api/data`);
        const { speed, distance } = response.data;
        console.log(`Speed: ${speed} km/h, Distance: ${distance} km`);
    } catch (error) {
        console.error('Error:', error.message);
    }
}

// Poll every second
setInterval(getSpeedData, 1000);
```

## Integration Examples

### Integrating with Home Assistant

```yaml
# configuration.yaml
sensor:
  - platform: rest
    name: Bike Speed
    resource: http://192.168.1.100/api/data
    value_template: '{{ value_json.speed }}'
    unit_of_measurement: 'km/h'
    scan_interval: 1
    
  - platform: rest
    name: Bike Distance
    resource: http://192.168.1.100/api/data
    value_template: '{{ value_json.distance }}'
    unit_of_measurement: 'km'
    scan_interval: 1
```

### Logging Data to File

```bash
#!/bin/bash
# log_speed.sh - Log speed data to CSV file

ESP32_IP="192.168.1.100"
LOG_FILE="bike_data_$(date +%Y%m%d).csv"

# Create CSV header if file doesn't exist
if [ ! -f "$LOG_FILE" ]; then
    echo "timestamp,speed,distance" > "$LOG_FILE"
fi

# Log data every second
while true; do
    DATA=$(curl -s "http://${ESP32_IP}/api/data")
    SPEED=$(echo $DATA | jq -r '.speed')
    DISTANCE=$(echo $DATA | jq -r '.distance')
    TIMESTAMP=$(date +"%Y-%m-%d %H:%M:%S")
    
    echo "${TIMESTAMP},${SPEED},${DISTANCE}" >> "$LOG_FILE"
    
    sleep 1
done
```

## Performance Metrics

### Typical Performance

| Metric | Value |
|--------|-------|
| API Response Time | 5-15ms |
| Dashboard Load Time | 200-500ms |
| Speed Update Frequency | 2 Hz (every 500ms) |
| GPS Update Frequency | 1-2 Hz (browser dependent) |
| OLED Update Frequency | 4 Hz (every 250ms) |
| Minimum Detectable Speed | ~1 km/h |
| Maximum Speed Accuracy | ±0.1 km/h |

### Memory Usage

| Component | Memory |
|-----------|--------|
| Base ESP32 Firmware | ~50 KB |
| OLED Display Buffer | 1 KB |
| Web Server | ~30 KB |
| Total Flash Used | ~200 KB |
| Free Flash | ~3.8 MB |
| Free RAM | ~280 KB |

## Tips and Tricks

### Tip 1: Improve GPS Accuracy

Place phone in shirt pocket or handlebar mount with screen facing sky for best GPS reception.

### Tip 2: Battery Life

For longer battery life:
- Use power bank with auto-shutoff disabled
- Reduce OLED brightness if your display supports it
- Stop GPS tracking when not needed

### Tip 3: Multiple Magnets

For better precision at low speeds, attach 2 magnets opposite each other on the wheel. Update code:

```cpp
#define MAGNETS_PER_ROTATION 2
// Then in speed calculation, divide by MAGNETS_PER_ROTATION
```

### Tip 4: Speed Units

To change from km/h to mph, multiply by 0.621371:

```cpp
void updateDisplay() {
  // ...
  display.print(currentSpeed * 0.621371, 1);  // Convert to mph
  display.print(" mph");
}
```

### Tip 5: Testing Without Riding

Simulate wheel rotation by manually waving magnet past sensor to test calculations before mounting on bike.
