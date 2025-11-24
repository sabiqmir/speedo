#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Wi-Fi Configuration - Update these with your credentials
#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"

// OLED Display Configuration
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Hall Sensor Configuration
#define HALL_SENSOR_PIN 4
#define WHEEL_CIRCUMFERENCE 2.1  // meters (adjust based on your wheel size)
#define DEBOUNCE_DELAY 50        // milliseconds (debounce time for Hall sensor)

// Web Dashboard Configuration
#define DASHBOARD_UPDATE_INTERVAL 500  // milliseconds (how often dashboard refreshes data)
#define WIFI_CONNECTION_TIMEOUT 20     // attempts (20 × 500ms = 10 seconds)

// Speed and Distance Variables
volatile unsigned long pulseCount = 0;
volatile unsigned long lastPulseTime = 0;
unsigned long lastSpeedUpdate = 0;
float currentSpeed = 0.0;      // km/h
float totalDistance = 0.0;     // km
unsigned long lastDistanceUpdate = 0;

// Web Server
WebServer server(80);

// Hall Sensor Interrupt Handler
void IRAM_ATTR handleHallSensor() {
  unsigned long currentTime = millis();
  if (currentTime - lastPulseTime > DEBOUNCE_DELAY) {
    pulseCount++;
    lastPulseTime = currentTime;
  }
}

// Calculate Speed and Distance
void updateSpeedAndDistance() {
  unsigned long currentTime = millis();
  
  // Update speed every second
  if (currentTime - lastSpeedUpdate >= 1000) {
    unsigned long timeDiff = currentTime - lastSpeedUpdate;
    
    if (pulseCount > 0) {
      // Calculate speed: (pulses * circumference) / time * 3.6 to convert m/s to km/h
      float distanceTraveled = (pulseCount * WHEEL_CIRCUMFERENCE) / 1000.0; // km
      currentSpeed = (distanceTraveled / (timeDiff / 1000.0)) * 3600.0; // km/h
      totalDistance += distanceTraveled;
      pulseCount = 0;
    } else {
      currentSpeed = 0.0;
    }
    
    lastSpeedUpdate = currentTime;
  }
}

// Update OLED Display
void updateDisplay() {
  display.clearDisplay();
  
  // Display Speed
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.print("Speed:");
  display.setCursor(0, 20);
  display.print(currentSpeed, 1);
  display.print(" km/h");
  
  // Display Distance
  display.setTextSize(1);
  display.setCursor(0, 45);
  display.print("Dist: ");
  display.print(totalDistance, 2);
  display.print(" km");
  
  // Display IP Address if connected
  if (WiFi.status() == WL_CONNECTED) {
    display.setCursor(0, 56);
    display.print(WiFi.localIP().toString());
  }
  
  display.display();
}

// Web Server Handlers

