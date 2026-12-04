# ESP8266 Bare-Metal C Projects (ESP8266_RTOS_SDK)

Bare-metal register-level C firmware projects for the ESP8266 (GPIO, timers, UART serial, register dumpers, CLI parser, loopback tester, and mini_printf).

---

## 1. Attach USB Serial Port from Windows to WSL2
Run in Windows PowerShell (Administrator):
```powershell
usbipd list
usbipd bind --busid <BUSID>
usbipd attach --wsl --busid <BUSID>
```
Verify in WSL:
```bash
ls -l /dev/ttyUSB*
```

---

## 2. Activate ESP8266 RTOS SDK Environment (WSL)
```bash
source ~/esp/venv/bin/activate
export IDF_PATH=~/esp/ESP8266_RTOS_SDK
export PATH="$PATH:$HOME/esp/xtensa-lx106-elf/bin"
```

---

## 3. Build, Flash, and Monitor Firmware
```bash
cd /mnt/d/c_projects/<project_folder>
idf.py build
idf.py -p /dev/ttyUSB0 flash monitor
```
- Exit monitor: Ctrl + ]
- Raw serial terminal: picocom -b 115200 /dev/ttyUSB0 (exit with Ctrl+A then Ctrl+X)
