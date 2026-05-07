import serial
import requests

ser = serial.Serial('COM5',115200)   # CHANGE COM

ESP = "http://192.168.4.1"

servoMode = False
lastMode = 1

while True:
    try:
        line = ser.readline().decode().strip()
        x,y,fire,mode = map(int,line.split(","))

        # MODE SWITCH
        if mode == 0 and lastMode == 1:
            servoMode = not servoMode
            print("Mode:", "SERVO" if servoMode else "CAR")

        lastMode = mode

        # convert joystick
        x = int((x-512)/5)
        y = int((y-512)/5)

        # SEND DATA
        if not servoMode:
            url = f"{ESP}/data?mx={x}&my={y}&ax=0&ay=0"
        else:
            url = f"{ESP}/data?mx={x}&my=0&ax=0&ay={y}"

        requests.get(url)

        # FIRE
        if fire == 0:
            print("FIRE 🔥")
            requests.get(f"{ESP}/FIRE")

    except Exception as e:
        print("Error:", e)