# Web Dashboard User Guide

## Accessing the Dashboard

### Step 1: Power On Your ESP32

1. Connect the ESP32 to a power source (USB or battery)
2. Wait for it to connect to Wi-Fi (OLED will show status)
3. Note the IP address displayed on the OLED screen

### Step 2: Open the Dashboard

1. On your smartphone or computer, connect to the same Wi-Fi network
2. Open a web browser (Chrome, Safari, Firefox, etc.)
3. Enter the IP address shown on the OLED
   - Example: `http://192.168.1.100`
4. The speedometer dashboard will load

## Dashboard Features

### Real-Time Data Display

The dashboard shows two main metrics that update automatically every 500ms:

- **Current Speed**: Large display in km/h
- **Total Distance**: Cumulative distance traveled in km

### GPS Trip Tracking

#### Starting a Trip

1. Click the **"Start Trip"** button
2. Your browser will ask for location permission - **Allow it**
3. Wait a few seconds for GPS to acquire your position
4. The map will center on your location
5. A red marker shows your current position
6. As you move, an orange path line will trace your route

#### During the Trip

- **Real-time tracking**: The map updates as you move
- **Path visualization**: Orange line shows your complete route
- **Point counter**: Status shows number of GPS points recorded
- **Auto-centering**: Map follows your position

#### Stopping a Trip

1. Click the **"Stop Trip"** button
2. GPS tracking stops
3. Your route remains visible on the map
4. Points recorded are displayed in the status

### Map Controls

The map is interactive:

- **Zoom**: Use +/- buttons or pinch gesture on mobile
- **Pan**: Click and drag (or swipe on mobile)
- **Reset**: Click "Start Trip" again to begin a new route

## Best Practices

### For Accurate GPS Tracking

1. **Use Outdoors**: GPS signals work best with clear sky view
2. **Wait for Lock**: Allow 5-10 seconds after starting for initial GPS lock
3. **Keep Screen Active**: Prevent phone from sleeping during tracking
4. **Stable Connection**: Maintain Wi-Fi connection to ESP32

### Battery Saving

- GPS tracking uses your phone's GPS (not ESP32)
- Stop tracking when finished to save phone battery
- You can still view speed/distance without GPS tracking

## Troubleshooting

### Location Permission Denied

**Problem**: Dashboard can't access GPS

**Solution**:
1. Check browser settings → Site permissions
2. Allow location access for the ESP32's IP address
3. Reload the page and try again

### GPS Not Acquiring Position

**Problem**: "Position unavailable" error

**Solutions**:
- Move outdoors or near a window
- Ensure phone GPS is enabled in settings
- Wait longer (first lock can take 30-60 seconds)
- Restart browser and try again

### Map Not Loading

**Problem**: Map tiles not appearing

**Solutions**:
- Check your internet connection (phone needs internet for map tiles)
- Try a different browser
- Wait a moment - tiles load progressively

### Path Not Showing

**Problem**: GPS is working but no line on map

**Solutions**:
- Move at least a few meters (need multiple points for a line)
- Check if you have minimum 2 GPS points recorded
- Zoom in/out on the map

### Connection Lost

**Problem**: Dashboard shows old data or doesn't update

**Solutions**:
- Check Wi-Fi connection on your phone
- Verify ESP32 is still powered on (check OLED)
- Check ESP32's IP address hasn't changed
- Reload the webpage

## Technical Details

### GPS Accuracy

- Typical accuracy: 5-10 meters in open areas
- Can be 20-50 meters in urban environments
- Accuracy improves as more satellites are acquired

### Update Rates

- **Speed/Distance**: Updates every 500ms from ESP32
- **GPS Position**: Updates every 1-2 seconds (browser-dependent)
- **Map Refresh**: Real-time as position updates

### Browser Compatibility

**Fully Supported**:
- Chrome (Mobile & Desktop)
- Safari (iOS & macOS)
- Firefox (Mobile & Desktop)
- Edge

**Requires HTTPS or Localhost**:
Most modern browsers require secure context (HTTPS) for geolocation. However, accessing via local IP (192.168.x.x) typically works without HTTPS.

### Data Usage

- Dashboard HTML/CSS/JS: ~15 KB (one-time download)
- Speed/Distance updates: ~50 bytes every 500ms
- Map tiles: Loaded as needed from OpenStreetMap (varies)
- GPS data: No upload to ESP32 (processed locally in browser)

## Privacy & Security

- **GPS data stays on your device**: Location is not sent to the ESP32
- **No data logging**: ESP32 doesn't record GPS coordinates
- **Local network only**: Dashboard accessible only on your Wi-Fi
- **No external tracking**: OpenStreetMap tiles are loaded directly

## Tips & Tricks

### Multiple Devices

- Multiple people can view the dashboard simultaneously
- Each device can track its own GPS path independently
- Speed/distance is shared (from ESP32 sensor)

### Save Your Route

To save a trip for later:
1. Take a screenshot of the map
2. Note start/end points and distance

### Use as Hotspot

If your phone doesn't have Wi-Fi nearby:
1. Enable mobile hotspot on your phone
2. Configure ESP32 to connect to your phone's hotspot
3. Access dashboard through phone's hotspot IP

### Mounting

For safe use while riding:
- Mount phone on handlebars with GPS view
- Or use dedicated bike computer display for OLED data
- Keep phone in pocket while GPS tracks in background
