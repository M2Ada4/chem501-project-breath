//mkr opens a wifi network and hosts a website outputting nicla sensor data, prints adress to serial monitor
#include <SPI.h>
#include <WiFiNINA.h>
#include "Arduino_BHY2Host.h"

char ssid[] = "NiclaLogger";     // mkr's network name
char pass[] = "joesisgreat";     // mkr's network password
// (I'm not bothering with a secrets file it never connects to a WAN)

int status = WL_IDLE_STATUS;
WiFiServer server(80);

Sensor temperature(SENSOR_ID_TEMP);
Sensor pressure(SENSOR_ID_BARO);
Sensor gas(SENSOR_ID_GAS);
SensorBSEC bsec(SENSOR_ID_BSEC);


//vibe coded html webpage code
const char PAGE[] = R"rawliteral(
<!DOCTYPE html><html><head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Nicla Sense ME</title>
<style>
  body { font-family: sans-serif; margin: 1rem; }
  td { padding: 2px 12px 2px 0; }
  canvas { max-width: 100%; border: 1px solid #888; }
</style></head><body>
<h2>Nicla Sense ME</h2>
<h3>Gas (live)</h3>
<canvas id="plot" width="640" height="260"></canvas>
<table id="vals"></table>
<p>Samples recorded: <span id="n">0</span></p>
<button onclick="downloadCSV()">Download CSV</button>
<button onclick="clearData()">Clear data</button>
<script>
const cols = ['temperature','pressure','gas','iaq','iaq_s','b_voc_eq',
              'co2_eq','accuracy','comp_t','comp_h','comp_g'];
const WINDOW = 120;          // samples shown on the plot (120 x 5 s = 10 min)
let rows = [];

function drawPlot() {
  const cv = document.getElementById('plot');
  const ctx = cv.getContext('2d');
  const W = cv.width, H = cv.height, L = 70, R = 10, T = 10, B = 24;
  ctx.clearRect(0, 0, W, H);

  const gi = cols.indexOf('gas') + 1;     // +1 because column 0 is the timestamp
  const pts = rows.slice(-WINDOW).map(r => parseFloat(r[gi])).filter(v => !isNaN(v));
  if (pts.length < 2) return;

  let min = Math.min(...pts), max = Math.max(...pts);
  if (min === max) { min -= 1; max += 1; }
  const x = i => L + i * (W - L - R) / (pts.length - 1);
  const y = v => T + (max - v) * (H - T - B) / (max - min);

  // axes
  ctx.strokeStyle = '#888'; ctx.fillStyle = '#888'; ctx.lineWidth = 1;
  ctx.font = '12px sans-serif';
  ctx.beginPath(); ctx.moveTo(L, T); ctx.lineTo(L, H - B); ctx.lineTo(W - R, H - B); ctx.stroke();
  ctx.textAlign = 'right';
  ctx.fillText(max.toFixed(0), L - 6, T + 10);
  ctx.fillText(min.toFixed(0), L - 6, H - B);
  ctx.textAlign = 'left';
  ctx.fillText('last ' + pts.length + ' samples', L + 4, H - 6);

  // line
  ctx.strokeStyle = '#0a7'; ctx.lineWidth = 2;
  ctx.beginPath();
  pts.forEach((v, i) => i ? ctx.lineTo(x(i), y(v)) : ctx.moveTo(x(i), y(v)));
  ctx.stroke();
}

async function poll() {
  try {
    const r = await fetch('/temp.json');
    const d = await r.json();
    const vals = cols.map(c => (d[c] === null || d[c] === undefined) ? '' : d[c]);
    rows.push([new Date().toISOString(), ...vals]);
    document.getElementById('vals').innerHTML =
      cols.map((c, i) => '<tr><td>' + c + '</td><td>' + vals[i] + '</td></tr>').join('');
    document.getElementById('n').textContent = rows.length;
    drawPlot();
  } catch (e) { console.log(e); }
}

function downloadCSV() {
  const csv = ['timestamp,' + cols.join(',')]
    .concat(rows.map(r => r.join(','))).join('\n');
  const blob = new Blob([csv], {type: 'text/csv'});
  const a = document.createElement('a');
  a.href = URL.createObjectURL(blob);
  a.download = 'nicla_data.csv';
  a.click();
  URL.revokeObjectURL(a.href);
}

function clearData() {
  rows = [];
  document.getElementById('n').textContent = 0;
  drawPlot();
}

poll();
setInterval(poll, 5000);   // reading period in units of ms
</script></body></html>
)rawliteral";

