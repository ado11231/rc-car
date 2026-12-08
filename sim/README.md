# Simulation

Runs the car's real `drive.c` and `battery.c` in [Wokwi](https://wokwi.com), with a fixed joystick pattern instead of the phone.

| In the sim | On the car |
| --- | --- |
| Servo on G0 | Steering servo |
| LEDs on G7, G10, G6, G5 | Motor driver IN1 to IN4 |
| Slider on G3 | Battery reading |

It checks steering both ways, the 70% motor limit, forward and back, the 0.5 s auto-stop, and the battery %.

## Run

```sh
idf.py set-target esp32c3
idf.py build
```

Then in VS Code with the Wokwi extension: **F1 → Wokwi: Start Simulator**.
