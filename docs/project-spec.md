# Kinetic Art Project Specification: 24-Hour Analog Clockwork Sculpture (V11 \- Working Bill of Materials)

## 1\. Project Overview

A mechanical, kinetic sculpture functioning as a true 24-hour analog clock, designed for wall mounting. Driven by an off-center bottom-mounted NEMA 17 stepper motor via an internal ring gear and calculated gear train, the mechanism displays hours, minutes, and seconds on coaxial hands. The design prioritizes fabricated wooden gear trains, precision laser-cut elements, 3D-printed structural and mechanical components, and standardized hardware integration, governed by a Pimoroni PGA2350 microcontroller and RM2 wireless breakout, powered by an integrated dual-output PSU.

The primary-drive layout is now being developed in Fusion. See
[Primary drive layout](primary-drive-layout.md) for the current placement,
provisional dimensions, and modeling scope. Motor placement refers to the numeral
**12 on the 24-hour dial**, with 00/24 at the top and hours increasing clockwise.

---

## 2\. Design Constraints & Fabrication Parameters

### 3D Printing (Prusa Core One Gen2 with INDX)

* **Material & Precision:** Optimized for engineering filaments (PETG, ABS, or PLA/CF) utilizing multi-material or high-speed deposition capabilities for complex structural mounts, spacers, gear hubs, and indicator hand housings.  
* **Volume Constraints:** Bounded by the build volume of the Prusa Core One Gen2.

### Laser Cutting (TwoTrees TS3 10W Diode Laser)

* **Maximum Work Envelope & Solid Part Limit:** 200mm × 300mm cutting area. All laser-cut wooden gears, structural chassis sandwiches, and wall-mounting brackets (fabricated from 1/4-inch maple plywood) must fit completely within this 200mm × 300mm envelope as single, solid, un-tiled parts.

### Hardware Standards

* **Fasteners:** Metric M3 socket head cap screws, threaded inserts, and nuts utilized universally across the assembly for modularity, ease of maintenance, and precise alignment.

---

## 3\. Kinetic, Mechanical Architecture & Gear Ratio Calculations

* **Chassis & Mounting:** Framed between precision laser-cut 1/4-inch maple plywood sandwich plates, engineered with integrated mounting points for secure **wall installation**.  
* **Power Source & Primary Drive:**  
  * **Actuator:** NEMA 17 stepper motor mounted at the **12-hour numeral** of the 24-hour dial (bottom center with 00/24 at the top).  
  * **Primary Reduction:** A pinion fixed to the motor shaft meshes directly with a much larger **internal toothed gear (ring gear)** centered on the clock axis. Initial layout: 20-tooth pinion, 100-tooth ring, module 1.5 mm, giving 5:1 reduction; dimensions remain provisional.  
* **Target Ratios & Mathematical Breakdown (24-Hour Dial System):**  
  * **Overall Ratio Requirement:** 1:1440 ratio between the minute rotation and the 24-hour hour-hand rotation (completing one full 24-hour revolution per day).  
  * **Seconds to Minutes Train:** Standard 60:1 compound gear train using high-density functional gears to maximize the steampunk aesthetic.  
* **Axis Configuration:** Concentric (coaxial) output shafts for second, minute, and 24-hour hour hands, supported by low-friction 3D-printed or sleeved journals utilizing M3 shafts/spacers.

---

## 4\. Control Electronics, Power & Closed-Loop Feedback

* **Microcontroller Unit (MCU):** Pimoroni PGA2350 board, leveraging the advanced Raspberry Pi RP2350 platform with an abundant GPIO count.  
* **Network & Connectivity:** Pimoroni RM2 breakout module providing reliable wireless/network integration to synchronize time via NTP (Network Time Protocol) on startup and periodic intervals.  
* **Power Architecture (Integrated Dual-Output PSU):**  
  * **Selected Power Supply Unit:** Mean Well RD-85A dual-output enclosed switching power supply \[cite: 1.2.1, 1.2.5\].  
  * **12V Rail (V2):** Delivers up to 4A to power the NEMA 17 stepper motor and TMC2209 driver \[cite: 1.2.5\].  
  * **5V Rail (V1):** Delivers up to 8A to safely supply logic power directly to the PGA2350, RM2 breakout, and the 24 Hall effect sensors \[cite: 1.2.5\].  
  * **Common Ground:** Internal star-ground tying both output returns to AC safety earth.  
