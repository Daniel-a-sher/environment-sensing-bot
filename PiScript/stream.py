import serial
import time
import threading
from picamera2 import Picamera2
from picamera2.encoders import MJPEGEncoder
from picamera2.outputs import FileOutput
import http.server
import socketserver
import io
import logging
from threading import Condition
import cgi
import urllib.parse

# Setup serial connection
arduino = serial.Serial(
    port='/dev/ttyUSB0',  # or '/dev/ttyUSB0'
    baudrate=115200,
    timeout=1
)

# Give Arduino time to reset
time.sleep(2)

# Global variable to track the last command
last_command = None

def send_command(cmd):
    """Send a single character command to Arduino"""
    global last_command
    try:
        arduino.write(cmd.encode())
        last_command = cmd
        print(f"Sent command: {cmd}")
        # Optional: read response
        if arduino.in_waiting:
            response = arduino.readline().decode().strip()
            print(f"Arduino: {response}")
        return True
    except Exception as e:
        print(f"Error sending command: {e}")
        return False

PAGE = """\
<html>
<head>
<title>Environment Sensing Bot Dashboard</title>
<style>
    body {
        font-family: Arial, sans-serif;
        text-align: center;
        background-color: #f0f0f0;
    }
    h1 {
        color: #333;
    }
    .container {
        display: flex;
        flex-direction: column;
        align-items: center;
        gap: 20px;
    }
    .video-container {
        background-color: #000;
        border-radius: 10px;
        padding: 10px;
        box-shadow: 0 4px 8px rgba(0,0,0,0.2);
    }
    .controls {
        display: flex;
        gap: 20px;
        margin-top: 20px;
    }
    button {
        font-size: 24px;
        padding: 15px 30px;
        cursor: pointer;
        border: none;
        border-radius: 5px;
        transition: transform 0.2s, background-color 0.2s;
    }
    button:hover {
        transform: scale(1.05);
    }
    button:active {
        transform: scale(0.95);
    }
    .btn-start {
        background-color: #4CAF50;
        color: white;
    }
    .btn-start:hover {
        background-color: #45a049;
    }
    .btn-stop {
        background-color: #f44336;
        color: white;
    }
    .btn-stop:hover {
        background-color: #da190b;
    }
    .status {
        margin-top: 20px;
        padding: 10px;
        background-color: #fff;
        border-radius: 5px;
        display: inline-block;
    }
    .command-buttons {
        display: flex;
        gap: 10px;
        flex-wrap: wrap;
        justify-content: center;
        margin-top: 20px;
    }
    .cmd-btn {
        font-size: 18px;
        padding: 10px 20px;
        background-color: #2196F3;
        color: white;
    }
    .cmd-btn:hover {
        background-color: #0b7dda;
    }
</style>
<script>
    async function sendCommand(command) {
        try {
            const response = await fetch('/command', {
                method: 'POST',
                headers: {
                    'Content-Type': 'application/x-www-form-urlencoded',
                },
                body: 'cmd=' + command
            });
            const result = await response.text();
            document.getElementById('status').innerHTML = 'Last command: ' + command + ' - ' + result;
            setTimeout(() => {
                document.getElementById('status').innerHTML = 'Ready';
            }, 2000);
        } catch (error) {
            console.error('Error:', error);
            document.getElementById('status').innerHTML = 'Error sending command';
        }
    }
</script>
</head>
<body>
<div class="container">
    <h1>Environment Sensing Bot Dashboard</h1>
    
    <div class="video-container">
        <img src="stream.mjpg" width="640" height="480" />
    </div>
    
    <div class="controls">
        <button class="btn-start" onclick="sendCommand('F')">▶ Start Moving</button>
        <button class="btn-stop" onclick="sendCommand('X')">⏹ Stop</button>
    </div>
    
    <div class="command-buttons">
        <button class="cmd-btn" onclick="sendCommand('L')">↺ Rotate Left</button>
        <button class="cmd-btn" onclick="sendCommand('R')">↻ Rotate Right</button>
        <button class="cmd-btn" onclick="sendCommand('B')">↓ Backward</button>
        <button class="cmd-btn" onclick="sendCommand('3')">Speed 300</button>
        <button class="cmd-btn" onclick="sendCommand('5')">Speed 500</button>
        <button class="cmd-btn" onclick="sendCommand('7')">Speed 700</button>
    </div>
    
    <div class="status" id="status">
        Ready
    </div>
</div>
</body>
</html>
"""

