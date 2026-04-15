const { SerialPort } = require('serialport');
const { ReadlineParser } = require('@serialport/parser-readline');
const http = require('http');
let globalPort = null;

let latestData = {
  fenceValue: 0,
  vibration: 0,
  status: "OFFLINE"
};

const server = http.createServer((req, res) => {
  res.setHeader('Access-Control-Allow-Origin', '*');
  res.setHeader('Content-Type', 'application/json');

  if (req.url === '/status') {
    res.writeHead(200);
    res.end(JSON.stringify(latestData));
  } else if (req.url === '/reset-alarm') {
    if (globalPort && globalPort.isOpen) {
      globalPort.write("RESET\n");
      res.writeHead(200);
      res.end(JSON.stringify({ status: "RESET_COMMAND_SENT" }));
      console.log("➡️ Reset command sent to ESP32 Serial Port");
    } else {
      res.writeHead(500);
      res.end(JSON.stringify({ error: "Serial port not connected" }));
    }
  } else {
    res.writeHead(404);
    res.end(JSON.stringify({ error: "Not found" }));
  }
});

const PORT = 8080;
server.listen(PORT, '0.0.0.0', () => {
  console.log(`\n======================================================`);
  console.log(`🌐 HTTP Bridge Server matching your App is running!`);
  console.log(`=> Open Settings in your App and set IP to: [YOUR_PC_IP]:${PORT}`);
  console.log(`======================================================\n`);
});

// Auto-detect and connect to the ESP32 Serial Port
async function connectToSerial() {
  const ports = await SerialPort.list();
  
  if (ports.length === 0) {
    console.error('❌ No Serial ports found. Is your ESP32 plugged in?');
    return;
  }

  // Find the first likely candidate (USB Serial devices)
  const espPort = ports.find(p => p.manufacturer || p.serialNumber || p.path.includes('COM')) || ports[0];
  
  console.log(`🔌 Attempting to connect to ESP32 on ${espPort.path}...`);

  globalPort = new SerialPort({
    path: espPort.path,
    baudRate: 115200,
    autoOpen: false
  });

  const parser = globalPort.pipe(new ReadlineParser({ delimiter: '\n' }));

  globalPort.open((err) => {
    if (err) {
      return console.log('❌ Error opening port: ', err.message);
    }
    console.log(`✅ Successfully connected to ${espPort.path}!`);
  });

  parser.on('data', (data) => {
    try {
      const parsed = JSON.parse(data.trim());
      latestData = parsed;
    } catch (e) {
      console.log("Raw from ESP32:", data.trim());
    }
  });

  globalPort.on('close', () => {
    console.log('⚠️ Serial port closed. Disconnected.');
    latestData.status = "OFFLINE";
  });
}

connectToSerial();