void setup() {
  Serial.begin(9600);
  while (!Serial);

  BHY2Host.begin(false, NICLA_VIA_ESLOV);
  temperature.begin();
  pressure.begin();
  gas.begin();
  bsec.begin();

  connect_WiFi();
  server.begin();
  printWifiStatus();
}

void loop() {
  BHY2Host.update();

  WiFiClient client = server.available();
  if (client) {
    handleClient(client);
  }
}

void handleClient(WiFiClient &client) {
  String requestLine = "";
  String currentLine = "";
  unsigned long start = millis();

  while (client.connected() && millis() - start < 2000) {
    if (client.available()) {
      char c = client.read();
      if (c == '\n') {
        if (requestLine == "") requestLine = currentLine;   
        if (currentLine.length() == 0) {      
          sendResponse(client, requestLine);
          break;
        }
        currentLine = "";
      } else if (c != '\r') {
        currentLine += c;
      }
    }
  }
  client.stop();
}

// Prints  "key":value  (or null if the value is not a valid number)
void jsonNum(WiFiClient &c, const char *key, float v, int decimals, bool last = false) {
  c.print("\"");
  c.print(key);
  c.print("\":");
  if (isnan(v) || isinf(v)) c.print("null");
  else c.print(v, decimals);
  if (!last) c.print(",");
}

void sendResponse(WiFiClient &client, const String &requestLine) {
  if (requestLine.startsWith("GET /temp.json")) {
    BHY2Host.update();

    client.println("HTTP/1.1 200 OK");
    client.println("Content-Type: application/json");
    client.println("Cache-Control: no-store");
    client.println("Connection: close");
    client.println();
    client.print("{");
    jsonNum(client, "temperature", temperature.value(), 2);  // add/remove sensors here
    jsonNum(client, "pressure",    pressure.value(),    2);
    jsonNum(client, "gas",         gas.value(),         0);
    jsonNum(client, "iaq",         bsec.iaq(),          0);
    jsonNum(client, "iaq_s",       bsec.iaq_s(),        0);
    jsonNum(client, "b_voc_eq",    bsec.b_voc_eq(),     2);
    jsonNum(client, "co2_eq",      bsec.co2_eq(),       0);
    jsonNum(client, "accuracy",    bsec.accuracy(),     0);
    jsonNum(client, "comp_t",      bsec.comp_t(),       2);
    jsonNum(client, "comp_h",      bsec.comp_h(),       2);
    jsonNum(client, "comp_g",      bsec.comp_g(),       0, true);
    client.println("}");
  } else if (requestLine.startsWith("GET / ")) {
    client.println("HTTP/1.1 200 OK");
    client.println("Content-Type: text/html");
    client.println("Connection: close");
    client.println();
    client.print(PAGE);
  } else {
    client.println("HTTP/1.1 404 Not Found");  
    client.println("Connection: close");
    client.println();
  }
}

void connect_WiFi() {
  if (WiFi.status() == WL_NO_MODULE) {
    Serial.println("WiFi module not found");
    while (true);
  }
  status = WiFi.beginAP(ssid, pass);
  if (status != WL_AP_LISTENING) {
    Serial.println("Creating access point failed");
    while (true);
  }
  delay(5000);
}

void printWifiStatus() { // send correct address to serial monitor
  Serial.print("Open a browser to http://");
  Serial.println(WiFi.localIP());
}