class StreamingOutput(io.BufferedIOBase):
    def __init__(self):
        self.frame = None
        self.condition = Condition()

    def write(self, buf):
        with self.condition:
            self.frame = buf
            self.condition.notify_all()

class StreamingHandler(http.server.BaseHTTPRequestHandler):
    def do_GET(self):
        if self.path == '/':
            self.send_response(301)
            self.send_header('Location', '/index.html')
            self.end_headers()
        elif self.path == '/index.html':
            content = PAGE.encode('utf-8')
            self.send_response(200)
            self.send_header('Content-Type', 'text/html')
            self.send_header('Content-Length', len(content))
            self.end_headers()
            self.wfile.write(content)
        elif self.path == '/stream.mjpg':
            self.send_response(200)
            self.send_header('Age', 0)
            self.send_header('Cache-Control', 'no-cache, private')
            self.send_header('Pragma', 'no-cache')
            self.send_header('Content-Type', 'multipart/x-mixed-replace; boundary=FRAME')
            self.end_headers()
            try:
                while True:
                    with output.condition:
                        output.condition.wait()
                        frame = output.frame
                    self.wfile.write(b'--FRAME\r\n')
                    self.send_header('Content-Type', 'image/jpeg')
                    self.send_header('Content-Length', len(frame))
                    self.end_headers()
                    self.wfile.write(frame)
                    self.wfile.write(b'\r\n')
            except Exception as e:
                logging.warning('Removed streaming client %s: %s', self.client_address, str(e))
        else:
            self.send_error(404)
            self.end_headers()
    
    def do_POST(self):
        if self.path == '/command':
            content_length = int(self.headers['Content-Length'])
            post_data = self.rfile.read(content_length)
            params = urllib.parse.parse_qs(post_data.decode('utf-8'))
            command = params.get('cmd', [''])[0]
            
            if command:
                success = send_command(command)
                if success:
                    response = "Command sent successfully"
                    self.send_response(200)
                else:
                    response = "Failed to send command"
                    self.send_response(500)
            else:
                response = "No command specified"
                self.send_response(400)
            
            self.send_header('Content-Type', 'text/plain')
            self.send_header('Content-Length', len(response))
            self.end_headers()
            self.wfile.write(response.encode())
        else:
            self.send_error(404)
            self.end_headers()

class StreamingServer(socketserver.ThreadingMixIn, http.server.HTTPServer):
    allow_reuse_address = True
    daemon_threads = True

# Setup camera
picam2 = Picamera2()
picam2.configure(picam2.create_video_configuration(main={"size": (640, 480)}))
output = StreamingOutput()
picam2.start_recording(MJPEGEncoder(), FileOutput(output))

try:
    address = ('', 8000)
    server = StreamingServer(address, StreamingHandler)
    print("Server running at http://0.0.0.0:8000")
    print("Access from another device using http://[YOUR_PI_IP]:8000")
    print("\nAvailable commands:")
    print("  F - Forward")
    print("  X - Stop")
    print("  L - Rotate Left")
    print("  R - Rotate Right")
    print("  B - Backward")
    print("  3,5,7 - Set speed (300,500,700)")
    print("\nPress Ctrl+C to stop")
    
    server.serve_forever()
    
finally:
    picam2.stop_recording()
    arduino.close()
    print("\nConnections closed")