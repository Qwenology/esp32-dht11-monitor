#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>

// ---------- WiFi SETTINGS ----------
const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// Fallback access point
const char* AP_SSID = "ESP32-DHT11";
const char* AP_PASSWORD = "12345678";

// ---------- DHT11 SETTINGS ----------
#define DHTPIN 4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);
WebServer server(80);

// Sensor values
float temperature = 0;
float humidity = 0;
bool sensorOK = false;

unsigned long lastRead = 0;
const unsigned long READ_INTERVAL = 2000;

// ---------- WEB PAGE ----------
const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>ESP32 Climate Monitor</title>
<style>
body {
  margin: 0;
  font-family: Arial, sans-serif;
  background: #101827;
  color: white;
  text-align: center;
}
header {
  padding: 25px;
  background: #17243a;
}
h1 { margin: 0; color: #55c8ff; }
.container {
  display: flex;
  justify-content: center;
  flex-wrap: wrap;
  gap: 20px;
  padding: 30px 15px;
}
.card {
  background: #1d2c43;
  border-radius: 18px;
  padding: 30px;
  width: 220px;
  box-shadow: 0 5px 20px #0005;
}
.value {
  font-size: 55px;
  font-weight: bold;
  margin: 20px 0;
}
.temp { color: #ff9b54; }
.hum { color: #55c8ff; }
.status {
  color: #aab8ca;
  padding: 15px;
}
.footer {
  color: #8797aa;
  font-size: 13px;
}
</style>
</head>
<body>
<header>
  <h1>ESP32 Climate Monitor</h1>
  <p>Temperature &amp; Humidity Dashboard</p>
</header>
<div class="container">
  <div class="card">
    <h2>Temperature</h2>
    <div class="value temp"><span id="temp">--</span>°C</div>
    <p>Room temperature</p>
  </div>
  <div class="card">
    <h2>Humidity</h2>
    <div class="value hum"><span id="hum">--</span>%</div>
    <p>Relative humidity</p>
  </div>
</div>
<div class="status" id="status">Connecting to sensor...</div>
<div class="footer">ESP32 + DHT11 | Automatic update every 2 seconds</div>
<script>
async function updateData() {
  try {
    const response = await fetch('/api');
    if (!response.ok) throw new Error('HTTP error');
    const data = await response.json();
    if (!data.ok) throw new Error('Sensor read failed');
    document.getElementById('temp').textContent = data.temperature.toFixed(1);
    document.getElementById('hum').textContent = data.humidity.toFixed(1);
    document.getElementById('status').textContent =
      'Sensor connected | Last update: ' + new Date().toLocaleTimeString();
  } catch (error) {
    document.getElementById('status').textContent =
      'Waiting for valid sensor reading...';
  }
}
updateData();
setInterval(updateData, 2000);
</script>
</body>
</html>
)rawliteral";

// ---------- SENSOR READING ----------
void readSensor() {
  const unsigned long now = millis();

  if (now - lastRead >= READ_INTERVAL) {
    lastRead = now;

    const float h = dht.readHumidity();
    const float t = dht.readTemperature();

    if (!isnan(h) && !isnan(t)) {
      humidity = h;
      temperature = t;
      sensorOK = true;
    } else {
      sensorOK = false;
      Serial.println("DHT11 reading failed!");
    }

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.print(" C | Humidity: ");
    Serial.print(humidity);
    Serial.println(" %");
  }
}

// ---------- WEB HANDLERS ----------
void handleRoot() {
  server.send_P(200, "text/html", INDEX_HTML);
}

void handleAPI() {
  String json = "{";
  json += "\"ok\":";
  json += sensorOK ? "true" : "false";
  json += ",\"temperature\":";
  json += String(temperature, 1);
  json += ",\"humidity\":";
  json += String(humidity, 1);
  json += "}";

  server.send(200, "application/json", json);
}

void handleNotFound() {
  server.send(404, "text/plain", "Page not found");
}

// ---------- SETUP ----------
void setup() {
  Serial.begin(115200);
  dht.begin();
  delay(2000);

  Serial.println();
  Serial.println("ESP32 DHT11 Monitor");

  // Connect to WiFi
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("Connecting to WiFi");
  const unsigned long start = millis();

  while (WiFi.status() != WL_CONNECTED &&
         millis() - start < 15000) {
    delay(500);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi connected!");
    Serial.print("Dashboard IP: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\nWiFi connection failed!");
    Serial.println("Starting Access Point...");

    WiFi.disconnect();
    WiFi.mode(WIFI_AP);
    WiFi.softAP(AP_SSID, AP_PASSWORD);

    Serial.print("Connect to WiFi: ");
    Serial.println(AP_SSID);
    Serial.print("Dashboard IP: ");
    Serial.println(WiFi.softAPIP());
  }

  server.on("/", handleRoot);
  server.on("/api", handleAPI);
  server.onNotFound(handleNotFound);
  server.begin();

  Serial.println("Web server started!");

  // Initial sensor reading
  readSensor();
}

// ---------- MAIN LOOP ----------
void loop() {
  server.handleClient();
  readSensor();
}