// HTML Dashboard Page
const char* htmlPage = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>ESP32 Speedometer Dashboard</title>
    <link rel="stylesheet" href="https://unpkg.com/leaflet@1.9.4/dist/leaflet.css" />
    <script src="https://unpkg.com/leaflet@1.9.4/dist/leaflet.js"></script>
    <style>
        * {
            margin: 0;
            padding: 0;
            box-sizing: border-box;
        }
        body {
            font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            color: #fff;
            padding: 20px;
        }
        .container {
            max-width: 1200px;
            margin: 0 auto;
        }
        h1 {
            text-align: center;
            margin-bottom: 30px;
            font-size: 2.5em;
            text-shadow: 2px 2px 4px rgba(0,0,0,0.3);
        }
        .stats-container {
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(250px, 1fr));
            gap: 20px;
            margin-bottom: 20px;
        }
        .stat-card {
            background: rgba(255, 255, 255, 0.1);
            backdrop-filter: blur(10px);
            border-radius: 15px;
            padding: 30px;
            text-align: center;
            box-shadow: 0 8px 32px rgba(0, 0, 0, 0.1);
            border: 1px solid rgba(255, 255, 255, 0.2);
        }
        .stat-label {
            font-size: 1em;
            opacity: 0.8;
            margin-bottom: 10px;
        }
        .stat-value {
            font-size: 3em;
            font-weight: bold;
            line-height: 1;
        }
        .stat-unit {
            font-size: 1.2em;
            opacity: 0.9;
            margin-top: 5px;
        }
        .control-panel {
            background: rgba(255, 255, 255, 0.1);
            backdrop-filter: blur(10px);
            border-radius: 15px;
            padding: 20px;
            margin-bottom: 20px;
            box-shadow: 0 8px 32px rgba(0, 0, 0, 0.1);
            border: 1px solid rgba(255, 255, 255, 0.2);
            text-align: center;
        }
        .btn {
            padding: 15px 40px;
            font-size: 1.2em;
            border: none;
            border-radius: 10px;
            cursor: pointer;
            transition: all 0.3s;
            font-weight: bold;
            box-shadow: 0 4px 15px rgba(0, 0, 0, 0.2);
        }
        .btn-start {
            background: #4CAF50;
            color: white;
        }
        .btn-start:hover {
            background: #45a049;
            transform: translateY(-2px);
        }
        .btn-stop {
            background: #f44336;
            color: white;
        }
        .btn-stop:hover {
            background: #da190b;
            transform: translateY(-2px);
        }
        .btn:disabled {
            opacity: 0.5;
            cursor: not-allowed;
            transform: none;
        }
        #map {
            height: 500px;
            border-radius: 15px;
            box-shadow: 0 8px 32px rgba(0, 0, 0, 0.2);
            border: 2px solid rgba(255, 255, 255, 0.3);
        }
        .status-text {
            margin: 10px 0;
            font-size: 1.1em;
        }
        .error {
            color: #ff6b6b;
            background: rgba(255, 107, 107, 0.2);
            padding: 10px;
            border-radius: 5px;
            margin: 10px 0;
        }
    </style>
</head>
<body>
    <div class="container">
        <h1>🚴 ESP32 Speedometer Dashboard</h1>
        
        <div class="stats-container">
            <div class="stat-card">
                <div class="stat-label">Current Speed</div>
                <div class="stat-value" id="speed">0.0</div>
                <div class="stat-unit">km/h</div>
            </div>
            <div class="stat-card">
                <div class="stat-label">Total Distance</div>
                <div class="stat-value" id="distance">0.00</div>
                <div class="stat-unit">km</div>
            </div>
        </div>

        <div class="control-panel">
            <button id="startBtn" class="btn btn-start" onclick="startTrip()">Start Trip</button>
            <button id="stopBtn" class="btn btn-stop" onclick="stopTrip()" disabled>Stop Trip</button>
            <div class="status-text" id="status">Ready to track</div>
        </div>

        <div id="map"></div>
    </div>

    <script>
        let map;
        let polyline;
        let pathCoordinates = [];
        let watchId = null;
        let isTracking = false;
        let marker = null;

        // Initialize map
        function initMap() {
            map = L.map('map').setView([0, 0], 13);
            L.tileLayer('https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png', {
                attribution: '© OpenStreetMap contributors',
                maxZoom: 19
            }).addTo(map);
            
            polyline = L.polyline([], {
                color: '#FF4500',
                weight: 4,
                opacity: 0.8
            }).addTo(map);
        }

        // Fetch speed and distance data from ESP32
        function updateData() {
            fetch('/api/data')
                .then(response => response.json())
                .then(data => {
                    document.getElementById('speed').textContent = data.speed.toFixed(1);
                    document.getElementById('distance').textContent = data.distance.toFixed(2);
                })
                .catch(error => {
                    console.error('Error fetching data:', error);
                });
        }

        // Start GPS tracking
        function startTrip() {
            if (!navigator.geolocation) {
                document.getElementById('status').innerHTML = 
                    '<span class="error">Geolocation is not supported by your browser</span>';
                return;
            }

            document.getElementById('startBtn').disabled = true;
            document.getElementById('stopBtn').disabled = false;
            document.getElementById('status').textContent = 'Starting GPS tracking...';
            
            pathCoordinates = [];
            polyline.setLatLngs([]);
            
            watchId = navigator.geolocation.watchPosition(
                (position) => {
                    const lat = position.coords.latitude;
                    const lng = position.coords.longitude;
                    
                    // Add to path
                    pathCoordinates.push([lat, lng]);
                    polyline.setLatLngs(pathCoordinates);
                    
                    // Update or create marker
                    if (marker) {
                        marker.setLatLng([lat, lng]);
                    } else {
                        marker = L.marker([lat, lng]).addTo(map);
                    }
                    
                    // Center map on current position
                    map.setView([lat, lng], 15);
                    
                    if (!isTracking) {
                        isTracking = true;
                        document.getElementById('status').textContent = 
                            '✓ GPS tracking active - ' + pathCoordinates.length + ' points';
                    } else {
                        document.getElementById('status').textContent = 
                            '✓ GPS tracking active - ' + pathCoordinates.length + ' points';
                    }
                },
                (error) => {
                    let errorMsg = 'Error getting location: ';
                    switch(error.code) {
                        case error.PERMISSION_DENIED:
                            errorMsg += 'Permission denied';
                            break;
                        case error.POSITION_UNAVAILABLE:
                            errorMsg += 'Position unavailable';
                            break;
                        case error.TIMEOUT:
                            errorMsg += 'Request timeout';
                            break;
                        default:
                            errorMsg += 'Unknown error';
                    }
                    document.getElementById('status').innerHTML = 
                        '<span class="error">' + errorMsg + '</span>';
                    stopTrip();
                },
                {
                    enableHighAccuracy: true,
                    timeout: 5000,
                    maximumAge: 0
                }
            );
        }

        // Stop GPS tracking
        function stopTrip() {
            if (watchId !== null) {
                navigator.geolocation.clearWatch(watchId);
                watchId = null;
            }
            
            isTracking = false;
            document.getElementById('startBtn').disabled = false;
            document.getElementById('stopBtn').disabled = true;
            document.getElementById('status').textContent = 
                'Trip stopped - ' + pathCoordinates.length + ' points recorded';
        }

        // Initialize on page load
        window.onload = function() {
            initMap();
            updateData();
            setInterval(updateData, )" + String(DASHBOARD_UPDATE_INTERVAL) + R"();
        };
    </script>
