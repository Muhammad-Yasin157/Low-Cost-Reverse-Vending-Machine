# Reverse Vending Machine (Concept Prototype)

A small concept prototype of a reverse vending machine that accepts recyclable items
(cans and PET bottles) and rejects others. It consists of a CAD concept model and a
simulation of the control logic. No physical machine has been built.

![Closed design](CAD%20Views.png)

## Features
- CAD concept: frame, front panel with 110 mm inlet, intake tube, LED ring, proximity sensor, camera, bin floor, see-through side and back panels, top cover
- Example cans and bottles showing how accepted items are stored
- Arduino control logic: object detection, accept or reject decision, green/red indication, servo flap

## How it works
```mermaid
flowchart TD
    A[Wait] --> B{Object closer than 15 cm?}
    B -- No --> A
    B -- Yes --> C{Metal can or PET bottle?}
    C -- Yes --> D[Green LED, open flap for 2 s]
    C -- No --> E[Red LED for 2 s]
    D --> F[Wait until object is removed]
    E --> F
    F --> A
```

**Simulated inputs:** material identification is not implemented. One switch stands in for an
inductive (metal) sensor and another for a camera-based PET classification.

## Run the simulation
1. Create a new Arduino Uno project on [Wokwi](https://wokwi.com).
2. Copy in [`sketch.ino`](sketch.ino) and [`diagram.json`](diagram.json), and add the `Servo` library.
3. Press Play, set the switches, then set the sensor distance below 15 cm.

| Item | Upper switch (metal) | Lower switch (PET) | Result |
|---|---|---|---|
| Can | Right | Left | Accepted, green |
| PET bottle | Left | Right | Accepted, green |
| Other | Left | Left | Rejected, red |

![Test results](wokwi_test_results.png)

## Pin map
| Component | Arduino pin |
|---|---|
| HC-SR04 TRIG / ECHO | 9 / 10 |
| Metal switch / PET switch | 2 / 3 |
| Green LED / Red LED (220 ohm) | 5 / 6 |
| Servo flap | 11 |

The flap and servo are not yet modelled in CAD.

## Project files
| File | What it is |
|---|---|
| [Demo video](Reverse_Vending_Machine_Demo.mp4) | Concept animation of the machine |
| [Report](Report%20%28RVM%29.pdf) | Full project report |
| [CAD Front](CAD%20Front.png) | Front picture of the model |
| [CAD Views](CAD%20Views.png) | Front and back pictures |
| [sketch.ino](sketch.ino) | Arduino code |
| [diagram.json](diagram.json) | Wokwi circuit |
| [libraries.txt](libraries.txt) | Required library |
| [Circuit picture](wokwi_circuit.png) | Circuit in Wokwi |
| [Test results](wokwi_test_results.png) | Simulation output |
| [LICENSE](LICENSE) | MIT licence |

## Future work
- Camera-based image classification of bottles
- Inductive sensor for metal detection
- Model the reject flap, an emptying door and mounting hardware
- Build and test a physical prototype

## Team
Muhammad Yasin and Inamullah, Mechanical Engineering, NED University of Engineering & Technology

Project given by the Smart City Lab, CS Department, NED University. Supervision Dr. Khurram.

Full report: [Report (PDF)](Report%20%28RVM%29.pdf)
