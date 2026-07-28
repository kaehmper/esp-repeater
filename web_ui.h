#ifndef WEB_UI_H
#define WEB_UI_H

#include <pgmspace.h>

const char WEB_PAGE_HTML[] PROGMEM = R"=====(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>ESP8266 NAT Repeater</title>
    <style>
        :root {
            --bg-color: #121212;
            --surface-color: #1e1e1e;
            --primary-color: #bb86fc;
            --text-main: #e0e0e0;
            --text-muted: #a0a0a0;
            --border-color: #333333;
            --success: #03dac6;
            --danger: #cf6679;
        }

        body {
            font-family: 'Segoe UI', Roboto, Helvetica, Arial, sans-serif;
            background-color: var(--bg-color);
            color: var(--text-main);
            margin: 0;
            padding: 20px;
            display: flex;
            justify-content: center;
        }

        .container {
            width: 100%;
            max-width: 600px;
        }

        h1, h2, h3 {
            color: var(--primary-color);
            text-align: center;
        }

        .card {
            background-color: var(--surface-color);
            border-radius: 8px;
            padding: 20px;
            margin-bottom: 20px;
            box-shadow: 0 4px 6px rgba(0,0,0,0.3);
            border: 1px solid var(--border-color);
        }

        .form-group {
            margin-bottom: 15px;
        }

        label {
            display: block;
            margin-bottom: 5px;
            color: var(--text-muted);
            font-size: 0.9em;
        }

        input[type="text"],
        input[type="password"] {
            width: 100%;
            padding: 10px;
            border: 1px solid var(--border-color);
            background-color: #2c2c2c;
            color: var(--text-main);
            border-radius: 4px;
            box-sizing: border-box;
        }

        input:focus {
            outline: none;
            border-color: var(--primary-color);
        }

        button {
            width: 100%;
            padding: 12px;
            background-color: var(--primary-color);
            color: #000;
            border: none;
            border-radius: 4px;
            cursor: pointer;
            font-size: 16px;
            font-weight: bold;
            transition: background-color 0.2s;
        }

        button:hover {
            background-color: #a370f7;
        }

        button:disabled {
            background-color: #555;
            color: #888;
            cursor: not-allowed;
        }

        .btn-secondary {
            background-color: var(--border-color);
            color: var(--text-main);
            margin-top: 10px;
        }

        .btn-secondary:hover {
            background-color: #444;
        }

        .btn-danger {
            background-color: var(--danger);
            color: #fff;
            margin-top: 10px;
        }

        .btn-danger:hover {
            background-color: #b35666;
        }

        .network-list {
            list-style: none;
            padding: 0;
            margin: 0;
            max-height: 200px;
            overflow-y: auto;
            border: 1px solid var(--border-color);
            border-radius: 4px;
            display: none;
        }

        .network-item {
            padding: 10px;
            border-bottom: 1px solid var(--border-color);
            cursor: pointer;
            display: flex;
            justify-content: space-between;
        }

        .network-item:hover {
            background-color: #2c2c2c;
        }

        .network-item:last-child {
            border-bottom: none;
        }

        .status-row {
            display: flex;
            justify-content: space-between;
            margin-bottom: 10px;
            padding-bottom: 10px;
            border-bottom: 1px solid var(--border-color);
        }

        .status-row:last-child {
            border-bottom: none;
            margin-bottom: 0;
            padding-bottom: 0;
        }

        .status-label {
            color: var(--text-muted);
        }

        .status-value {
            font-weight: bold;
        }

        .nav-tabs {
            display: flex;
            margin-bottom: 20px;
            border-bottom: 1px solid var(--border-color);
        }

        .nav-tab {
            padding: 10px 20px;
            cursor: pointer;
            color: var(--text-muted);
            border-bottom: 2px solid transparent;
        }

        .nav-tab.active {
            color: var(--primary-color);
            border-bottom: 2px solid var(--primary-color);
        }

        .tab-content {
            display: none;
        }

        .tab-content.active {
            display: block;
        }

        .loader {
            border: 3px solid var(--border-color);
            border-top: 3px solid var(--primary-color);
            border-radius: 50%;
            width: 20px;
            height: 20px;
            animation: spin 1s linear infinite;
            margin: 10px auto;
            display: none;
        }

        @keyframes spin {
            0% { transform: rotate(0deg); }
            100% { transform: rotate(360deg); }
        }

        #messageBox {
            margin-bottom: 20px;
            padding: 10px;
            border-radius: 4px;
            display: none;
            text-align: center;
        }
        .msg-success { background-color: rgba(3, 218, 198, 0.2); color: var(--success); border: 1px solid var(--success); }
        .msg-error { background-color: rgba(207, 102, 121, 0.2); color: var(--danger); border: 1px solid var(--danger); }
    </style>