</body>
</html>
)rawliteral";

void handleRoot() {
  server.send(200, "text/html", htmlPage);
}

void handleApiData() {
  String json = "{\"speed\":" + String(currentSpeed, 1) + 
                ",\"distance\":" + String(totalDistance, 2) + "}";
  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);
  Serial.println("\n\nESP32 Speedometer with Web Dashboard");
  
  // Initialize OLED Display
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 allocation failed");
    // Continue anyway, web dashboard will still work
  } else {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.println("ESP32 Speedometer");
    display.println("Initializing...");
    display.display();
  }
  
  // Setup Hall Sensor
  pinMode(HALL_SENSOR_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(HALL_SENSOR_PIN), handleHallSensor, FALLING);
  Serial.println("Hall sensor initialized on pin 4");
  
  // Connect to Wi-Fi
  Serial.print("Connecting to WiFi: ");
  Serial.println(WIFI_SSID);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("Connecting WiFi...");
  display.println(WIFI_SSID);
  display.display();
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < WIFI_CONNECTION_TIMEOUT) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi connected!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
    
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("WiFi Connected!");
    display.println();
    display.println("IP Address:");
    display.println(WiFi.localIP().toString());
    display.println();
    display.println("Open browser to");
    display.println("view dashboard");
    display.display();
    delay(3000);
  } else {
    Serial.println("\nWiFi connection failed!");
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("WiFi Failed!");
    display.println("Check credentials");
    display.display();
    delay(3000);
  }
  
  // Setup Web Server Routes
  server.on("/", handleRoot);
  server.on("/api/data", handleApiData);
  server.begin();
  Serial.println("Web server started on port 80");
  
  lastSpeedUpdate = millis();
  lastDistanceUpdate = millis();
}

void loop() {
  // Handle web server requests
  server.handleClient();
  
  // Update speed and distance calculations
  updateSpeedAndDistance();
  
  // Update OLED display every 250ms
  static unsigned long lastDisplayUpdate = 0;
  if (millis() - lastDisplayUpdate >= 250) {
    updateDisplay();
    lastDisplayUpdate = millis();
  }
}
