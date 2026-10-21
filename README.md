# **DC Motor Switching Circuit**

First time using TinkerCad: using an Arduino Uno R3 to control a DC motor through an NPN transistor switch, with proper current-limiting (1kOhm) and flyback protection by using a diode that creates a safe place for the voltage spike created by the motor when it turns off. This was built in TinkerCad, as I mentioned earlier, and is the beginning for future projects in power electronics.

## Schematic

![Schematic](Schematics.png)

## **What this project does**

An Arduino digital pin (number 9\) sends a current to the NPN transistor’s base through a resistor (1kOhm), which limits how much current the Arduino digital pin has to supply to the resistor. This signal then determines whether the transistor will allow a separate current from a 9V battery to flow or not. This is the core building block behind almost every motor driver circuit — a small signal controlling a large load through a protected switching element.

## **Circuit overview**

**Components:**

* Arduino Uno  
* NPN transistor (2N2222 or equivalent)  
* DC motor  
* Battery (separate power source for the motor)  
* 1kΩ resistor (base current limiting)  
* Flyback diode (1N4007 or equivalent)

**Signal path:**

Arduino Pin 9 → 1kΩ Resistor → Transistor Base  
Battery (+) → Motor → Transistor Collector  
Transistor Emitter → Battery (–) → Arduino GND (common ground)  
Flyback Diode → placed in parallel with the motor, reverse-biased

## **Why each component is there**

**The base resistor (1kΩ):** Without it, the Arduino pin pushes more and more current through the wire to the NPN transistor, which can cause the Arduino Uno R3 to overheat or even malfunction (the Uno's per-pin limit is 40mA). It helps to limit the current to a safe level while fully turning on the transistor.

**The transistor:** It is a switch that controls the current. A small current into the base allows a much larger current to flow from the battery, through the motor, into the collector and out of the emitter to ground — that is the reason a 5V Arduino pin can control a DC motor that needs much more current than that.

**The common ground:** The Arduino's ground must be tied to the battery's ground. Without a shared ground, the Arduino's 5 V signal has no common reference point with the battery circuit, so the base current has no return path and the transistor won't switch reliably.

**The flyback diode:** Motors are inductive loads — when the transistor switches off, the current suddenly stops flowing through the DC motor. The collapsing magnetic field sends a high voltage back into the circuit, which can damage the transistor during repetitive use. With a diode, that spike has a safe path to dissipate. The diode is wired in reverse-bias across the motor, normally blocking current, and only conducts during that brief switching-off moment.

## Calculations

**Base current** (Arduino pin → 1 kΩ resistor → base):

I_B = (5 V − 0.7 V) / 1 kΩ ≈ 4.3 mA

**Is that enough to switch the motor fully on?**
To saturate the transistor (use it as a switch, not an amplifier), the rule of thumb is I_B ≥ I_C / 10.

- Motor current: I_C = ___ mA (measured in Tinkercad)
- Needed base current: I_C / 10 = ___ mA
- 4.3 mA ≥ ___ mA ✔

**Within the 2N2222's limits?**
The 2N2222 handles up to 600 mA collector current, so ___ mA is well within its rating.

**Arduino pin safety:** 4.3 mA is far below the 20 mA recommended per pin.

## **Code**

void setup() {  
  pinMode(9, OUTPUT);  
}

void loop() {  
  digitalWrite(9, HIGH);  
  delay(1000);  
  digitalWrite(9, LOW);  
  delay(1000);  
}

This turns the motor on and off in 1-second intervals — proof that the Arduino is successfully switching the higher-current circuit through the transistor.

## **What I learned**

* How to size a current-limiting resistor for a transistor's base (and why skipping it blows past the Arduino's 40mA per-pin limit)  
* Why a shared ground reference is required when mixing multiple power sources in one circuit  
* Why inductive loads (motors) need flyback protection, and how a diode placed in parallel handles it  
* The general pattern (small signal → protected switch → larger power circuit) that scales up to more advanced motor drivers

## **Next step**

* Rebuild this circuit on physical hardware (breadboard) to confirm real-world behavior matches simulation

