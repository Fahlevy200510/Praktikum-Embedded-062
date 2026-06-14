import tkinter as tk
import serial
import threading

# Konfigurasi port serial (Ubah 'COM3' sesuai dengan port yang terdeteksi)
ser = serial.Serial('COM3', 115200, timeout=1)

def send_command(cmd):
    ser.write((cmd + '\n').encode('utf-8'))

def read_serial():
    while True:
        if ser.in_waiting > 0:
            data = ser.readline().decode('utf-8').strip()
            if data.startswith("STATUS:"):
                # Memecah data status, contoh "STATUS:1,0"
                states = data.split(":")[1].split(",")
                lbl_led1.config(text=f"LED 1: {'ON' if states[0]=='1' else 'OFF'}")
                lbl_led2.config(text=f"LED 2: {'ON' if states[1]=='1' else 'OFF'}")

# Setup GUI Tkinter
root = tk.Tk()
root.title("UART LED Monitor & Control")
root.geometry("300x200")

tk.Button(root, text="LED 1 ON", command=lambda: send_command("LED1_ON")).pack(pady=5)
tk.Button(root, text="LED 1 OFF", command=lambda: send_command("LED1_OFF")).pack(pady=5)
tk.Button(root, text="LED 2 ON", command=lambda: send_command("LED2_ON")).pack(pady=5)
tk.Button(root, text="LED 2 OFF", command=lambda: send_command("LED2_OFF")).pack(pady=5)

lbl_led1 = tk.Label(root, text="LED 1: OFF", font=("Arial", 12, "bold"))
lbl_led1.pack(pady=5)
lbl_led2 = tk.Label(root, text="LED 2: OFF", font=("Arial", 12, "bold"))
lbl_led2.pack(pady=5)

# Menjalankan thread terpisah untuk membaca data UART masuk
threading.Thread(target=read_serial, daemon=True).start()

root.mainloop()
