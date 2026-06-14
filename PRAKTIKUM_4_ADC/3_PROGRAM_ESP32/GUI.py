import tkinter as tk
import serial
import threading

# Buka port serial komunikasi perangkat keras (Sesuaikan COM3 dengan port asli)
ser = serial.Serial('COM3', 115200, timeout=1)

def read_serial():
    while True:
        if ser.in_waiting > 0:
            data = ser.readline().decode('utf-8').strip()
            
            if data.startswith("VOLT:"):
                vals = data.split(":")[1].split(",")
                if len(vals) == 2:
                    lbl_pot.config(text=f"Potensiometer: {vals[0]} V")
                    lbl_ldr.config(text=f"Photoresistor: {vals[1]} V")

root = tk.Tk()
root.title("Dual ADC Voltage Monitor")
root.geometry("350x150")

lbl_pot = tk.Label(root, text="Potensiometer: 0.00 V", font=("Arial", 16, "bold"), fg="blue")
lbl_pot.pack(pady=10)

lbl_ldr = tk.Label(root, text="Photoresistor: 0.00 V", font=("Arial", 16, "bold"), fg="green")
lbl_ldr.pack(pady=10)

threading.Thread(target=read_serial, daemon=True).start()

root.mainloop()