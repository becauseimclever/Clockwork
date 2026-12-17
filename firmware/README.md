# Firmware

The Pico 2 W firmware connects to the configured Wi-Fi network and periodically
requests time from up to three NTP servers. If Wi-Fi has not been configured or
cannot be reached, it starts the open **Clockwork Setup** access point. Connect
to it and open `http://192.168.4.1/` if the captive-portal page does not appear
automatically. Enter an SSID, password, at least one NTP server, and a UTC
offset in minutes; for example, UTC-06:00 is `-360`. The offset is fixed:
daylight-saving changes must be entered manually. A saved configuration is
retried after reboot. To change it later, make the configured network unavailable
and reconnect to the setup AP.

The setup page defaults to `ntp-01.jeffgeerling.com`, then `time.nist.gov`,
then `pool.ntp.org`. These servers are editable; existing saved configurations
are not changed by updating the firmware.

The access point and setup page are **unencrypted and unauthenticated** by
request. Anyone nearby can connect and change settings or observe submitted
credentials. Credentials are stored unencrypted in the Pico's flash. NTP is
also unauthenticated; use a trusted network and time servers.

## Motion and calibration

**NEMA 17 / DRV8825:** The clock firmware now uses STEP, DIR and active-low EN
signals; the hardware-test program pulses the same interface. The clock motion
controller remains disabled by default, and its motor-step calibration is still
unset. The hardware-test program starts moving the motor automatically after
its startup delay. Verify the exact expansion-board pinout and electrical
levels, motor coil pairs, supply and current limit before wiring or powering it.
See the [drive transition](../docs/primary-drive-layout.md#nema-17-transition).

**Clock motion is disabled by default.** Do not enable it until the actual
mechanism, sensor locations, power, motor speed, microstep setting and gear
ratios have been measured and validated. The controller drives one bipolar NEMA
17 through a DRV8825; the geared hands cannot be positioned independently. They
must be mechanically aligned before homing. Each ring has one magnet and four
stationary A3144 sensors.

After time is available, the motion controller moves forward until it detects an
hour-sensor activation edge, then verifies minute and seconds sensor edges
against calibrated references before advancing toward the local time. Homing
and verification are bounded; inconsistent or missing sensor edges stop the
motor and require a restart. In normal operation it checks sensor edges against
the expected gear phase and stops if they are missing or inconsistent. Small
backward corrections wait for time to catch up; larger corrections move
forward. After an NTP synchronization, time continues from the monotonic timer
even if the network is lost, so accuracy can drift until the next sync.

Complete [hardware_config.h](hardware_config.h) before enabling motion:

- The default driver pins are EN=GP16, STEP=GP17 and DIR=GP18. The driver EN
  input is active-low. Confirm the expansion board's labels, logic voltage and
  signal polarity first. Verify motor direction at low speed and change
  `CLOCKWORK_MOTOR_DIRECTION_LEVEL` if needed. Pins must be unique; Pico 2 W
  wireless GPIOs 23, 24, 25 and 29 are reserved.
- Calibrate each sensor's **activation edge** as the indicated local display
  time: seconds within a 24-hour day for the hour ring, within an hour for the
  minute ring, and within a minute for the seconds ring. The supplied nominal
  references assume the magnets align with the indicators; actual magnet
  placement and activation edges must be measured.
- Set the DRV8825 microstep mode and measure step pulses per hour-ring
  revolution, a reliable step interval, a safe homing step limit, and a sensor
  tolerance. Validate torque, backlash, magnet polarity, edge repeatability,
  direction, temperature, and wiring on the real mechanism. Only then set
  `CLOCKWORK_MOTION_ENABLED` to `true`.

### DRV8825 expansion-board control wiring

The described 3-by-3 control header has EN, STEP and DIR columns and S, V and G
rows. For each function, use the **S** pin in that column as its signal:

| Expansion-board pin | Pico 2 W |
| --- | --- |
| EN / S (yellow) | GP16 (physical pin 21) |
| STEP / S (yellow) | GP17 (physical pin 22) |
| DIR / S (yellow) | GP18 (physical pin 24) |
| G row (black) | Any Pico GND pin, if the board requires shared ground |
| V row (red) | Leave disconnected from the Pico unless the exact board manual says otherwise |

The V row is a power rail, not a GPIO signal. Do not connect it to a Pico GPIO
or assume it is 3.3 V. The driver and expansion board need a separate motor
supply; if the control inputs are not isolated, connect the Pico ground to the
board's G row. Verify the exact breakout's supply, logic-level and wiring
instructions before applying power. The DRV8825 chip's 3.3 V-compatible inputs
do not guarantee that every expansion board exposes them directly. Connect the
NEMA 17's two coil pairs to the driver's motor outputs only after identifying
the pairs and confirming the module's output labels. Never connect or
disconnect the motor while the driver is powered.

The A3144 requires a suitable supply and its open-collector output must be
pulled up to a Pico-safe 3.3 V, **not 5 V**. Confirm the actual sensor and
driver board wiring, common ground, and power supplies before connecting them.
Holding the motor energized may generate heat; validate the assembly and do
not leave the first powered tests unattended. See the
[project specification](../docs/project-spec.md).

## Pico 2 W GPIO assignments

These are GPIO numbers, not physical header pin numbers. Within each sensor
group, GPIOs are ordered north, east, south, west, viewed from the front.
Minute and millisecond sensor positions are 3 degrees clockwise from those
cardinals; seconds sensors are on the cardinals. The north hour sensor
nominally corresponds to 01:00 on the 24-hour dial.

| Function | GPIOs | Physical header pins |
| --- | --- | --- |
| Hour Hall sensors | GP0-3 | 1, 2, 4, 5 |
| Minute Hall sensors | GP4-7 | 6, 7, 9, 10 |
| Seconds Hall sensors | GP8-11 | 11, 12, 14, 15 |
| Millisecond Hall sensors | GP12-15 | 16, 17, 19, 20 |
| DRV8825 EN / STEP / DIR | GP16 / GP17 / GP18 | 21 / 22 / 24 |
| WS2812B data | GP20 | 26 |

The 3-degree minute offset corresponds to 30 seconds; for the experimental
millisecond ring's one-second revolution, it corresponds to 1/120 second.
These are nominal geometric positions, not measured activation edges.

GP21, GP22 and GP26-28 remain free. The millisecond sensors are monitored
independently of motor control and NTP: their active-low falling edges are
captured by GPIO interrupts. When activity occurs, USB serial reports observed
N/E/S/W crossing counts, the last sensor and its timestamp in microseconds
since boot, and the number of events dropped by the 64-entry software queue.
Counts are raw observations, not an independently measured or controlled
millisecond display. An interrupt timestamp reflects when the handler ran,
not necessarily the exact physical edge. Repeated edges can also be missed
while interrupts are masked or when hardware edge flags coalesce; those losses
are not included in the queue drop count. The experimental ring's speed,
sensor pulse widths, magnet placement and the single stepper's discrete motion
must be validated on the real hardware.

The LED data pin is assigned but LED control is not implemented; no PIO state
machine or PWM channel has been allocated. GP20 supports a future PIO output.
For 5 V WS2812B LEDs, use a suitable 3.3 V-to-5 V data level shifter, a
properly sized external supply and common ground; do not power the LEDs from a
GPIO. Verify the motor direction and all electrical connections before use.

The v24 mechanical layout provides 24 WS2812B carrier positions beneath the
rear retainer, with floating PCBs supported by their clipped insulated leads.
The proposed 30 AWG links run center -> north -> LED 00 DIN, then DOUT to DIN
clockwise through LED 23; 5 V and ground accompany each data link.
Low-brightness operation is intended, but no brightness/current limiter is
implemented. Do not assume the thin-wire chain supports unrestricted
full-white operation. Final supply protection, voltage drop, current budget
and any power injection remain unverified; see the
[mechanical layout and limitations](../docs/project-spec.md#rear-ring-led-underglow-wire-clips-v24).

## Build and flash

Use the VS Code Raspberry Pi Pico extension's managed Pico SDK and toolchain.
Open this directory as a Pico project and configure the `pico2_w` board. The
firmware was built with Pico SDK 2.3.1 and the extension's GCC 15.2 toolchain.
Alternatively, with CMake, Ninja, the ARM toolchain, and `PICO_SDK_PATH`
available:

```sh
cmake -S . -B build -G Ninja -DPICO_BOARD=pico2_w
cmake --build build
```

Hold BOOTSEL while connecting the Pico 2 W, then copy `build/clockwork.uf2`
to the mounted drive. Open the USB serial port for connection, synchronization,
and fault messages. The last two flash sectors are reserved for redundant
configuration records; an update checks that the binary does not overlap them.

### Motor, Hall sensor, and RTC bench test

`build/clockwork_hardware_test.uf2` is a bench proof of concept; it does not use
the clock's motion control, homing or calibration. After a 2-second delay it
continuously pulses STEP on GP17 every 20 ms, with EN on GP16 active and DIR on
GP18 low, and polls all 16 A3144 inputs (GP0-15, internal pull-ups, active low).
It starts the motor automatically; keep hands clear and disconnect the
mechanism if it is not ready to turn. The onboard LED is lit while any sensor
sees a magnet.

Each sensor activation and release is reported with its timestamp, step count
and activation count, plus a status line once per second. Output goes to USB
serial and to UART0 TX on **GP28 (header pin 34)** at 115200 8N1; connect it to
a 3.3 V USB-serial adapter RX and ground. The default UART pins GP0/GP1 are
used by hour sensors. The motor runs as soon as the delay ends, so keep hands
clear and disconnect the mechanism if it is not ready to turn.

With power disconnected, wire the Adafruit PCF8523 breakout as follows:

| PCF8523 breakout | Pico 2 W |
| --- | --- |
| VCC | 3V3(OUT), physical pin 36 |
| GND | GND, for example physical pin 33 |
| SDA | GP26, physical pin 31 |
| SCL | GP27, physical pin 32 |
| SQW | Leave unconnected |

Power the breakout from **3.3 V**, not 5 V, so its I2C signals are safe for
the Pico. Install a suitable coin cell for backup timekeeping; a coin cell
does not replace the VCC and GND connections.

The POC reuses the saved Wi-Fi/NTP configuration and the open setup portal
described above. If no configuration is saved, connect to **Clockwork Setup**,
open `http://192.168.4.1/`, and save the network and NTP settings; the Pico
restarts after saving. The portal is **unencrypted and unauthenticated**:
nearby users can change settings and observe submitted Wi-Fi credentials.
After each successful NTP synchronization, the POC sets the RTC to **UTC**,
enables battery switchover, and reports RTC time over USB and UART. It retries
failed RTC writes. A stopped oscillator, invalid time, or I2C failure is
reported rather than treated as valid time. The RTC is read while offline,
but this bench test does not use it to control the motor or synchronize the
production firmware. Sensor changes can be missed while networking, I2C, or
serial output is being handled.

Host-side simulations cover form validation, DHCP/DNS/HTTP, NTP responses,
motor/sensor behavior, millisecond sensor event handling, and RTC register
handling. With a native C
compiler and CMake:

```sh
cmake -S tests -B build/host-tests
cmake --build build/host-tests
ctest --test-dir build/host-tests --output-on-failure
```

These simulations are not a substitute for testing the radio, flash, wiring,
portal behavior on actual phones, or the real motor and clock assembly.
