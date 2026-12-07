
#include <WiFi.h>
#include <WebServer.h>

// Wi-Fi Access Point
const char* ssid = "Rajan_Robotics";
const char* password = "RR123456";

// Capacitive soil moisture sensor
const int SOIL_PIN = 34;

// Calibration thresholds
// Example starting values only.
// Calibrate using your own sensor.
const int DRY_THRESHOLD = 2800;
const int WET_THRESHOLD = 1800;

// Most capacitive sensors give lower readings
// when soil moisture increases.
const bool WET_IS_LOWER = true;

WebServer server(80);

int soilValue = 0;
String soilStatus = "Checking...";

unsigned long lastReadTime = 0;
const unsigned long readInterval = 1000;

const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Rajan Robotics Soil Monitor</title>
<style>
body {
  font-family: Arial, sans-serif;
  background: #eef3f8;
  text-align: center;
  padding: 18px;
}
.card {
  max-width: 420px;
  margin: auto;
  background: white;
  padding: 24px;
  border-radius: 16px;
  box-shadow: 0 3px 14px #0002;
}
h2 { color: #173765; }
.value {
  font-size: 42px;
  font-weight: bold;
  color: #0878bd;
  margin: 18px;
}
.status {
  font-size: 25px;
  font-weight: bold;
  margin: 20px;
}
.dry { color: #c47b00; }
.moist { color: #0878bd; }
.wet { color: green; }
.small { color: #666; font-size: 13px; }
.bar {
  width: 100%;
  height: 14px;
  background: #ddd;
  border-radius: 10px;
  overflow: hidden;
}
#level {
  height: 14px;
  width: 0%;
  background: #0878bd;
}
</style>
</head>
<body>
<div class="card">
  <h2>Rajan Robotics</h2>
  <h3>Smart Soil Moisture Monitor</h3>
  <hr>

  <p>Analog Sensor Reading</p>
  <div class="value" id="reading">----</div>

  <div class="bar">
    <div id="level"></div>
  </div>

  <div id="status" class="status">
    Connecting...
  </div>

  <p class="small">
    ESP32 Wi-Fi Dashboard<br>
    No Internet Required
  </p>
</div>

<script>
async function updateData() {
  try {
    const response = await fetch('/data');
    const data = await response.json();

    document.getElementById('reading').textContent =
      data.value;

    const status = document.getElementById('status');
    status.textContent = data.status;
    status.className = 'status ' + data.statusClass;

    document.getElementById('level').style.width =
      (data.value / 4095 * 100) + '%';

  } catch (error) {
    document.getElementById('status').textContent =
      'Connection lost';
  }
}

setInterval(updateData, 1000);
updateData();
</script>
</body>
</html>
)rawliteral";

// Average multiple ADC readings
int readSoilSensor() {
  long total = 0;

  for (int i = 0; i < 10; i++) {
    total += analogRead(SOIL_PIN);
    delay(5);
  }

  return total / 10;
}

// Classify soil condition
String getSoilStatus(int value) {
  if (WET_IS_LOWER) {
    if (value >= DRY_THRESHOLD) {
      return "DRY";
    } else if (value <= WET_THRESHOLD) {
      return "WET";
    } else {
      return "MOIST";
    }
  } else {
    if (value <= DRY_THRESHOLD) {
      return "DRY";
    } else if (value >= WET_THRESHOLD) {
      return "WET";
    } else {
      return "MOIST";
    }
  }
}

void updateSensor() {
  soilValue = readSoilSensor();
  soilStatus = getSoilStatus(soilValue);

  Serial.print("Soil ADC: ");
  Serial.print(soilValue);
  Serial.print(" | Condition: ");
  Serial.println(soilStatus);
}

void handleRoot() {
  server.send(200, "text/html", webpage);
}

void handleData() {
  String statusClass = "moist";

  if (soilStatus == "DRY") {
    statusClass = "dry";
  } else if (soilStatus == "WET") {
    statusClass = "wet";
  }

  String json = "{";
  json += "\"value\":" + String(soilValue) + ",";
  json += "\"status\":\"" + soilStatus + "\",";
  json += "\"statusClass\":\"" + statusClass + "\"";
  json += "}";

  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);

  analogReadResolution(12);
  analogSetPinAttenuation(SOIL_PIN, ADC_11db);
  pinMode(SOIL_PIN, INPUT);

  updateSensor();

  WiFi.softAP(ssid, password);

  Serial.println("\nWi-Fi Access Point Started");
  Serial.print("SSID: ");
  Serial.println(ssid);
  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/data", handleData);

  server.begin();
  Serial.println("Web server started");
}

void loop() {
  server.handleClient();

  if (millis() - lastReadTime >= readInterval) {
    lastReadTime = millis();
    updateSensor();
  }
}
