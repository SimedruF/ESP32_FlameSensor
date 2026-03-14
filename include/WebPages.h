#ifndef WEBPAGES_H
#define WEBPAGES_H

#include <Arduino.h>

// HTML page with real-time flame sensor monitoring and WiFi configuration
const char htmlPage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="ro">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>ESP32 Senzor Flacără KY-026</title>
    <script src="https://cdn.jsdelivr.net/npm/chart.js@4.4.0/dist/chart.umd.min.js"></script>
    <style>
        * { margin: 0; padding: 0; box-sizing: border-box; }
        body {
            font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
            background: linear-gradient(135deg, #1e293b 0%, #0f172a 100%);
            min-height: 100vh;
            padding: 20px;
        }
        .container {
            max-width: 1000px;
            margin: 0 auto;
            background: white;
            border-radius: 15px;
            box-shadow: 0 20px 60px rgba(0,0,0,0.3);
            padding: 30px;
        }
        h1 {
            color: #dc2626;
            text-align: center;
            margin-bottom: 10px;
            font-size: 2.2em;
        }
        .subtitle {
            text-align: center;
            color: #666;
            margin-bottom: 30px;
            font-size: 0.9em;
        }
        .status-card {
            background: linear-gradient(135deg, #f59e0b 0%, #dc2626 100%);
            color: white;
            padding: 25px;
            border-radius: 12px;
            margin-bottom: 25px;
            display: flex;
            justify-content: space-around;
            align-items: center;
            flex-wrap: wrap;
        }
        .status-card.safe {
            background: linear-gradient(135deg, #10b981 0%, #059669 100%);
        }
        .status-item {
            text-align: center;
            padding: 10px;
        }
        .status-label {
            font-size: 0.85em;
            opacity: 0.9;
            margin-bottom: 5px;
        }
        .status-value {
            font-size: 2em;
            font-weight: bold;
        }
        .flame-indicator {
            width: 80px;
            height: 80px;
            border-radius: 50%;
            margin: 0 auto;
            display: flex;
            align-items: center;
            justify-content: center;
            font-size: 2.5em;
            transition: all 0.3s;
        }
        .flame-active {
            background: #dc2626;
            box-shadow: 0 0 30px rgba(220, 38, 38, 0.8);
            animation: pulse 1s infinite;
        }
        .flame-inactive {
            background: #10b981;
            box-shadow: 0 0 20px rgba(16, 185, 129, 0.3);
        }
        @keyframes pulse {
            0%, 100% { transform: scale(1); box-shadow: 0 0 30px rgba(220, 38, 38, 0.8); }
            50% { transform: scale(1.05); box-shadow: 0 0 50px rgba(239, 68, 68, 1); }
        }
        .chart-container {
            position: relative;
            height: 350px;
            margin: 25px 0;
            background: #f8fafc;
            border-radius: 12px;
            padding: 20px;
        }
        .control-section {
            background: #f1f5f9;
            padding: 20px;
            border-radius: 12px;
            margin: 20px 0;
        }
        .alarm-button {
            width: 100%;
            padding: 15px;
            font-size: 1.1em;
            font-weight: bold;
            border: none;
            border-radius: 8px;
            cursor: pointer;
            transition: all 0.3s;
            margin: 5px 0;
        }
        .alarm-on {
            background: #dc2626;
            color: white;
        }
        .alarm-on:hover {
            background: #991b1b;
        }
        .alarm-off {
            background: #64748b;
            color: white;
        }
        .alarm-off:hover {
            background: #475569;
        }
        .tabs {
            display: flex;
            gap: 10px;
            margin-bottom: 20px;
            border-bottom: 2px solid #e5e7eb;
        }
        .tab-button {
            padding: 12px 24px;
            background: none;
            border: none;
            border-bottom: 3px solid transparent;
            cursor: pointer;
            font-weight: 600;
            color: #64748b;
            transition: all 0.3s;
        }
        .tab-button.active {
            color: #dc2626;
            border-bottom-color: #dc2626;
        }
        .tab-button:hover {
            color: #dc2626;
        }
        .tab-content {
            display: none;
        }
        .tab-content.active {
            display: block;
        }
        .form-group {
            margin-bottom: 15px;
        }
        .form-label {
            display: block;
            margin-bottom: 5px;
            font-weight: 600;
            color: #1e293b;
        }
        .form-input {
            width: 100%;
            padding: 10px;
            border: 2px solid #e5e7eb;
            border-radius: 8px;
            font-size: 1em;
        }
        .form-input:focus {
            outline: none;
            border-color: #667eea;
        }
        .btn {
            padding: 12px 24px;
            border: none;
            border-radius: 8px;
            font-weight: bold;
            cursor: pointer;
            font-size: 1em;
        }
        .btn-primary {
            background: #667eea;
            color: white;
        }
        .btn-danger {
            background: #ef4444;
            color: white;
        }
        .wifi-status {
            padding: 15px;
            border-radius: 8px;
            margin-bottom: 20px;
            font-weight: 600;
        }
        .wifi-connected {
            background: #d1fae5;
            color: #065f46;
        }
        .wifi-disconnected {
            background: #fee2e2;
            color: #991b1b;
        }
        .info-box {
            background: #f0f9ff;
            border-left: 4px solid #667eea;
            padding: 15px;
            border-radius: 8px;
            margin-top: 20px;
        }
        .footer {
            text-align: center;
            margin-top: 20px;
            color: #64748b;
            font-size: 0.85em;
        }
    </style>
</head>
<body>
    <div class="container">
        <h1>� Monitor Flacără KY-026</h1>
        <p class="subtitle">ESP32 - Monitorizare în timp real</p>
        
        <!-- Tabs -->
        <div class="tabs">
            <button class="tab-button active" onclick="switchTab('monitor')">🔥 Monitorizare</button>
            <button class="tab-button" onclick="switchTab('wifi')">📡 WiFi</button>
            <button class="tab-button" onclick="switchTab('board')">📋 Info Placă</button>
        </div>
        
        <!-- Monitor Tab -->
        <div id="monitor-tab" class="tab-content active">
            <!-- Status Card -->
            <div class="status-card safe" id="statusCard">
                <div class="status-item">
                    <div class="status-label">Status Senzor</div>
                    <div class="flame-indicator flame-inactive" id="indicator">
                        ✓
                    </div>
                    <div style="margin-top: 10px; font-size: 1.2em;" id="statusText">Fără flacără</div>
                </div>
                <div class="status-item">
                    <div class="status-label">A0 Analog</div>
                    <div class="status-value" id="analogValue">0</div>
                    <div style="font-size: 0.8em; margin-top: 5px;" id="analogPercent">0%</div>
                </div>
                <div class="status-item">
                    <div class="status-label">D0 Digital</div>
                    <div class="status-value" id="digitalValue">-</div>
                </div>
                <div class="status-item">
                    <div class="status-label">Alarmă</div>
                    <div class="status-value" id="alarmStatus">OFF</div>
                </div>
            </div>
            
            <!-- Chart -->
            <div class="chart-container">
                <canvas id="flameChart"></canvas>
            </div>
            
            <!-- Alarm Control -->
            <div class="control-section">
                <h3 style="margin-bottom: 15px; color: #1e293b;">⚙️ Control Alarmă</h3>
                <button class="alarm-button alarm-on" onclick="setAlarm(1)">
                    🔔 Activează Alarma
                </button>
                <button class="alarm-button alarm-off" onclick="setAlarm(0)">
                    🔕 Dezactivează Alarma
                </button>
            </div>
            
            <div class="info-box">
                <strong>ℹ️ Informații:</strong>
                <ul style="margin-left: 20px; margin-top: 10px; line-height: 1.8;">
                    <li>Senzor: KY-026 Flame Detection Module</li>
                    <li>A0 (Analog) -> GPIO34: Intensitate flacără (0-4095)</li>
                    <li>D0 (Digital) -> GPIO32: Detectare ON/OFF</li>
                    <li>Alarmă -> GPIO23: Ieșire control</li>
                    <li>Actualizare: la fiecare 300ms</li>
                    <li>⚠️ Valori A0 mai mici = flacără mai intensă</li>
                </ul>
            </div>
        </div>
        
        <!-- WiFi Configuration Tab -->
        <div id="wifi-tab" class="tab-content">
            <div id="wifiStatus" class="wifi-status wifi-disconnected">
                Mod: Access Point | IP: <span id="currentIP">-</span>
            </div>
            
            <h3 style="margin-bottom: 15px; color: #1e293b;">Conectare la WiFi</h3>
            <p style="margin-bottom: 20px; color: #64748b;">Configurează ESP32 să se conecteze la rețeaua ta WiFi.</p>
            
            <div class="form-group">
                <label class="form-label">SSID (Nume rețea WiFi)</label>
                <input type="text" id="wifiSSID" class="form-input" placeholder="Nume rețea WiFi">
            </div>
            
            <div class="form-group">
                <label class="form-label">Parolă WiFi</label>
                <input type="password" id="wifiPassword" class="form-input" placeholder="Parolă WiFi">
            </div>
            
            <div style="display: flex; gap: 10px; margin-top: 20px;">
                <button onclick="saveWiFiConfig()" class="btn btn-primary" style="flex: 1;">
                    💾 Salvează și conectează
                </button>
                <button onclick="clearWiFiConfig()" class="btn btn-danger">
                    🗑️ Șterge
                </button>
            </div>
            
            <div id="wifiMessage" style="margin-top: 15px; padding: 10px; border-radius: 8px; text-align: center; display: none;"></div>
            
            <div class="info-box">
                <h4 style="margin-bottom: 10px; color: #1e293b;">ℹ️ Informații</h4>
                <ul style="margin-left: 20px; line-height: 1.8; color: #64748b;">
                    <li>Configurația este salvată în EEPROM</li>
                    <li>ESP32 va încerca conectarea la pornire</li>
                    <li>Dacă nu reușește, va activa Access Point</li>
                    <li>Access Point: <strong>ESP32_FlameSensor</strong> / <strong>12345678</strong></li>
                </ul>
            </div>
        </div>

        <!-- Board Info Tab -->
        <div id="board-tab" class="tab-content">
            <h3 style="margin-bottom: 15px; color: #1e293b;">📋 Informații Placă ESP32</h3>
            
            <div style="text-align: center; margin-bottom: 20px;">
                <button onclick="refreshBoardInfo()" class="btn btn-primary" style="padding: 12px 30px; font-size: 1.1em;">
                    🔄 Test și Reîmprospătează Date
                </button>
            </div>
            
            <div id="boardInfoLoading" style="text-align: center; padding: 20px; display: none;">
                <div style="font-size: 2em;">⏳</div>
                <p>Se încarcă informațiile...</p>
            </div>
            
            <div id="boardInfoContent" style="display: none;">
                <!-- Chip Information -->
                <div style="background: linear-gradient(135deg, #667eea 0%, #764ba2 100%); color: white; padding: 20px; border-radius: 12px; margin-bottom: 20px;">
                    <h4 style="margin-bottom: 15px; font-size: 1.3em;">🔧 Informații Chip</h4>
                    <div style="display: grid; grid-template-columns: repeat(auto-fit, minmax(200px, 1fr)); gap: 15px;">
                        <div>
                            <div style="opacity: 0.9; font-size: 0.85em;">Model Chip</div>
                            <div style="font-size: 1.3em; font-weight: bold;" id="chipModel">-</div>
                        </div>
                        <div>
                            <div style="opacity: 0.9; font-size: 0.85em;">Revizie Chip</div>
                            <div style="font-size: 1.3em; font-weight: bold;" id="chipRevision">-</div>
                        </div>
                        <div>
                            <div style="opacity: 0.9; font-size: 0.85em;">Nuclee CPU</div>
                            <div style="font-size: 1.3em; font-weight: bold;" id="cpuCores">-</div>
                        </div>
                        <div>
                            <div style="opacity: 0.9; font-size: 0.85em;">Frecvență CPU</div>
                            <div style="font-size: 1.3em; font-weight: bold;" id="cpuFreq">-</div>
                        </div>
                    </div>
                </div>
                
                <!-- Memory Information -->
                <div style="background: linear-gradient(135deg, #f093fb 0%, #f5576c 100%); color: white; padding: 20px; border-radius: 12px; margin-bottom: 20px;">
                    <h4 style="margin-bottom: 15px; font-size: 1.3em;">💾 Memorie</h4>
                    <div style="display: grid; grid-template-columns: repeat(auto-fit, minmax(200px, 1fr)); gap: 15px;">
                        <div>
                            <div style="opacity: 0.9; font-size: 0.85em;">Flash Size</div>
                            <div style="font-size: 1.3em; font-weight: bold;" id="flashSize">-</div>
                        </div>
                        <div>
                            <div style="opacity: 0.9; font-size: 0.85em;">PSRAM Size</div>
                            <div style="font-size: 1.3em; font-weight: bold;" id="psramSize">-</div>
                        </div>
                        <div>
                            <div style="opacity: 0.9; font-size: 0.85em;">Heap Liber</div>
                            <div style="font-size: 1.3em; font-weight: bold;" id="freeHeap">-</div>
                        </div>
                        <div>
                            <div style="opacity: 0.9; font-size: 0.85em;">Heap Min Liber</div>
                            <div style="font-size: 1.3em; font-weight: bold;" id="minFreeHeap">-</div>
                        </div>
                    </div>
                </div>
                
                <!-- System Information -->
                <div style="background: linear-gradient(135deg, #4facfe 0%, #00f2fe 100%); color: white; padding: 20px; border-radius: 12px; margin-bottom: 20px;">
                    <h4 style="margin-bottom: 15px; font-size: 1.3em;">⚙️ Sistem</h4>
                    <div style="display: grid; grid-template-columns: repeat(auto-fit, minmax(200px, 1fr)); gap: 15px;">
                        <div>
                            <div style="opacity: 0.9; font-size: 0.85em;">SDK Version</div>
                            <div style="font-size: 1em; font-weight: bold;" id="sdkVersion">-</div>
                        </div>
                        <div>
                            <div style="opacity: 0.9; font-size: 0.85em;">MAC Address</div>
                            <div style="font-size: 1em; font-weight: bold;" id="macAddress">-</div>
                        </div>
                        <div>
                            <div style="opacity: 0.9; font-size: 0.85em;">Uptime</div>
                            <div style="font-size: 1.3em; font-weight: bold;" id="uptime">-</div>
                        </div>
                        <div>
                            <div style="opacity: 0.9; font-size: 0.85em;">Reset Reason</div>
                            <div style="font-size: 0.9em; font-weight: bold;" id="resetReason">-</div>
                        </div>
                    </div>
                </div>
                
                <!-- Sketch Information -->
                <div style="background: linear-gradient(135deg, #fa709a 0%, #fee140 100%); color: white; padding: 20px; border-radius: 12px;">
                    <h4 style="margin-bottom: 15px; font-size: 1.3em;">📦 Program</h4>
                    <div style="display: grid; grid-template-columns: repeat(auto-fit, minmax(200px, 1fr)); gap: 15px;">
                        <div>
                            <div style="opacity: 0.9; font-size: 0.85em;">Sketch Size</div>
                            <div style="font-size: 1.3em; font-weight: bold;" id="sketchSize">-</div>
                        </div>
                        <div>
                            <div style="opacity: 0.9; font-size: 0.85em;">Free Sketch Space</div>
                            <div style="font-size: 1.3em; font-weight: bold;" id="freeSketchSpace">-</div>
                        </div>
                        <div>
                            <div style="opacity: 0.9; font-size: 0.85em;">Sketch MD5</div>
                            <div style="font-size: 0.8em; font-weight: bold; word-break: break-all;" id="sketchMD5">-</div>
                        </div>
                    </div>
                </div>
            </div>
            
            <div class="info-box" style="margin-top: 20px;">
                <h4 style="margin-bottom: 10px; color: #1e293b;">ℹ️ Despre Test</h4>
                <p style="line-height: 1.8; color: #64748b;">
                    Butonul de test colectează informații detaliate despre placa ESP32 conectată, 
                    inclusiv modelul chipului, memoria disponibilă, frecvența CPU și alte detalii tehnice.
                    Aceste date sunt utile pentru diagnosticare și optimizare.
                </p>
            </div>
        </div>

        <div class="footer">
            ESP32 + KY-026 Flame Sensor
        </div>
    </div>

    <script>
        // Chart.js configuration for flame sensor analog data
        const ctx = document.getElementById('flameChart').getContext('2d');
        const chart = new Chart(ctx, {
            type: 'line',
            data: {
                labels: [],
                datasets: [{
                    label: 'Intensitate Flacără (A0)',
                    data: [],
                    borderColor: '#dc2626',
                    backgroundColor: 'rgba(220, 38, 38, 0.1)',
                    borderWidth: 2,
                    fill: true,
                    tension: 0.1,
                    pointRadius: 2,
                    pointHoverRadius: 4
                }]
            },
            options: {
                responsive: true,
                maintainAspectRatio: false,
                animation: {
                    duration: 0 // Disable animation for real-time update
                },
                scales: {
                    y: {
                        beginAtZero: true,
                        max: 4095,
                        ticks: {
                            stepSize: 500
                        },
                        grid: {
                            color: 'rgba(0, 0, 0, 0.05)'
                        },
                        title: {
                            display: true,
                            text: 'Valoare ADC (mai mic = mai intens)'
                        }
                    },
                    x: {
                        display: true,
                        title: {
                            display: true,
                            text: 'Timp (sample-uri recente)'
                        }
                    }
                },
                plugins: {
                    legend: {
                        display: true,
                        position: 'top'
                    },
                    tooltip: {
                        callbacks: {
                            label: function(context) {
                                const val = context.parsed.y;
                                const percent = Math.round((val / 4095) * 100);
                                return 'A0: ' + val + ' (' + percent + '%)';
                            }
                        }
                    }
                }
            }
        });
        
        function updateData() {
            fetch('/data')
                .then(response => response.json())
                .then(data => {
                    // Update analog value
                    document.getElementById('analogValue').textContent = data.flame_a0;
                    const percent = Math.round((data.flame_a0 / 4095) * 100);
                    document.getElementById('analogPercent').textContent = percent + '%';
                    
                    // Update digital value
                    document.getElementById('digitalValue').textContent = data.flame_detected ? 'FLACĂRĂ' : 'OK';
                    
                    // Update alarm status
                    document.getElementById('alarmStatus').textContent = data.alarm ? 'ON' : 'OFF';
                    
                    // Update status card and indicator
                    const indicator = document.getElementById('indicator');
                    const statusText = document.getElementById('statusText');
                    const statusCard = document.getElementById('statusCard');
                    
                    if (data.flame_detected) {
                        indicator.className = 'flame-indicator flame-active';
                        indicator.textContent = '🔥';
                        statusText.textContent = 'FLACĂRĂ DETECTATĂ!';
                        statusCard.className = 'status-card';
                    } else {
                        indicator.className = 'flame-indicator flame-inactive';
                        indicator.textContent = '✓';
                        statusText.textContent = 'Fără flacără';
                        statusCard.className = 'status-card safe';
                    }
                    
                    // Update chart with history data from server
                    if (data.history && data.history.length > 0) {
                        chart.data.labels = Array.from({length: data.history.length}, (_, i) => i);
                        chart.data.datasets[0].data = data.history;
                        chart.update('none'); // Update without animation
                    }
                })
                .catch(error => {
                    console.error('Eroare actualizare:', error);
                });
        }
        
        // Alarm control
        function setAlarm(state) {
            fetch('/api/alarm?state=' + state)
                .then(response => response.json())
                .then(data => {
                    console.log('Alarm set:', state);
                })
                .catch(error => {
                    console.error('Eroare alarm:', error);
                });
        }
        
        // Update every 300ms
        setInterval(updateData, 300);
        updateData();
        
        // Tab switching
        function switchTab(tabName) {
            document.querySelectorAll('.tab-content').forEach(tab => {
                tab.classList.remove('active');
            });
            document.querySelectorAll('.tab-button').forEach(btn => {
                btn.classList.remove('active');
            });
            
            document.getElementById(tabName + '-tab').classList.add('active');
            event.target.classList.add('active');
            
            if (tabName === 'wifi') {
                updateWiFiStatus();
            }
        }
        
        // WiFi functions
        function updateWiFiStatus() {
            fetch('/wifi_status')
                .then(response => response.json())
                .then(data => {
                    const statusDiv = document.getElementById('wifiStatus');
                    document.getElementById('currentIP').textContent = data.ip;
                    
                    if (data.connected) {
                        statusDiv.className = 'wifi-status wifi-connected';
                        statusDiv.innerHTML = '✅ Conectat la: <strong>' + data.ssid + '</strong> | IP: ' + data.ip;
                    } else {
                        statusDiv.className = 'wifi-status wifi-disconnected';
                        statusDiv.innerHTML = '📡 Mod: Access Point | IP: ' + data.ip;
                    }
                    
                    if (data.saved_ssid) {
                        document.getElementById('wifiSSID').value = data.saved_ssid;
                    }
                })
                .catch(error => console.error('Eroare:', error));
        }
        
        function saveWiFiConfig() {
            const ssid = document.getElementById('wifiSSID').value;
            const password = document.getElementById('wifiPassword').value;
            
            if (!ssid) {
                showWiFiMessage('Introduceți SSID!', 'error');
                return;
            }
            
            showWiFiMessage('Se salvează configurația...', 'info');
            
            fetch('/wifi_config', {
                method: 'POST',
                headers: {'Content-Type': 'application/x-www-form-urlencoded'},
                body: 'ssid=' + encodeURIComponent(ssid) + '&password=' + encodeURIComponent(password)
            })
            .then(response => response.json())
            .then(data => {
                showWiFiMessage(data.message, data.success ? 'success' : 'error');
                if (data.success) {
                    setTimeout(() => {
                        showWiFiMessage('ESP32 se va restarta în 3 secunde...', 'info');
                    }, 2000);
                }
            })
            .catch(error => {
                showWiFiMessage('Eroare la salvare!', 'error');
            });
        }
        
        function clearWiFiConfig() {
            if (confirm('Sigur doriți să ștergeți configurația WiFi?')) {
                fetch('/wifi_clear')
                    .then(response => response.json())
                    .then(data => {
                        showWiFiMessage(data.message, 'success');
                        document.getElementById('wifiSSID').value = '';
                        document.getElementById('wifiPassword').value = '';
                        setTimeout(() => updateWiFiStatus(), 1000);
                    })
                    .catch(error => {
                        showWiFiMessage('Eroare la ștergere!', 'error');
                    });
            }
        }
        
        function showWiFiMessage(text, type) {
            const msg = document.getElementById('wifiMessage');
            msg.textContent = text;
            msg.style.display = 'block';
            
            if (type === 'success') {
                msg.style.background = '#d1fae5';
                msg.style.color = '#065f46';
            } else if (type === 'error') {
                msg.style.background = '#fee2e2';
                msg.style.color = '#991b1b';
            } else {
                msg.style.background = '#dbeafe';
                msg.style.color = '#1e40af';
            }
            
            if (type !== 'info') {
                setTimeout(() => { msg.style.display = 'none'; }, 5000);
            }
        }
        
        // Board Info functions
        function refreshBoardInfo() {
            const loading = document.getElementById('boardInfoLoading');
            const content = document.getElementById('boardInfoContent');
            
            loading.style.display = 'block';
            content.style.display = 'none';
            
            fetch('/api/board_info')
                .then(response => response.json())
                .then(data => {
                    // Chip Information
                    document.getElementById('chipModel').textContent = data.chip_model || 'Unknown';
                    document.getElementById('chipRevision').textContent = 'Rev ' + (data.chip_revision || '0');
                    document.getElementById('cpuCores').textContent = data.cpu_cores || '-';
                    document.getElementById('cpuFreq').textContent = (data.cpu_freq || '0') + ' MHz';
                    
                    // Memory Information
                    document.getElementById('flashSize').textContent = formatBytes(data.flash_size || 0);
                    document.getElementById('psramSize').textContent = formatBytes(data.psram_size || 0);
                    document.getElementById('freeHeap').textContent = formatBytes(data.free_heap || 0);
                    document.getElementById('minFreeHeap').textContent = formatBytes(data.min_free_heap || 0);
                    
                    // System Information
                    document.getElementById('sdkVersion').textContent = data.sdk_version || '-';
                    document.getElementById('macAddress').textContent = data.mac_address || '-';
                    document.getElementById('uptime').textContent = formatUptime(data.uptime_ms || 0);
                    document.getElementById('resetReason').textContent = data.reset_reason || '-';
                    
                    // Sketch Information
                    document.getElementById('sketchSize').textContent = formatBytes(data.sketch_size || 0);
                    document.getElementById('freeSketchSpace').textContent = formatBytes(data.free_sketch_space || 0);
                    document.getElementById('sketchMD5').textContent = data.sketch_md5 || '-';
                    
                    loading.style.display = 'none';
                    content.style.display = 'block';
                })
                .catch(error => {
                    console.error('Eroare board info:', error);
                    loading.innerHTML = '<div style="color: #dc2626;"><div style="font-size: 2em;">❌</div><p>Eroare la încărcarea datelor!</p></div>';
                });
        }
        
        function formatBytes(bytes) {
            if (bytes === 0) return '0 B';
            const k = 1024;
            const sizes = ['B', 'KB', 'MB', 'GB'];
            const i = Math.floor(Math.log(bytes) / Math.log(k));
            return Math.round((bytes / Math.pow(k, i)) * 100) / 100 + ' ' + sizes[i];
        }
        
        function formatUptime(ms) {
            const seconds = Math.floor(ms / 1000);
            const minutes = Math.floor(seconds / 60);
            const hours = Math.floor(minutes / 60);
            const days = Math.floor(hours / 24);
            
            if (days > 0) {
                return days + 'd ' + (hours % 24) + 'h ' + (minutes % 60) + 'm';
            } else if (hours > 0) {
                return hours + 'h ' + (minutes % 60) + 'm ' + (seconds % 60) + 's';
            } else if (minutes > 0) {
                return minutes + 'm ' + (seconds % 60) + 's';
            } else {
                return seconds + 's';
            }
        }
    </script>
</body>
</html>
)rawliteral";

#endif // WEBPAGES_H
