# ESP32 Flame Sensor Monitor (KY-026)

A real-time flame detection and monitoring system built with ESP32 and KY-026 flame sensor module. Features a responsive web interface with live sensor data visualization, WiFi configuration management, and detailed board diagnostics.

![ESP32](https://img.shields.io/badge/ESP32-Development-blue)
![PlatformIO](https://img.shields.io/badge/PlatformIO-Compatible-orange)
![License](https://img.shields.io/badge/License-MIT-green)

## 📋 Features

### 🔥 Flame Detection
- **Dual sensor readings**: Analog (A0) and Digital (D0) outputs
- **Real-time monitoring**: Updates every 300ms
- **Visual indicators**: Color-coded status cards and animations
- **Alarm control**: Manual or automatic alarm activation
- **History tracking**: 50-sample buffer for trend analysis

### 🌐 Web Interface
- **Responsive design**: Works on desktop, tablet, and mobile
- **Real-time charts**: Interactive Chart.js visualization
- **Multi-tab interface**: 
  - 🔥 Monitoring - Live sensor data and controls
  - 📡 WiFi - Network configuration management
  - 📋 Board Info - Detailed ESP32 diagnostics
- **Auto-refresh**: Automatic data updates without page reload

### 📡 WiFi Management
- **Dual mode**: WiFi Client or Access Point
- **Persistent storage**: Credentials saved in EEPROM
- **Auto-reconnect**: Automatic reconnection on startup
- **Web configuration**: Easy setup through web interface
- **Fallback AP mode**: Automatic AP when WiFi fails

### 🔧 Hardware Monitoring
- **Chip information**: Model, revision, CPU cores, frequency
- **Memory stats**: Flash, PSRAM, heap usage
- **System details**: SDK version, MAC address, uptime
- **Reset reason**: Last reset cause detection
- **Sketch info**: Program size and MD5 hash

## 🛠️ Hardware Requirements

### Components
- **ESP32 Development Board** (any variant)
- **KY-026 Flame Sensor Module**
- **LED** (optional, for alarm indication)
- **Jumper wires**
- **USB cable** for programming

### Pin Connections

| Component | ESP32 Pin | Description |
|-----------|-----------|-------------|
| KY-026 A0 | GPIO 34 | Analog output (ADC1_CH6) |
| KY-026 D0 | GPIO 32 | Digital output (flame detected when LOW) |
| KY-026 VCC | 3.3V | Power supply |
| KY-026 GND | GND | Ground |
| Alarm Output | GPIO 23 | LED/Relay control |
| Heartbeat LED | GPIO 18 | Status indicator |

> ⚠️ **Important**: GPIO 34 is used because it's part of ADC1, which is compatible with WiFi. ADC2 pins cannot be used when WiFi is active.

## 💻 Software Requirements

### Development Environment
- [PlatformIO](https://platformio.org/) (recommended)
- Arduino IDE 2.x (alternative)

### Dependencies
- **Arduino Framework** for ESP32
- **WiFi** library (built-in)
- **WebServer** library (built-in)
- **Preferences** library (built-in)
- **FreeRTOS** (built-in)
- **Chart.js** (CDN - loaded from web)

### Custom Libraries (included)
- `WiFiWebManager` - WiFi and web server management
- `WebPages.h` - HTML/CSS/JavaScript web interface

## 📦 Installation

### 1. Clone the Repository
```bash
git clone https://github.com/SimedruF/ESP32_FlameSensor.git
cd ESP32_FlameSensor
```

### 2. Open in PlatformIO
```bash
# Open with VS Code + PlatformIO
code .

# Or use PlatformIO CLI
pio run
```

### 3. Configure Upload Port (if needed)
Edit `platformio.ini`:
```ini
upload_port = /dev/ttyUSB0    # Linux/Mac
# upload_port = COM3           # Windows
```

### 4. Build and Upload
```bash
# Compile the project
pio run

# Upload to ESP32
pio run --target upload

# Open serial monitor
pio device monitor
```

## 🚀 Usage

### First Boot - WiFi Setup
1. **Power on** the ESP32
2. The device will start in **Access Point mode**:
   - SSID: `ESP32_FlameSensor`
   - Password: `12345678`
3. **Connect** to the AP with your phone/laptop
4. **Open browser** and go to: `http://192.168.4.1`
5. Navigate to **📡 WiFi** tab
6. Enter your **WiFi credentials** and save
7. ESP32 will **restart** and connect to your network

### Normal Operation
1. **Find ESP32 IP** in serial monitor or router's DHCP list
2. **Access web interface**: `http://[ESP32_IP]`
3. **Monitor flame sensor** in real-time
4. **Control alarm** manually from web interface
5. **View board info** in the Board Info tab

### Sensor Calibration
The KY-026 module has an adjustable **potentiometer** for sensitivity:
- **Clockwise**: Less sensitive (detects only intense flames)
- **Counter-clockwise**: More sensitive (may trigger on hot surfaces)

**Calibration procedure**:
1. Keep sensor away from heat sources
2. Adjust potentiometer until D0 LED **turns OFF**
3. Test with a lighter/candle flame
4. Fine-tune until it triggers only on real flames

## 📊 Web Interface

### Monitoring Tab (🔥)
- **Live sensor readings**: A0 analog value (0-4095) and D0 digital state
- **Visual status indicator**: Animated flame detector with color coding
- **Real-time chart**: Last 50 analog readings visualization
- **Alarm controls**: Activate/deactivate alarm output
- **Auto-update**: Data refreshes every 300ms

### WiFi Tab (📡)
- **Connection status**: Current WiFi state and IP address
- **Network configuration**: SSID and password input
- **Save credentials**: Persistent storage in EEPROM
- **Clear config**: Reset WiFi settings
- **Auto-restart**: Automatic reboot after saving

### Board Info Tab (📋)
- **Chip details**: Model, revision, CPU cores, frequency
- **Memory information**: Flash size, PSRAM, heap usage
- **System data**: SDK version, MAC address, uptime
- **Program info**: Sketch size, free space, MD5 hash
- **One-click refresh**: Test button to reload all data

## 🔌 API Endpoints

### GET `/`
Returns the main HTML page

### GET `/data`
Returns current sensor data (JSON)
```json
{
  "flame_a0": 1234,
  "flame_detected": false,
  "alarm": false,
  "history": [3012, 3045, 2987, ...]
}
```

### GET `/api/status`
Returns complete system status (JSON)
```json
{
  "device": "esp32-flame-sensor",
  "ip": "192.168.1.100",
  "flame_a0": 1234,
  "flame_d0": false,
  "flame_detected": false,
  "alarm": false,
  "uptime_ms": 123456
}
```

### GET `/api/alarm?state=<0|1>`
Control alarm output
- `state=1`: Activate alarm
- `state=0`: Deactivate alarm

### GET `/api/board_info`
Returns detailed ESP32 board information (JSON)
```json
{
  "chip_model": "ESP32",
  "chip_revision": 1,
  "cpu_cores": 2,
  "cpu_freq": 240,
  "flash_size": 4194304,
  "free_heap": 234567,
  ...
}
```

### POST `/wifi_config`
Configure WiFi credentials
- Body: `ssid=YourNetwork&password=YourPassword`

### GET `/wifi_clear`
Clear saved WiFi credentials

### GET `/wifi_status`
Returns WiFi connection status

## 📁 Project Structure

```
ESP32_FlameSensor/
├── src/
│   └── main.cpp              # Main application code
├── include/
│   └── WebPages.h            # Web interface HTML/CSS/JS
├── lib/
│   └── WiFiWebManager/       # WiFi & WebServer management
│       ├── WiFiWebManager.h
│       └── WiFiWebManager.cpp
├── platformio.ini            # PlatformIO configuration
└── README.md                 # This file
```

## ⚙️ Configuration

### Sensor Thresholds
Edit in `src/main.cpp`:
```cpp
// Example: More strict flame detection
bool isRealFlame = (digitalValue && analogValue < 2000);
```

### Update Intervals
```cpp
// Sensor reading interval
vTaskDelay(pdMS_TO_TICKS(200));  // 200ms

// Web update interval (in JavaScript)
setInterval(updateData, 300);    // 300ms
```

### Access Point Credentials
```cpp
WiFiWebManager wifiManager("ESP32_FlameSensor", "12345678");
```

## 🔍 Troubleshooting

### ESP32 doesn't connect to WiFi
- Check SSID and password are correct
- Verify router is on 2.4GHz (ESP32 doesn't support 5GHz)
- Look for IP address in serial monitor
- Reset WiFi config and try again

### ADC2 Error Message
If you see `ESP_ERR_TIMEOUT: ADC2 is in use by Wi-Fi`:
- Make sure you're using GPIO 34 (ADC1)
- ADC2 pins (GPIO 0, 2, 4, 12-15, 25-27) cannot be used with WiFi

### Sensor Not Detecting Flames
- Check wiring connections
- Adjust potentiometer on KY-026 module
- Test with a lighter/candle at 10-20cm distance
- Verify A0 value changes in web interface

### Web Interface Not Loading
- Check ESP32 IP address in serial monitor
- Verify you're connected to same network
- Try accessing via AP mode (192.168.4.1)
- Check firewall settings

## 🎯 Sensor Characteristics

### KY-026 Flame Sensor
- **Detection range**: 760nm - 1100nm (infrared)
- **Detection angle**: ~60 degrees
- **Detection distance**: 80cm - 100cm
- **Operating voltage**: 3.3V - 5V
- **Outputs**: 
  - A0: Analog (0-4095 on ESP32)
  - D0: Digital (LOW when flame detected)

### Typical A0 Values
- **No flame**: 3000-4095
- **Flame at 20-30cm**: 500-2000
- **Flame at 10cm**: 100-500
- **Very intense flame**: 0-100

> 📝 **Note**: Lower A0 values indicate stronger infrared radiation (stronger flame)

## 🤝 Contributing

Contributions are welcome! Please feel free to submit a Pull Request.

1. Fork the repository
2. Create your feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit your changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to the branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

## 📝 License

This project is licensed under the MIT License - see the LICENSE file for details.

## 👨‍💻 Author

**SimedruF**
- GitHub: [@SimedruF](https://github.com/SimedruF)

## 🙏 Acknowledgments

- ESP32 Arduino Core team
- PlatformIO developers
- Chart.js library
- KY-026 sensor module community

## 📚 References

- [ESP32 Documentation](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/)
- [KY-026 Datasheet](https://arduinomodules.info/ky-026-flame-sensor-module/)
- [PlatformIO Documentation](https://docs.platformio.org/)
- [ESP32 ADC Limitations](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/peripherals/adc.html#adc-limitations)

---

**⭐ If this project helped you, please consider giving it a star!**
