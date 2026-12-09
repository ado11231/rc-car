# rc-car (aliftmobile)

Adnan Alagic, Kai McEachern, Alif Ahmed, Mohanad Thabet<br/>
BE1200 Section 2: Team 8

<p align="center">
  <img src="docs/photos/side.jpg" alt="Side view of the car" width="56%">
  <img src="docs/photos/top.jpg" alt="Top view of the car and main board" width="42%">
</p>
<p align="center">
  <img src="docs/photos/controller.jpg" alt="Phone control page" width="45%">
  <img src="docs/photos/driving.gif" alt="The car driving" width="53%">
</p>

## Overview

* Our final project for BE1200 Basic Engineering I: CAD and 3D Printing.
* A 3D printed RC car driven from any phone browser over the car's own Wi-Fi network, with no app to install.
* Rear-wheel drive from two N20 gear motors, with servo steering on the front wheels.
* An ESP32-C3 serves the control page and runs the motors and steering. The car stops on its own if the phone loses signal for 0.5 s.
* Live battery voltage and charge level are shown on the controller.
* Seven custom parts designed in Siemens NX and 3D printed. The electronics are provided/bought.
* The firmware is written in C, and all the electronics are soldered onto one Perma-Proto board.

## Team

| Name | Role |
| --- | --- |
| Adnan Alagic | Electronics, Main Board, Firmware, Control Page |
| Kai McEachern | Chassis Plate, Front Bumper, Assembly |
| Alif Ahmed | Steering Beam, Antenna, Assembly |
| Mohanad Thabet | Battery Tray, Servo Box, Tow Hook |

## Building Firmware

Requires [ESP-IDF](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c3/get-started/index.html) v6.0.

```sh
. ~/esp/esp-idf/export.sh   # once per terminal
cd firmware
idf.py build flash monitor
```

## Project Structure

```
firmware/   C code for the ESP32-C3 and the phone control page
sim/        Wokwi simulation of the firmware
kicad/      Main board layout (Perma-Proto) and the old perf board
nx/         NX parts, assembly and PDF drawings
stl/        Print files
docs/       Architecture, parts list, build guides, sketches, renders, photos
```

## Driving

1. Flip the power switch to **I**.
2. Connect to the WiFi network `rc-car` (password `drive1234`).
3. Open `http://192.168.4.1`.
4. Left stick: throttle. Right stick: steering.

## Documentation

* **Design:** [Architecture](docs/architecture.md)
* **Board:** [Board picture](docs/renders/main-board.png) · [KiCad file](kicad/perma-proto/perma-proto.kicad_pcb) · [Old perf board](kicad/perfboard-design/perfboard-design.kicad_pcb) · [Layout](docs/architecture.md#the-main-board)
* **Wiring:** [Power](docs/architecture.md#power-wiring) · [Signals](docs/architecture.md#signal-wiring)
* **Parts:** [NX files](nx/) · [Drawings](nx/pdf/) · [STL files](stl/) · [Parts list](docs/full-parts-list.md)
* **Assembly:** [Build guides](docs/assembly/) · [NX assembly](nx/assembly/) · [Fasteners](docs/architecture.md#how-the-parts-bolt-together)
* **Sketches:** [Car views](docs/sketches/car-views.pdf) · [Labeled parts](docs/sketches/car-parts-labeled.pdf)
* **Renders:** [Part renders](docs/renders/)
* **Code:** [Firmware](firmware/main/) · [Control page](firmware/main/assets/index.html) · [Simulation](sim/)
* **Build:** [Build order](docs/architecture.md#build-order) · [Safety](docs/architecture.md#safety)
