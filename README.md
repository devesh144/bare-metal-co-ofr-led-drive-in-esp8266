# ESP8266 Bare-Metal C Firmware Projects (ESP8266_RTOS_SDK)

Register-level bare-metal C firmware projects for the ESP8266, built using the ESP8266_RTOS_SDK in WSL2. Covers GPIO control, timers, UART serial communication, register dumpers, a CLI parser, an internal UART loopback tester, and a custom variadic `mini_printf()`.

---

## 1. Repository & File Structure

Each project folder inside `/mnt/d/c_projects` is a standalone target containing the following files:

- **@CMakeLists.txt`** (root): Defines the ESP-IDF root project and includes the SDK cmake build system.
- **@main/CMakeLists.txt`**: Registers `main.c` as a component source file.
- **`main/bm.h`**: Bare-metal memory-mapped register macros (`REG32`), GPIO mux/direction/output macros, and timing delays.
- **`main/bm_uart.h`**: Register-level UART0 driver (`bm_putc`, `bm_puts`, `bm_getc`, `bm_print_int`, `bm_print_hex`, `mini_printf`).
- **`main/main.c`**: Application entry point (`app_main`) containing the firmware logic for that project.

---

## 2. Attach USB Serial Port from Windows to WSL2

Before flashing, pass the ESP8266 USB-to-Serial adapter (CP210x / CH340) from Windows to WSL2. Open **Windows PowerShell (Administrator)*** and run:

```powershell
# 1. List connected USB devices and note the BUSID (e.g., 1-4)
usbipd list

# 2. Bind the device (only needed once per device)
usbipd bind --busid <BUSID>

# 3. Attach the device to WSL2
usbipd attach --wsl --busid <BUSID>
```

Verify in your WSL2 terminal that `/dev/ttyUSB0` appears:
```bash
ls -l /dev/ttyUSB*
```

---

## 3. Activate Python Virtual Environment & ESP8266 RTOS SDK (WSL2)

Activate the Python virtual environment (`venv`) and export the toolchain and SDK paths every time you open a new terminal session:

```bash
source ~/esp/venv/bin/activate
export IDF_PATH=~/esp/ESP8266_RTOS_SDK
export PATH="$PATH:$HOME/esp/xtensa-lx106-elf/bin"
```

*Verification:* Your shell prompt now starts with `(venv)`.

---

## 4. Build, Flash, and Monitor Execution

Navigate into any project directory, compile the firmware, flash it to the ESP8266, and open the serial monitor at 115200 baud:

```bash
cd /mnt/d/c_projects/<project_folder>

# 1. Compile the firmware binary
idf.py build

# 2. Flash the ESP8266 and open the serial monitor
idf.py -p /dev/ttyUSB0 flash monitor
```

### Serial Monitor Controls
- - **Exit `idf.py monitor`:** Press `Ctrl + ]`
- - **Alternative raw serial terminal (`picocom`):** 
  ```bash
  picocom -b 115200 /dev/ttyUSB0
  ```
  Press `Ctrl + A`, release, then press `Ctrl + X` to exit `picocom`.
