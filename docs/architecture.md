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
9. [Hard Parts](#hard-parts)
10. [File Reference](#file-reference)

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
    OA -->|screw terminal| ML
    OB -->|screw terminal| MR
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

* 5 x 7 cm perf board. Parts are soldered in and joined by bare wire underneath.
* Holes are named by row and column: rows A (back) to X (front), columns 1 (left) to 18 (right).
* The full board is in KiCad: `kicad/perma-proto/perma-proto.kicad_pcb` (old perf board: `kicad/old/main-board/`).
* Every wire, with where it goes and why, is in `docs/guides/main-board-wiring.pdf`.

Seen from above. Each letter is a pin of that part; `.` is an empty hole.

```text
        1  2  3  4  5  6  7  8  9 10 11 12 13 14 15 16 17 18
   X     .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .     FRONT
   W     .  .  .  .  .  .  .  .  .  .  E  E  E  E  E  E  E  E
   V     .  S  .  .  .  .  .  .  .  .  .  1  .  .  1  .  .  .
   U     .  S  .  .  .  .  .  .  .  .  .  .  .  .  4  .  .  .
   T     .  S  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .
   S     .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .
   R     .  .  .  .  .  .  .  .  .  .  .  .  .  .  4  .  .  .
   Q     .  .  .  .  .  .  .  .  .  .  E  E  E  E  E  E  E  E
   P     C  .  C  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .
   O     .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .
   N     .  .  .  .  .  .  .  .  .  .  D  D  D  D  D  D  .  .
   M     .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .
   L     .  .  M  .  .  .  M  .  .  .  .  .  .  .  .  .  .  .
   K     .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .
   J     .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .
   I     .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .
   H     .  .  .  .  .  .  .  .  .  .  D  D  D  D  D  D  .  .
   G     .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .
   F     .  .  M  .  .  .  M  .  .  .  .  .  .  .  .  .  .  .
   E     .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .
   D     .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .
   C     .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .
   B     B  .  B  .  .  .  .  .  .  L  .  L  .  R  .  R  .  .
   A     .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .  .     BACK
        1  2  3  4  5  6  7  8  9 10 11 12 13 14 15 16 17 18
```

| Letter | Part | Holes |
| --- | --- | --- |
| E | ESP32-C3 brain, on 2 sockets, USB toward column 11 | W11 to W18 (5V, GND, 3V3, G4, G3, G2, G1, G0), Q11 to Q18 (G5, G6, G7, G8, G9, G10, G20, G21) |
| D | DRV8833 motor driver, on 2 sockets | N11 to N16 (IN4, IN3, GND, VCC, IN2, IN1), H11 to H16 (EEP, OUT1, OUT2, OUT3, OUT4, ULT) |
| M | Mini360 5V board, on 4 sockets | IN- F3, IN+ F7, OUT- L3, OUT+ L7 |
| B | Battery screw terminal | - B1, + B3 |
| L | Left motor screw terminal | B10 (OUT1), B12 (OUT2) |
| R | Right motor screw terminal | B14 (OUT3), B16 (OUT4) |
| S | Servo plug | GND T2, 5V U2, signal V2 |
| C | 470uF capacitor | - P1 (stripe), + P3 |
| 4 | 47k resistor | R15 (battery +) to U15 (G3) |
| 1 | 10k resistor | V15 (G3) to V12 (GND) |

* Wires underneath never cross. Where a wire passes a pin, it is soldered to it.
* Two insulated wires run on top, under the brain and the driver (solder them before plugging those in):
  * 3.3V: S13 to J11, so the driver's EEP pin is on.
  * Battery +: L10 to N10, a short hop over the ground wire.
* The motor and battery wires clamp into screw terminals, no plugs.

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
    BRD ---|"4 M2 x 6"| PLATE
    BOX ---|"4 M3 x 8"| PLATE
    PLATE ---|"2 M3 x 8"| HOOK
    PLATE ---|"4 M2 x 8 + nuts"| MOT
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
| M2 x 8 | 6 | motor brackets 4 (with nuts), servo arm 2 |
| M2 x 6 | 4 | main board |
| Inserts | 14 | all M3: plate 6 (3 mm long), servo box 6 + beam 2 (6 mm) |

* The battery tray M3 x 8 pokes out 2 mm under the plate. Check nothing sits there.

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
4. **Solder the main board.** Check 5V with the multimeter before the brain goes in.
5. **Put it together.** Motors, servo, beam, wheels, tray, servo box, bumper, hook.
6. **Wire it up.** Motors, battery, switch, servo.
7. **Drive it.**

## Safety

* **USB or battery, never both.** Turn the car off before plugging in USB.
* **Check 5V first.** Measure the 5V board before the brain goes in.
* **No power while soldering.** Unplug the battery.
* **Charge with its own charger.** Stop driving when the phone says the battery is low (about 6.6V).

## Hard Parts

| Problem | Plan |
| --- | --- |
| Screw terminal pins may not fit the perf board holes. | Drill those holes with a 1.2 mm bit. |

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
│   ├── perma-proto/       the main board (Adafruit Perma-Proto)
│   └── old/main-board/    the old 5 x 7 cm perf board
├── nx/                    NX part files, drawing PDFs and the assembly
├── stl/                   print files (chassis plate: ChassisPlate2.0)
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
