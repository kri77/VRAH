# VRAH - Villa Rolands Automatiske Historieforteller 
# Copyright (c) 2025 Kjetil Ringstad
# MIT License — see LICENSE file
# CLI tool for sending commands to the Arduino via serial port. Useful for testing and debugging without running the full API server.
# And also to use for a test to see if claude code can talk directly to the arduino without needing the API server as an intermediary.

import sys
import serial
import serial.tools.list_ports

def find_arduino():
    ports = serial.tools.list_ports.comports()
    for port in ports:
        if any(x in port.description.lower() 
               for x in ['arduino', 'ch340', 'usb serial']):
            return port.device
    return ports[0].device if ports else None

def send(cmd):
    port = find_arduino()
    if not port:
        print("ERROR: Arduino not found")
        sys.exit(1)

    ser = serial.Serial()
    ser.port = port
    ser.baudrate = 9600
    ser.dtr = False      # no reset, no 2 second wait
    ser.timeout = 5
    ser.open()

    ser.write((cmd + '\n').encode())
    response = ser.readline().decode().strip()
    ser.close()
    print(response)

if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("Usage: python cli.py <command>")
        print("Examples:")
        print("  python cli.py SC:THUNDER")
        print("  python cli.py L:R:1")
        print("  python cli.py SV:90:S")
        sys.exit(1)

    send(sys.argv[1])