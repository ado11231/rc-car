<h3 align="center">aliftmobile</h3>

<p align="center">BE1200 CAD · Section 2 · Team 8<br/>Adnan Alagic · Kai McEachern · Alif Ahmed · Mohanad Thabet</p>

<!-- Car photo goes here, e.g.
![aliftmobile](docs/renders/car.jpg)
-->

## Overview

* A 3D printed RC car controlled from a phone over its own WiFi network. No app required.
* Rear wheel drive with servo steering, a 0.5 s safety stop and live battery level.
* 7 printed parts. The electronics are bought.

## Team

| Name | Role |
| --- | --- |
| Adnan Alagic | Electronics, main board, firmware, control page |
| Kai McEachern | Chassis plate, front bumper, assembly |
| Alif Ahmed | Steering beam, antenna, assembly |
| Mohanad Thabet | Battery tray, servo box, tow hook |

## Building Firmware

Requires [ESP-IDF](https://docs.espressif.com/projects/esp-idf/en/stable/esp32c3/get-started/index.html) v6.0.

```sh
. ~/esp/esp-idf/export.sh   # once per terminal
cd firmware
idf.py build flash monitor
```

## Driving

1. Connect to the WiFi network `rc-car` (password `drive1234`).
2. Open `http://192.168.4.1`.
3. Left stick: throttle. Right stick: steering.

## Documentation

* **Design:** [Architecture](docs/architecture.md)
* **Board:** [KiCad file](kicad/perma-proto/perma-proto.kicad_pcb) · [Old perf board](kicad/old/main-board/main-board.kicad_pcb) · [Layout](docs/architecture.md#the-main-board)
* **Wiring:** [Power](docs/architecture.md#power-wiring) · [Signals](docs/architecture.md#signal-wiring)
* **Parts:** [NX files](nx/) · [Drawings](nx/pdf/) · [STL files](stl/) · [Parts list](docs/full-parts-list.md)
* **Assembly:** [NX assembly](nx/assembly/) · [Fasteners](docs/architecture.md#how-the-parts-bolt-together)
* **Sketches:** [Car views](docs/sketches/car-views.pdf) · [Labeled parts](docs/sketches/car-parts-labeled.pdf)
* **Renders:** [Part renders](docs/renders/)
* **Code:** [Firmware](firmware/main/) · [Control page](firmware/main/assets/index.html)
* **Build:** [Build order](docs/architecture.md#build-order) · [Safety](docs/architecture.md#safety)