* **Absolute Homing & Indicator Identification (Direct GPIO Mapping):**  
  * **Hall Effect Switch Array:** 24 digital Hall effect switches positioned precisely at the 24 hour marks around the dial perimeter, wired directly to dedicated individual GPIO pins on the PGA2350.  
  * **Indicator Magnets & Velocity Sensing:** Small neodymium magnets embedded in each clock hand/indicator. Because each hand (seconds, minutes, 24-hour hours) sweeps through the switch array at radically different velocities, the MCU identifies and indexes each specific indicator by measuring the exact step count interval required to travel from one switch to the next.

---

## 5\. Working Bill of Materials (BOM) — Work in Progress

| Category | Item / Description | Qty | Source / Reference Link | Status |
| :---- | :---- | :---- | :---- | :---- |
| **Actuation (MOT-001)** | Iverntech NEMA 17 stepper motor, 42 x 23 mm (user-specified size) | 1 motor | [Amazon, ASIN B07PMWQ21T](https://www.amazon.com/Iverntech-Stepper-Extruder-Printer-4-Lead/dp/B07PMWQ21T?th=1) | Selected by user; specifications pending verification |
| **Electronics** | BIGTREETECH TMC2209 V1.3 Stepper Driver | 1 | [BIGTREETECH TMC2209 Driver](https://biqu.equipment/) | Selected |
| **Microcontroller** | Pimoroni PGA2350 Board | 1 | [Pimoroni PGA2350](https://shop.pimoroni.com/) | Selected |
| **Connectivity** | Pimoroni RM2 Wireless Breakout | 1 | [Pimoroni RM2 Breakout](https://shop.pimoroni.com/) | Selected |
| **Power Supply** | Mean Well RD-85A Dual-Output PSU (12V/5V) | 1 | [Mean Well RD-85A](https://www.meanwell.com/) | Selected |
| **Sensors** | Digital Hall Effect Sensor Modules | 24 | *TBD (Supplier links to be added)* | WIP |
| **Hardware** | M3 Socket Head Cap Screws, Nuts & Inserts | As Req. | *TBD (Fastener assortments)* | WIP |
| **Materials** | 1/4-inch Maple Plywood Sheets | As Req. | *TwoTrees TS3 Laser Compatible* | WIP |
| **Filament** | Engineering Filament (PETG / PLA-CF for Prusa) | As Req. | *Prusa Research / Spools* | WIP |

### MOT-001: motor selection and CAD reference

- **Selection:** Iverntech NEMA 17, 42 x 23 mm, using the purchase link above.
  Quantity is the number of motors required by the assembly, not the listing's
  pack quantity. Price, availability, and pack quantity are not tracked yet.
- **Fusion reference:** `NEMA17 42x23 Stepper Motor`, saved in project
  `Clockwork`, folder `Clockwork`. Located in Fusion on 2026-11-16.
- **Fusion file ID:** `urn:adsk.wipprod:dm.lineage:yXdjKA5RS7qYl6fvytvbNA`.
- **Verification:** The motor size and selection are user-provided. The Amazon
  page could not be retrieved during documentation (HTTP 503); current rating,
  holding torque, step angle, wiring, shaft diameter/flat/length, and mounting
  dimensions remain unverified. Confirm the saved CAD matches the purchased
  variant before using it for fits or mounting holes.
- **Superseded selection:** The earlier Stepperonline motor and its
  59 Ncm / 83.5 oz-in torque value do not describe this selection and must not
  be used to size the driver or mechanism.

Maintain this table as the working BOM. Keep existing item IDs stable as parts
are refined, and distinguish selected parts from verified specifications.