</head>
<body>
    <div class="container">
        <h1>ESP8266 Repeater</h1>

        <div id="messageBox"></div>

        <div class="nav-tabs">
            <div class="nav-tab active" onclick="switchTab('status')">Status</div>
            <div class="nav-tab" onclick="switchTab('config')">Configuration</div>
            <div class="nav-tab" onclick="switchTab('system')">System</div>
        </div>

        <!-- STATUS TAB -->
        <div id="status" class="tab-content active card">
            <h2>System Status</h2>
            <div class="status-row">
                <span class="status-label">Uptime:</span>
                <span class="status-value" id="uptime">Loading...</span>
            </div>
            <div class="status-row">
                <span class="status-label">RAM Free:</span>
                <span class="status-value" id="ramFree">Loading...</span>
            </div>

            <h3 style="margin-top:20px; font-size:1.1em;">Upstream Network (STA)</h3>
            <div class="status-row">
                <span class="status-label">Status:</span>
                <span class="status-value" id="staStatus">Loading...</span>
            </div>
            <div class="status-row">
                <span class="status-label">SSID:</span>
                <span class="status-value" id="staSsid">Loading...</span>
            </div>
            <div class="status-row">
                <span class="status-label">IP Address:</span>
                <span class="status-value" id="staIp">Loading...</span>
            </div>
            <div class="status-row">
                <span class="status-label">RSSI:</span>
                <span class="status-value" id="staRssi">Loading...</span>
            </div>

            <h3 style="margin-top:20px; font-size:1.1em;">Repeater Network (AP)</h3>
            <div class="status-row">
                <span class="status-label">SSID:</span>
                <span class="status-value" id="apSsid">Loading...</span>
            </div>
            <div class="status-row">
                <span class="status-label">IP Address:</span>
                <span class="status-value" id="apIp">Loading...</span>
            </div>
            <div class="status-row">
                <span class="status-label">Clients Connected:</span>
                <span class="status-value" id="apClients">Loading...</span>
            </div>
            <div class="status-row">
                <span class="status-label">NAPT Routing:</span>
                <span class="status-value" id="naptStatus">Loading...</span>
            </div>

            <button class="btn-secondary" onclick="fetchStatus()" style="margin-top:20px;">Refresh Status</button>
        </div>

        <!-- CONFIGURATION TAB -->
        <div id="config" class="tab-content card">
            <h2>Upstream WiFi (STA)</h2>
            <p style="font-size: 0.85em; color: var(--text-muted); margin-top: 0;">Connect to your main router to get internet.</p>

            <button class="btn-secondary" onclick="scanNetworks()" id="scanBtn" style="margin-bottom: 10px;">Scan Networks</button>
            <div id="scanLoader" class="loader"></div>
            <ul id="networkList" class="network-list"></ul>

            <div class="form-group" style="margin-top: 15px;">
                <label>Target SSID</label>
                <input type="text" id="confStaSsid" placeholder="Main Router SSID">
            </div>
            <div class="form-group">
                <label>Password</label>
                <input type="password" id="confStaPass" placeholder="Main Router Password">
            </div>

            <h2 style="margin-top: 30px;">Repeater WiFi (AP)</h2>
            <p style="font-size: 0.85em; color: var(--text-muted); margin-top: 0;">This device will broadcast this network.</p>

            <div class="form-group">
                <label>Repeater SSID</label>
                <input type="text" id="confApSsid" placeholder="e.g. MyWiFi_EXT">
            </div>
            <div class="form-group">
                <label>Repeater Password</label>
                <input type="password" id="confApPass" placeholder="Min 8 characters">
            </div>

            <button onclick="saveConfig()" id="saveBtn" style="margin-top: 20px;">Save Configuration & Reboot</button>
        </div>

        <!-- SYSTEM TAB -->
        <div id="system" class="tab-content card">
            <h2>System Management</h2>

            <div class="form-group" style="margin-top: 20px; border-top: 1px solid var(--border-color); padding-top: 20px;">
                <label>Firmware Update (OTA)</label>
                <p style="font-size: 0.85em; color: var(--text-muted);">Go to the update page to upload a new .bin file.</p>
                <button class="btn-secondary" onclick="window.location.href='/update'">Open OTA Updater</button>
            </div>

            <div class="form-group" style="margin-top: 20px; border-top: 1px solid var(--border-color); padding-top: 20px;">
                <button class="btn-danger" onclick="rebootDevice()">Reboot Device</button>
            </div>

            <div class="form-group" style="margin-top: 20px; border-top: 1px solid var(--border-color); padding-top: 20px;">
                <button class="btn-danger" onclick="resetFactory()">Factory Reset</button>
                <p style="font-size: 0.85em; color: var(--danger); margin-top: 5px;">Warning: Erases all settings!</p>
            </div>
        </div>

    </div>

    <script>
        function showMessage(msg, isError = false) {
            const box = document.getElementById('messageBox');
            box.textContent = msg;
            box.className = isError ? 'msg-error' : 'msg-success';
            box.style.display = 'block';
            setTimeout(() => { box.style.display = 'none'; }, 5000);
        }

        function switchTab(tabId) {
            document.querySelectorAll('.tab-content').forEach(el => el.classList.remove('active'));
            document.querySelectorAll('.nav-tab').forEach(el => el.classList.remove('active'));
            document.getElementById(tabId).classList.add('active');
            event.target.classList.add('active');
            if(tabId === 'status') fetchStatus();
            if(tabId === 'config' && document.getElementById('confStaSsid').value === '') fetchConfig();
        }

        async function fetchStatus() {
            try {
                const res = await fetch('/api/status');
                const data = await res.json();

                document.getElementById('uptime').textContent = data.uptime;
                document.getElementById('ramFree').textContent = data.ram_free + ' KB';

                document.getElementById('staStatus').textContent = data.sta_connected ? 'Connected' : 'Disconnected';
                document.getElementById('staStatus').style.color = data.sta_connected ? 'var(--success)' : 'var(--danger)';
                document.getElementById('staSsid').textContent = data.sta_ssid || '-';
                document.getElementById('staIp').textContent = data.sta_ip || '-';
                document.getElementById('staRssi').textContent = data.sta_rssi ? data.sta_rssi + ' dBm' : '-';

                document.getElementById('apSsid').textContent = data.ap_ssid;
                document.getElementById('apIp').textContent = data.ap_ip;
                document.getElementById('apClients').textContent = data.ap_clients;
                document.getElementById('naptStatus').textContent = data.napt_enabled ? 'Active' : 'Inactive';
                document.getElementById('naptStatus').style.color = data.napt_enabled ? 'var(--success)' : 'var(--danger)';
            } catch (e) {
                console.error("Error fetching status", e);
            }
        }

        async function fetchConfig() {
            try {
                const res = await fetch('/api/config');
                const data = await res.json();
                document.getElementById('confStaSsid').value = data.sta_ssid || '';
                // Not filling password for security
                document.getElementById('confApSsid').value = data.ap_ssid || '';
                // AP Password left blank intentionally
            } catch (e) {
                console.error("Error fetching config", e);
            }
        }

        async function scanNetworks() {
            const btn = document.getElementById('scanBtn');
            const loader = document.getElementById('scanLoader');
            const list = document.getElementById('networkList');

            btn.disabled = true;
            loader.style.display = 'block';
            list.style.display = 'none';
            list.innerHTML = '';

            try {
                const res = await fetch('/api/scan');
                const data = await res.json();

                if(data.length === 0) {
                    list.innerHTML = '<li class="network-item" style="justify-content:center;">No networks found</li>';
                } else {
                    data.forEach(net => {
                        const li = document.createElement('li');
                        li.className = 'network-item';
                        // Simple signal bar estimation
                        let sig = "WEAK";
                        if(net.rssi > -60) sig = "EXCELLENT";
                        else if(net.rssi > -70) sig = "GOOD";
                        else if(net.rssi > -80) sig = "FAIR";

                        li.innerHTML = `<span>${net.ssid}</span> <span style="color:var(--text-muted);font-size:0.8em;">${sig} (${net.rssi}dBm) ${net.enc ? '🔒' : '🔓'}</span>`;
                        li.onclick = () => {
                            document.getElementById('confStaSsid').value = net.ssid;
                            document.getElementById('confStaPass').focus();
                        };
                        list.appendChild(li);
                    });
                }
                list.style.display = 'block';
            } catch (e) {
                showMessage("Scan failed. Try again.", true);
            } finally {
                btn.disabled = false;
                loader.style.display = 'none';
            }
        }

        async function saveConfig() {
            const staSsid = document.getElementById('confStaSsid').value;
            const staPass = document.getElementById('confStaPass').value;
            const apSsid = document.getElementById('confApSsid').value;
            const apPass = document.getElementById('confApPass').value;

            if(!staSsid || !apSsid) {
                showMessage("Target SSID and Repeater SSID are required.", true);
                return;
            }
            if(apPass && apPass.length < 8) {
                showMessage("Repeater password must be at least 8 characters.", true);
                return;
            }

            const btn = document.getElementById('saveBtn');
            btn.disabled = true;
            btn.textContent = "Saving...";

            const formData = new URLSearchParams();
            formData.append('sta_ssid', staSsid);
            formData.append('sta_pass', staPass);
            formData.append('ap_ssid', apSsid);
            formData.append('ap_pass', apPass);

            try {
                const res = await fetch('/api/save', {
                    method: 'POST',
                    headers: { 'Content-Type': 'application/x-www-form-urlencoded' },
                    body: formData
                });

                if(res.ok) {
                    showMessage("Saved! Device is rebooting...");
                    setTimeout(() => { window.location.reload(); }, 15000); // Reload after 15s
                } else {
                    showMessage("Error saving configuration.", true);
                    btn.disabled = false;
                    btn.textContent = "Save Configuration & Reboot";
                }
            } catch (e) {
                showMessage("Network error saving configuration.", true);
                btn.disabled = false;
                btn.textContent = "Save Configuration & Reboot";
            }
        }

        async function rebootDevice() {
            if(!confirm("Are you sure you want to reboot the device?")) return;
            try {
                await fetch('/api/reboot', { method: 'POST' });
                showMessage("Rebooting...");
                setTimeout(() => { window.location.reload(); }, 10000);
            } catch(e) {
                showMessage("Failed to send reboot command.", true);
            }
        }

        async function resetFactory() {
            if(!confirm("WARNING: This will erase all WiFi settings and reboot. Are you absolutely sure?")) return;
            try {
                await fetch('/api/reset', { method: 'POST' });
                showMessage("Resetting to factory defaults...");
            } catch(e) {
                showMessage("Failed to send reset command.", true);
            }
        }

        // Init
        window.onload = () => { fetchStatus(); };
    </script>
</body>
</html>
)=====";

#endif
