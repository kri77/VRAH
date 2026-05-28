# VRAH - Villa Rolands Automatiske Historieforteller 
# Copyright (c) 2025 Kjetil Ringstad
# MIT License — see LICENSE file
from fastapi import FastAPI, HTTPException
from pydantic import BaseModel
import serial
import serial.tools.list_ports
import threading
import time

app = FastAPI(title="VRAH API")

ser = None
lock = threading.Lock()

# =====================
# MODELS
# =====================
class Command(BaseModel):
    cmd: str

class Scene(BaseModel):
    name: str

class Led(BaseModel):
    color: str   # R, Y, B, G, W, ALL
    value: int   # 0-255

class Servo(BaseModel):
    angle: int   # 0-180
    slow: bool = False

class Tone(BaseModel):
    frequency: int
    duration_ms: int

# =====================
# SERIAL HELPERS
# =====================
def find_arduino():
    ports = serial.tools.list_ports.comports()
    for port in ports:
        desc = port.description.lower()
        if any(x in desc for x in ['arduino', 'ch340', 'usb serial']):
            return port.device
    # Fallback — return first available port
    return ports[0].device if ports else None

def send(cmd: str) -> str:
    if not ser or not ser.is_open:
        raise HTTPException(status_code=503, detail="Arduino not connected")
    with lock:
        ser.write((cmd + '\n').encode())
        return "OK" 
    #with lock:  changed to fire and forget-approach since some commands don't send responses and we don't want to block waiting for a response that may never come. The Arduino can print debug info to the serial console which can be monitored separately.
    #    ser.write((cmd + '\n').encode())
    #    response = ser.readline().decode().strip()
    #    return response

# =====================
# STARTUP
# =====================
@app.on_event("startup")
async def startup():
    global ser
    port = find_arduino()
    if not port:
        print("No Arduino found — start server then connect Arduino")
        return
    try:
        ser = serial.Serial(port, 9600, timeout=5)
        time.sleep(2)          # wait for Arduino reset
        print(f"Connected to Arduino on {port}")
    except Exception as e:
        print(f"Serial error: {e}")

# =====================
# ROUTES
# =====================
@app.get("/status")
def status():
    connected = ser is not None and ser.is_open
    return {
        "connected": connected,
        "port": ser.port if connected else None
    }

@app.post("/connect/{port}")
def connect(port: str):
    global ser
    try:
        ser = serial.Serial(port, 9600, timeout=5)
        time.sleep(2)
        return {"connected": True, "port": port}
    except Exception as e:
        raise HTTPException(status_code=500, detail=str(e))

@app.post("/command")
def command(body: Command):
    response = send(body.cmd)
    return {"sent": body.cmd, "response": response}

@app.post("/scene")
def scene(body: Scene):
    response = send(f"SC:{body.name.upper()}")
    return {"scene": body.name, "response": response}

@app.post("/led")
def led(body: Led):
    response = send(f"L:{body.color.upper()}:{body.value}")
    return {"color": body.color, "value": body.value, "response": response}

@app.post("/servo")
def servo(body: Servo):
    cmd = f"SV:{body.angle}:S" if body.slow else f"SV:{body.angle}"
    response = send(cmd)
    return {"angle": body.angle, "slow": body.slow, "response": response}

@app.post("/tone")
def tone(body: Tone):
    response = send(f"TN:{body.frequency}:{body.duration_ms}")
    return {"frequency": body.frequency, "duration_ms": body.duration_ms}