# Unreal Engine 5 Chaos Vehicle

A physically simulated four-wheeled vehicle built in **Unreal Engine 5.9** using **C++** and **Chaos Physics**. 

This project explores vehicle dynamics, suspension tuning, drivetrain simulation, and real-time physics telemetry debugging.

---

## Showcase

### Road and Obstacles Test 
Demonstrating acceleration, steering response, collisions, and weight transfer on a relatively flat surface with physical obstacles.

![Vehicle Road Test](Public/ue_vehicle_road.gif)

### Bumpy Terrain and Suspension Test
Testing wheel suspension, damping, engine torque, and chassis stability on a rough terrain.

![Vehicle Bumpy Test](Public/ue_vehicle_bumpy.gif)

Real-time debug telemetry (for when you feel like an F1 engineer).

![Vehicle Full Telemetry Test](Public/ue_vehicle_fulltelemetry.gif)

---

## Features
* **C++ Vehicle Architecture:** Custom vehicle pawn and movement setup powered by Unreal's `ChaosWheeledVehicleMovementComponent`.
* **Suspension & Wheel Physics:** Tuned spring rates, damping, tire slip, etc.
* **Drivetrain & Transmission:** Configured engine torque curve, steering, and differential setup.
* **Blueprints for High-level Logic:** Wheel animation, demo scene controller. 

---

## Inspiration

A couple of fun talks on vehicle physics that I liked:

* **[Wassimulator – Programming Vehicles in Games (BSC 2025)](https://www.youtube.com/watch?v=MrIAw980iYg)**
* **[Vehicle Physics and Tire Dynamics in Just Cause 4 (GDC)](https://www.youtube.com/watch?v=0jsENVOmkxc)**
