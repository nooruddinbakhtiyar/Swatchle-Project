#pragma once

// HTML for the web control panel (served by web_server.cpp at "/").
// Placeholders filled in per request: {{DEVICE_IP}}, {{MISSION_HEX}}

static const char WEB_PAGE_HTML[] = R"html(<!DOCTYPE html>
<html>
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Swatchle</title>
<style>
  body { font-family: -apple-system, BlinkMacSystemFont, Helvetica, Arial, sans-serif;
         background: #f5f5f5; margin: 0; padding: 16px; color: #333; }
  .card { background: #fff; border-radius: 12px; padding: 16px; margin-bottom: 16px;
          box-shadow: 0 2px 6px rgba(0,0,0,.08); }
  h1 { margin: 0 0 8px; font-size: 22px; }
  h2 { margin: 0 0 8px; font-size: 18px; }
  label { display: block; font-size: 14px; margin-bottom: 4px; }
  input[type=text] { width: 100%; padding: 8px 10px; font-size: 16px;
                     border-radius: 8px; border: 1px solid #ccc; box-sizing: border-box; }
  button { margin-top: 8px; padding: 8px 14px; border-radius: 999px; border: none;
           background: #007AFF; color: #fff; font-weight: 600; font-size: 15px; }
  .row { display: flex; gap: 12px; margin-top: 8px; }
  .swatch { flex: 1; border-radius: 999px; height: 60px; display: flex;
            align-items: center; justify-content: center; color: #fff; font-weight: 600; }
  .swatch span { background: rgba(0,0,0,.35); padding: 4px 8px; border-radius: 999px;
                 font-size: 12px; }
</style>
</head>
<body>

<div class="card">
  <h1>Swatchle – Daily Mission</h1>
  <p style="margin:0 0 8px">Device IP: {{DEVICE_IP}}</p>
  <label>Set mission color (hex, e.g. #27F5B0)</label>
  <input id="hex" type="text" value="{{MISSION_HEX}}">
  <button onclick="setMission()">Update mission</button>
</div>

<div class="card">
  <h2>Live status</h2>
  <div class="row">
    <div id="missionSwatch" class="swatch"><span>mission</span></div>
    <div id="userSwatch" class="swatch"><span>yours</span></div>
  </div>
  <div id="match">–</div>
  <button onclick="scanOnce()" style="margin-top:12px;background:#34C759;">Scan once</button>
</div>

<script>
function setMission() {
  const hex = document.getElementById('hex').value;
  fetch('/api/set_mission?hex=' + encodeURIComponent(hex))
    .then(r => r.text())
    .then(msg => alert(msg))
    .catch(err => console.error(err));
}

function scanOnce() {
  fetch('/api/scan_once', { method: 'POST' })
    .then(_ => updateStatus())
    .catch(err => console.error(err));
}

function updateStatus() {
  fetch('/api/status')
    .then(r => r.json())
    .then(data => {
      document.getElementById('missionSwatch').style.background = data.mission;
      document.getElementById('userSwatch').style.background = data.user;
      document.getElementById('match').textContent = 'Match: ' + data.match.toFixed(1) + '%';
    })
    .catch(err => console.error(err));
}

updateStatus();
setInterval(updateStatus, 1500);
</script>
</body>
</html>
)html";
