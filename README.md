# Arduino Train Control Simulation

## Summary

This project is an Arduino Mega train control simulation.

It simulates a train moving between different stations. The system uses LEDs, an LCD screen, a keypad, traffic lights, a servo motor, and a siren.

The user can choose different train routes using the keypad. The LCD shows the current status of the system, such as the current station, the next station, route choices, emergency stop, door status, and resume mode.

The project also includes a safety system. If there is danger, the train can stop immediately, and the door can be opened or closed using the keypad.

## Project Idea

The main idea of this project is to create a simple smart train station simulation.

The train moves from one station to another. Each station is represented by an LED. When the train reaches a station, the LCD displays the current station and the next station.

The keypad allows the user to choose the route. The system also controls a servo motor that works like a train door or gate.

## How the System Works

When the system starts, the LCD displays a starting message.

After that, the train starts moving between stations. The LEDs show the train position. The LCD gives information to the user during the simulation.

At some stations, the user can choose the next route using the keypad.

## LCD Output

The LCD screen is used to display important information.

It can show:

- Starting system
- Current station
- Next station
- Route choices
- Emergency stop
- Door open
- Door closed
- Resume mode
- Train continues

This helps the user understand what is happening in the system.

## Keypad Control

The keypad is used to control the train system.

Main buttons:

- Button 1: Choose route 1
- Button 2: Choose route 2
- Button 3: Choose route 3
- Button 4: Choose route 4
- Button 5: Choose route 5
- Button A: Emergency stop
- Button B: Resume the train
- Button C: Open or close the door during emergency mode

## Emergency Stop System

The emergency system is an important part of this project.

When the user presses button A, the train stops immediately. The danger traffic light becomes red, and the LCD shows an emergency stop message.

During emergency mode, the user can press button C to open or close the door.

The LCD shows the door status:

- Door: OPEN
- Door: CLOSED

This is useful because, in a real situation, passengers may need to leave the train safely.

## Resume Mode

To continue the system after danger, the user presses button B.

Before the train moves again, the door closes automatically for safety.

After that, the danger traffic light becomes yellow for a few seconds. Then it becomes green, and the LCD shows that the train continues.

## Hardware Used

- Arduino Mega
- LCD I2C 20x4
- Servo motor
- Keypad
- LEDs
- Traffic light LEDs
- Siren or buzzer
- Breadboard
- Jumper wires

## Libraries Used

- Servo
- LiquidCrystal_I2C
- Wire

## Main File

The main Arduino code is in:

`TrainStationSimulation.ino`

## Author

Tarek Baroud  
