/*
* @ File:   Sketch_09.4_WiFi_Led_Control.ino
* @ Author: [Eason Shen]
* @ Date:   [2026-11-28]
*/

#include <WiFi.h>
#include <WebServer.h>

#define PIN_RGB  26  // On-board WS2812B RGB LED pin

const char *ssid     = "******";
const char *password = "******";

WebServer server(80);  // Create an HTTP web server on port 80

// Current LED state (brightness defaults to 50%)
uint8_t curR   = 0;
uint8_t curG   = 0;
uint8_t curB   = 0;
uint8_t curBri = 50;

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="zh-CN">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>Freenove ESP32-P4 Board RGB Control</title>
  <style>
    * { box-sizing: border-box; margin: 0; padding: 0; }
    body {
      min-height: 100vh;
      display: flex;
      align-items: center;
      justify-content: center;
      padding: 18px;
      font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, Arial, sans-serif;
      background: #f3f5f8;
      color: #1e293b;
    }
    /* Outer container card */
    .outer-card {
      width: 100%;
      max-width: 420px;
      background: #ffffff;
      border: 1px solid #e2e8f0;
      border-radius: 24px;
      padding: 22px 18px 18px;
      box-shadow: 0 12px 32px rgba(15, 23, 42, 0.08);
      display: flex;
      flex-direction: column;
      gap: 14px;
    }
    .title {
      text-align: center;
      font-size: 20px;
      font-weight: 700;
      color: #0f172a;
      letter-spacing: 0.2px;
      padding: 2px 0 4px;
    }
    /* Individual slider sub-card */
    .control-card {
      background: #ffffff;
      border: 1px solid #e5e7eb;
      border-radius: 16px;
      padding: 16px 18px;
      box-shadow: 0 2px 8px rgba(15, 23, 42, 0.04);
    }
    .label-row {
      display: flex;
      justify-content: space-between;
      align-items: center;
      margin-bottom: 12px;
      font-size: 15px;
      font-weight: 600;
    }
    .name {
      display: flex;
      align-items: center;
      gap: 9px;
      color: #1e293b;
    }
    .dot {
      width: 10px;
      height: 10px;
      border-radius: 50%;
      display: inline-block;
    }
    .val {
      min-width: 52px;
      text-align: center;
      padding: 4px 10px;
      border-radius: 999px;
      background: #f1f5f9;
      border: 1px solid #e2e8f0;
      font-size: 13px;
      font-weight: 600;
      color: #334155;
      font-variant-numeric: tabular-nums;
    }
    input[type="range"] {
      -webkit-appearance: none;
      appearance: none;
      width: 100%;
      height: 10px;
      border-radius: 999px;
      background: #e2e8f0;
      outline: none;
      cursor: pointer;
    }
    input[type="range"]::-webkit-slider-thumb {
      -webkit-appearance: none;
      appearance: none;
      width: 24px;
      height: 24px;
      border-radius: 50%;
      background: #ffffff;
      border: 3px solid var(--thumb-color, #3b82f6);
      box-shadow: 0 2px 8px rgba(0, 0, 0, 0.18);
      transition: transform 0.12s ease;
    }
    input[type="range"]::-webkit-slider-thumb:active { transform: scale(1.15); }
    input[type="range"]::-moz-range-thumb {
      width: 24px;
      height: 24px;
      border-radius: 50%;
      background: #ffffff;
      border: 3px solid var(--thumb-color, #3b82f6);
      box-shadow: 0 2px 8px rgba(0, 0, 0, 0.18);
    }
  </style>
</head>
<body>
  <div class="outer-card">
    <h2 class="title">Freenove ESP32-P4 Board RGB Control</h2>

    <div class="control-card">
      <div class="label-row">
        <span class="name"><span class="dot" style="background:#ef4444"></span>Red (R)</span>
        <span class="val" id="rVal">0</span>
      </div>
      <input type="range" id="rSlider" min="0" max="255" value="0" style="--thumb-color:#ef4444">
    </div>

    <div class="control-card">
      <div class="label-row">
        <span class="name"><span class="dot" style="background:#22c55e"></span>Green (G)</span>
        <span class="val" id="gVal">0</span>
      </div>
      <input type="range" id="gSlider" min="0" max="255" value="0" style="--thumb-color:#22c55e">
    </div>

    <div class="control-card">
      <div class="label-row">
        <span class="name"><span class="dot" style="background:#3b82f6"></span>Blue (B)</span>
        <span class="val" id="bVal">0</span>
      </div>
      <input type="range" id="bSlider" min="0" max="255" value="0" style="--thumb-color:#3b82f6">
    </div>

    <div class="control-card">
      <div class="label-row">
        <span class="name"><span class="dot" style="background:#f59e0b"></span>Brightness</span>
        <span class="val" id="briVal">50%</span>
      </div>
      <input type="range" id="briSlider" min="0" max="100" value="50" style="--thumb-color:#f59e0b">
    </div>
  </div>

  <script>
    const sliders = [
      { el: document.getElementById('rSlider'),   valEl: document.getElementById('rVal'),   color: '#ef4444', max: 255, unit: ''  },
      { el: document.getElementById('gSlider'),   valEl: document.getElementById('gVal'),   color: '#22c55e', max: 255, unit: ''  },
      { el: document.getElementById('bSlider'),   valEl: document.getElementById('bVal'),   color: '#3b82f6', max: 255, unit: ''  },
      { el: document.getElementById('briSlider'), valEl: document.getElementById('briVal'), color: '#f59e0b', max: 100, unit: '%' }
    ];

    let timer = null, sending = false, pending = false;

    function refreshUI() {
      sliders.forEach(s => {
        const v = Number(s.el.value);
        const pct = (v / s.max) * 100;
        s.valEl.innerText = v + s.unit;
        s.el.style.background = `linear-gradient(to right, ${s.color} ${pct}%, #e2e8f0 ${pct}%)`;
      });
    }

    function scheduleSend() {
      clearTimeout(timer);
      timer = setTimeout(flushSend, 35);
    }

    async function flushSend() {
      if (sending) { pending = true; return; }
      sending = true;
      pending = false;

      const r = sliders[0].el.value;
      const g = sliders[1].el.value;
      const b = sliders[2].el.value;
      const bri = sliders[3].el.value;

      try {
        await fetch(`/set?r=${r}&g=${g}&b=${b}&bri=${bri}`);
      } catch (e) {}

      sending = false;
      if (pending) flushSend();
    }

    sliders.forEach(s => {
      s.el.addEventListener('input', () => {
        refreshUI();
        scheduleSend();
      });
    });

    // Sync slider positions with board's current state on page load
    window.addEventListener('DOMContentLoaded', async () => {
      try {
        const res = await fetch('/state');
        const data = await res.json();
        sliders[0].el.value = data.r;
        sliders[1].el.value = data.g;
        sliders[2].el.value = data.b;
        sliders[3].el.value = data.bri;
      } catch (e) {}
      refreshUI();
    });
  </script>
</body>
</html>
)rawliteral";

// Handle root page request
void handleRoot() {
  server.send(200, "text/html", INDEX_HTML);
}

// Return current RGB and brightness state as JSON
void handleState() {
  char buf[64];
  snprintf(buf, sizeof(buf), "{\"r\":%u,\"g\":%u,\"b\":%u,\"bri\":%u}", curR, curG, curB, curBri);
  server.send(200, "application/json", buf);
}

// Handle slider update: /set?r=255&g=0&b=0&bri=50
void handleSetColor() {
  curR   = constrain(server.arg("r").toInt(), 0, 255);
  curG   = constrain(server.arg("g").toInt(), 0, 255);
  curB   = constrain(server.arg("b").toInt(), 0, 255);
  curBri = constrain(server.arg("bri").toInt(), 0, 100);

  uint8_t outR = (uint16_t)curR * curBri / 100;
  uint8_t outG = (uint16_t)curG * curBri / 100;
  uint8_t outB = (uint16_t)curB * curBri / 100;

  rgbLedWriteOrdered(PIN_RGB, LED_COLOR_ORDER_GRB, outR, outG, outB);
  server.send(200, "text/plain", "OK");
}

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 3000) {
    delay(10);
  }

  // Turn off the on-board RGB LED initially
  rgbLedWriteOrdered(PIN_RGB, LED_COLOR_ORDER_GRB, 0, 0, 0);

  // Connect to 2.4 GHz Wi-Fi in Station mode
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.printf("Connecting to %s", ssid);
  unsigned long startTime = millis();
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    if (millis() - startTime > 20000) {
      Serial.println("\nConnection timeout! Check SSID, password, or ensure 2.4 GHz Wi-Fi.");
      return;
    }
  }

  // Register routes and start the HTTP server
  server.on("/", handleRoot);
  server.on("/set", handleSetColor);
  server.on("/state", handleState);
  server.begin();

  Serial.println("\nWi-Fi connected!");
  Serial.print("Open in browser: http://");
  Serial.println(WiFi.localIP());
}

void loop() {
  server.handleClient();  // Handle incoming web requests
}