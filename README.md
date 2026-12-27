# ESP32 DHT11 Wi-Fi Climate Monitor

A standalone temperature and humidity monitor built with an ESP32 and DHT11 sensor. The ESP32 serves a responsive web dashboard over Wi-Fi and exposes readings through a small JSON API.

## Features

- Connects to an existing Wi-Fi network.
- Starts a fallback access point if the configured Wi-Fi connection fails.
- Reads temperature and relative humidity from a DHT11 every 2 seconds.
- Serves a responsive dashboard at `/`.
- Exposes sensor readings as JSON at `/api`.
- Runs locally on the ESP32; no cloud service is required.

## Hardware

- ESP32 development board
- DHT11 sensor (module or bare sensor)
- Jumper wires
- Optional 10 kΩ pull-up resistor (for a bare DHT11)

### Wiring

| DHT11 | ESP32 |
|---|---|
| VCC | 3.3V |
| DATA | GPIO 4 |
| GND | GND |

Many DHT11 breakout modules include a pull-up resistor. For a bare sensor, add a 10 kΩ resistor between DATA and 3.3V.

## Software requirements

1. Arduino IDE with ESP32 board support installed.
2. **DHT sensor library** by Adafruit.
3. **Adafruit Unified Sensor** library.

Install the libraries from **Sketch → Include Library → Manage Libraries**.

## Configuration and upload

1. Open `esp32-dht11-monitor.ino` in Arduino IDE.
2. Replace the Wi-Fi placeholders near the top of the sketch:

   ```cpp
   const char* WIFI_SSID = "YOUR_WIFI_NAME";
   const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
   ```

3. Select your ESP32 board and serial port.
4. Upload the sketch.
5. Open Serial Monitor at **115200 baud**.

When connected to your router, the Serial Monitor prints the ESP32's local IP address. Open that address in a browser, for example `http://192.168.1.105`.

### Fallback access point

If the router connection is not established within 15 seconds, the ESP32 starts its own access point:

| Setting | Value |
|---|---|
| SSID | `ESP32-DHT11` |
| Password | `12345678` |
| Dashboard | `http://192.168.4.1` |

Connect your phone or computer to that Wi-Fi network, then open the dashboard address.

## JSON API

Request `GET /api` to receive the latest sensor values:

```json
{
  "ok": true,
  "temperature": 23.0,
  "humidity": 45.0
}
```

- `ok` is `true` when the most recent sensor read succeeded.
- `temperature` is in degrees Celsius.
- `humidity` is relative humidity in percent.

If a sensor read fails, `ok` is `false`; the numeric fields retain the last successful values (or remain zero until the first successful read).

## Troubleshooting

- Check VCC, GND, and DATA wiring.
- Confirm the sensor data wire is connected to GPIO 4.
- For a bare DHT11, check that the DATA line has a 10 kΩ pull-up to 3.3V.
- Confirm the Adafruit DHT and Unified Sensor libraries are installed.
- Use the Serial Monitor at 115200 baud to see connection and sensor messages.
- DHT11 readings are relatively slow and low-resolution; the 2-second interval is intentional.

## License

No license has been specified yet. Add a license file if you want to grant explicit reuse permissions.
