# Architecture

* How the car is built and wired, and how the code will run it.
* Drawings: [drawings](drawings/).

## Contents

1. [Overview](#overview)
2. [Power Wiring](#power-wiring)
3. [Signal Wiring](#signal-wiring)
4. [The Main Board](#the-main-board)
5. [How The Parts Bolt Together](#how-the-parts-bolt-together)
6. [The Code](#the-code)
7. [Build Order](#build-order)
8. [Safety](#safety)
9. [File Reference](#file-reference)

## Overview

* A small RC car you drive from your phone. 202 mm long, about 5 mph.
* The brain (ESP32-C3) makes its own Wi-Fi. Join it, open the page, drive with the joystick. No app.
* Rear motors drive, a servo steers the front wheels.
* Battery level shows on the phone.
* Every part unplugs from the main board, so any part can be swapped without soldering.
* 7 printed parts. Everything else is bought.
* Code is plain C on ESP-IDF.

## Power Wiring

```mermaid
flowchart LR
    BAT["Battery<br/>2S LiPo<br/>7.4V (8.4V full)"]
    JST["JST plug"]
    SW["On/off switch"]

    subgraph BOARD["Main board"]
        direction TB
        PT["Power terminal<br/>+ and GND"]
        DRV["DRV8833<br/>VCC"]
        MINI["Mini360<br/>IN+ → OUT+"]
        DIV["47k / 10k<br/>divider"]
        CAP["470uF<br/>capacitor"]
        C3["ESP32-C3<br/>5V pin"]
        SP["Servo plug<br/>5V"]
        G3["ESP32-C3<br/>G3"]
    end

    BAT --> JST --> SW --> PT
    PT -->|7.4V| DRV
    PT -->|7.4V| MINI
    PT -->|7.4V| DIV
    MINI -->|5V| C3
    MINI -->|5V| SP
    MINI -->|5V| CAP
    DIV -->|"1.47V when full"| G3

    classDef v7 fill:#fde4e1,stroke:#c0392b,color:#111
    classDef v5 fill:#fff0d9,stroke:#d68910,color:#111
    classDef sig fill:#e2edfb,stroke:#2e6fd8,color:#111
    class BAT,JST,SW,PT,DRV,DIV v7
    class MINI,CAP,C3,SP v5
    class G3 sig
    style BOARD fill:none,stroke:#888
    linkStyle 0,1,2,3,4,5 stroke:#c0392b,stroke-width:2px
    linkStyle 6,7,8 stroke:#d68910,stroke-width:2px
    linkStyle 9 stroke:#2e6fd8,stroke-width:2px
```

* Red = battery voltage. Orange = 5V. Blue = signal.
* All grounds join on the main board.
* The motors are 6V, so the code never runs them past about 70%.
* The Mini360 gives up to 1.8A at 5V. The capacitor stops the brain from resetting when the motors or servo kick in.

## Signal Wiring

```mermaid
flowchart LR
    subgraph C3["ESP32-C3 brain"]
        direction TB
        G7["G7"]
        G10["G10"]
        G6["G6"]
        G5["G5"]
        G0["G0"]
        G3["G3"]
    end

    subgraph DRV["DRV8833 motor driver"]
        direction TB
        IN1["IN1"]
        IN2["IN2"]
        IN3["IN3"]
        IN4["IN4"]
        OA["OUT1 / OUT2"]
        OB["OUT3 / OUT4"]
    end

    ML(["Left motor"])
    MR(["Right motor"])
    SV(["Servo"])
    DIV["47k / 10k divider<br/>(from the battery)"]

    G7 --> IN1
    G10 --> IN2
    G6 --> IN3
    G5 --> IN4
    IN1 --> OA
    IN2 --> OA
    IN3 --> OB
    IN4 --> OB
    OA -->|motor socket| ML
    OB -->|motor socket| MR
    G0 -->|servo plug| SV
    DIV --> G3

    classDef pin fill:#e2edfb,stroke:#2e6fd8,color:#111
    classDef part fill:#eeeeee,stroke:#333,color:#111
    class G7,G10,G6,G5,G0,G3,IN1,IN2,IN3,IN4,OA,OB pin
    class ML,MR,SV,DIV part
    style C3 fill:none,stroke:#888
    style DRV fill:none,stroke:#888
```

| Brain pin | Goes to | Job |
| --- | --- | --- |
| G0 | Servo plug | Steering |
| G3 | Middle of the 47k / 10k divider | Battery level |
| G7, G10 | Motor driver IN1, IN2 | Left motor |
| G6, G5 | Motor driver IN3, IN4 | Right motor |

* G2, G8 and G9 stay empty. The brain checks them at startup, so using them can stop it from booting.

## The Main Board

![Main board](renders/main-board.png)

* Adafruit Perma-Proto half size (81 x 51 mm, 30 rows). Each row has two strips of 5 joined holes (A to E, F to J), with a gap in the middle.
* Four rails run down the long sides. Left: + is battery (outer edge), − is GND. Right: + is 5V (inner), − is GND (outer edge).
* Every module plugs into sockets, so the ESP32, driver and Mini360 come out without desoldering.
* Insulated wires on top do the joining. The copper strips do the rest.
* Row 1 faces the front of the car. The ESP32's USB-C points that way.
* KiCad file: `kicad/perma-proto/perma-proto.kicad_pcb` (old perf board: `kicad/perfboard-design/`).

| Part | Holes |
| --- | --- |
| ESP32-C3, on two 8-pin sockets, USB-C toward row 1 | C3 to C10 (G5, G6, G7, G8, G9, G10, G20, G21), G3 to G10 (5V, GND, 3V3, G4, G3, G2, G1, G0) |
| DRV8833 motor driver (HW-627), on two 6-pin sockets | C13 to C18 (IN1, IN2, VCC, GND, IN3, IN4), G13 to G18 (ULT, OUT4, OUT3, OUT2, OUT1, EEP) |
| Mini360 5V board, on two 6-pin sockets | IN− C21, IN+ C25, OUT− G21, OUT+ G25 |
| Empty socket (the Mini360 only uses 4) | C22 to C24, C26, G22 to G24, G26 |
| Battery screw terminal, openings to the left edge | + C28, − C30 |
| Servo pins | signal (orange) I10, 5V (red) I11, GND (brown) I12 |
| Right motor socket | J14 (OUT4), J15 (OUT3) |
| Left motor socket | J16 (OUT2), J17 (OUT1) |
| 470uF capacitor | + right + rail, − (stripe) right − rail, row 9 |
| 47k resistor | E2 (battery +) to F2 (G3) |
| 10k resistor | J2 (G3) to the right − rail, row 2 |

| Wire | From | To |
| --- | --- | --- |
| IN4 | D3 (ESP G5) | D18 (driver IN4) |
| IN3 | E4 (ESP G6) | E17 (driver IN3) |
| IN1 | B5 (ESP G7) | B13 (driver IN1) |
| IN2 | A8 (ESP G10) | A14 (driver IN2) |
| 3.3V | F5 (ESP 3V3) | F18 (driver EEP) |
| Battery reading | H2 (47k / 10k joint) | H7 (ESP G3) |
| GND | E21 (left) | F21 (right) |
| Battery + | A2, A15, A25, A28 | left + rail |
| GND | A16, A21, A30 | left − rail |
| 5V | J3, J11, J25 | right + rail |
| GND | J4, J12, J21 | right − rail |

* D3–D18, E4–E17, F5–F18 and E21–F21 lie under the modules. Solder them before the sockets go on.
* Motor plugs: J14 red, J15 white, J16 white, J17 red. The left motor is flipped because it faces the other way.

## How The Parts Bolt Together

```mermaid
flowchart TB
    subgraph TOP["ON TOP (back to front)"]
        direction LR
        ANT["Antenna<br/>push fit"] --- TRAY["Battery tray<br/>+ battery"]
        BRD["Main board"]
        BTAB["Bumper tabs"] ---|"2 M3 x 8"| BOX["Servo box"]
    end

    PLATE["CHASSIS PLATE"]

    subgraph UNDER["UNDERNEATH (back to front)"]
        direction LR
        HOOK["Tow hook"]
        MOT["Rear motors<br/>+ rear wheels"]
        SERVO["Servo"] ---|"2 M2 x 8"| BEAM["Steering beam<br/>+ front wheels"]
        BUMP["Bumper tongue"]
    end

    TRAY ---|"2 M3 x 8"| PLATE
    BRD ---|"2 M3 standoffs"| PLATE
    BOX ---|"4 M3 x 8"| PLATE
    PLATE ---|"2 M3 x 8"| HOOK
    PLATE ---|"the brackets' own screws"| MOT
    PLATE ---|"its own 2 screws"| SERVO
    PLATE ---|"2 M3 x 8"| BUMP

    classDef printed fill:#e8e8e8,stroke:#333,color:#111
    classDef bought fill:#e2edfb,stroke:#2e6fd8,color:#111
    class ANT,TRAY,BOX,BTAB,HOOK,BEAM,BUMP,PLATE printed
    class BRD,MOT,SERVO bought
    style TOP fill:none,stroke:#888
    style UNDER fill:none,stroke:#888
    style PLATE stroke-width:3px
```

* Grey = printed. Blue = bought.
* The servo shaft is the steering pivot. The beam turns with the servo arm, 22 degrees each way.
* Front wheels spin on M3 x 30 bolts screwed into the beam ends. Drill the front wheel hubs to 3.2 mm first so they turn freely on the bolt. Rear wheels push onto the motor shafts.

| Screws | Count | Where |
| --- | --- | --- |
| M3 x 8 | 12 | servo box 4, bumper 4, tow hook 2, battery tray 2 |
| M3 x 30 + 4 washers | 2 | front wheels |
| M2 x 8 | 2 | servo arm to beam |
| Bracket screws (in the bracket bag) | 4 | motor brackets |
| M3 brass standoff + 2 M3 screws | 2 | main board (one screw up through the plate, one down through the board) |
| M3 brass inserts | 14 | plate 6, servo box 6, beam 2 |

* The battery tray M3 x 8 pokes out 2 mm under the plate. Check nothing sits there.
* The 4 printed board posts were sanded off the plate (they matched the old perf board). The Perma-Proto sits on 2 M3 brass standoffs, in holes drilled through the plate.
* Each motor bracket's back screw goes in a new hole, drilled a little behind the printed one (the printed holes did not line up).
* Washers are glued to the front bolt heads and beam ends so they stop moving.

## The Code

* Plain C on ESP-IDF, target esp32c3. The project is in `firmware/`. All code goes in `firmware/main/`.
* All five files are written: Wi-Fi, joystick page, servo, motors, auto-stop and battery reading.

| File | Job |
| --- | --- |
| `main.c` | Starts everything and blinks the onboard LED. |
| `wifi.c` | Makes the car's Wi-Fi. |
| `web.c` | Serves the joystick page, reads the joystick, sends the battery level. |
| `drive.c` | Motor speed and steering angle (PWM). Stops the car if the phone goes quiet. |
| `battery.c` | Reads G3 and turns it into a percent. |

```mermaid
flowchart LR
    PHONE(["Phone<br/>joystick page"])

    subgraph C3["ESP32-C3 (firmware/main/)"]
        direction LR
        WIFI["wifi.c<br/>car's Wi-Fi"]
        WEB["web.c<br/>page + joystick"]
        MAIN["main.c<br/>the boss"]
        DRIVE["drive.c"]
        BATT["battery.c"]
    end

    MOT(["Motors"])
    SV(["Servo"])
    DIV(["Battery<br/>divider"])

    PHONE -->|"1. joystick x, y"| WIFI
    WIFI --> WEB
    WEB -->|"2. x, y"| MAIN
    MAIN -->|"3. speed"| DRIVE
    MAIN -->|"3. angle"| DRIVE
    DRIVE --> MOT
    DRIVE --> SV
    DIV -->|"4. voltage"| BATT
    BATT -->|"5. percent"| WEB
    WEB -->|"6. battery %"| PHONE

    classDef file fill:#e2edfb,stroke:#2e6fd8,color:#111
    classDef part fill:#eeeeee,stroke:#333,color:#111
    class WIFI,WEB,MAIN,DRIVE,BATT file
    class PHONE,MOT,SV,DIV part
    style C3 fill:none,stroke:#888
```

* Blue = code files. Grey = things outside the code.
* Steps 1 to 6 repeat about 20 times a second.
* If `drive.c` hears nothing from the phone for half a second, it stops the motors and centers the steering.
* The page asks `/battery` every 2 seconds and shows the percent and voltage.

## Build Order

1. **Code setup.** Install ESP-IDF, set the target to esp32c3, run hello world.
2. **Breadboard test.** Add one part at a time with its code: Wi-Fi page, servo, motors, 5V board, battery reading, auto stop.
3. **Print and test fit.** Plate first, then the beam. Melt in the inserts.
4. **Solder the main board.** Hidden wires, sockets, parts, then the top wires. Meter test every step (no power).
5. **Check 5V.** Only the Mini360 plugged in, battery on: 5.1V on the servo pins.
6. **Put it together.** Motors, servo, beam, wheels, tray, servo box, bumper, hook.
7. **Center the servo.** Arm off, power on (it goes to center), power off, arm on straight across.
8. **Wire it up.** Motors, battery, switch, servo. Wheels up for the first run.
9. **Drive it.**

## Safety

* **USB or battery, never both.** Turn the car off before plugging in USB.
* **Check 5V first.** Measure the 5V board before the brain goes in.
* **No power while soldering.** Unplug the battery.
* **Charge with its own charger.** Stop driving when the phone says the battery is low (about 6.6V).

## File Reference

```text
rc-car/
├── README.md              front page on GitHub
├── blender/
│   ├── rc_car.blend       the 3D model
│   └── scripts/
│       ├── build_model.py   builds the 3D model and checks it
│       ├── make_drawings.py makes the drawing PDFs
│       └── render_part.py   makes the part pictures
├── kicad/
│   ├── README.md          how to open the board and load its colours
│   ├── aliftmobile-colors.json  KiCad colour theme for the board
│   ├── perma-proto/       the main board (Adafruit Perma-Proto, as built)
│   └── perfboard-design/  the old 5 x 7 cm perf board design (not built)
├── nx/                    NX part files, drawing PDFs and the assembly
├── stl/                   print files (chassis plate: ChassisPlate2.0)
├── sim/                   Wokwi simulation of the steering, motor and battery code
├── firmware/              the car's code (ESP-IDF project)
│   ├── CMakeLists.txt     names the project
│   ├── sdkconfig          chip settings (change with idf.py menuconfig)
│   └── main/
│       ├── CMakeLists.txt lists the .c files to build
│       ├── main.c         starts everything
│       ├── wifi.c         the car's Wi-Fi
│       ├── web.c          page, joystick, battery level
│       ├── drive.c        servo, motors, auto-stop
│       ├── battery.c      reads the battery on G3
│       └── assets/index.html  the joystick page
└── docs/
    ├── architecture.md    this file
    ├── assembly/          build guides: 1 brass inserts, 2 board soldering, 3 board wiring, 4 car assembly
    ├── drawings/          one drawing PDF per printed part, plus all-parts.pdf
    ├── renders/           part pictures (NN-name.png, NN-name-on-car.png)
    └── sketches/          car-views.pdf (4 views), car-parts-labeled.pdf (main parts named)
```

```sh
# build the model and check it (must show 0 everywhere)
Blender --background --factory-startup --python blender/scripts/build_model.py -- --check

# make all drawings
uv run --with matplotlib python blender/scripts/make_drawings.py

# make one picture
Blender --background blender/rc_car.blend --python blender/scripts/render_part.py -- --part "Chassis plate"
```

* `Blender` is `/Applications/Blender.app/Contents/MacOS/Blender` on a Mac.
