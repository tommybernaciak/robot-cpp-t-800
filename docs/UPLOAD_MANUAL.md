# Upload Manual

How to build the firmware and upload it to the T-800 robot (Arduino Uno).
All commands run from the project folder, in a terminal.

## Before you start

- Connect the Uno to the computer with a USB **data** cable (some cables only carry power).
- Lift the wheels off the table, or turn the motor power off.
- Unplug anything wired to pins 0 and 1 (RX/TX). They are shared with USB and can make the upload fail.
- Close the serial monitor if it is open. It blocks the port.

## Steps

1. Check that the computer sees the board:

   ```
   pio device list
   ```

   Look for `/dev/ttyACM0` (original Uno) or `/dev/ttyUSB0` (clone with a CH340 chip).
   If you only see `/dev/ttyS*` entries, the board is not detected.

2. Build (compiles only, does not touch the board):

   ```
   pio run
   ```

   Check that the last line says `SUCCESS` and read the RAM and flash usage.

3. Upload:

   ```
   pio run -t upload
   ```

   If PlatformIO picks the wrong port, name it:

   ```
   pio run -t upload --upload-port /dev/ttyACM0
   ```

4. Check the end of the output. A good upload shows:

   - `Device signature = 0x1e950f (probably m328p)`
   - `4838 bytes of flash verified` (the number changes when the code changes)
   - `avrdude done.  Thank you.`
   - `[SUCCESS]`

5. Watch the serial output (optional):

   ```
   pio device monitor -b 9600
   ```

   Each remote key press prints a line like `A:0 K:107 T:1`
   (`A` = address, `K` = key number, `T` = toggle bit). Press Ctrl+C to leave.
   The baud rate must be 9600 to match `Serial.begin(9600)` in `src/main.cpp`.

## Quick test after upload (wheels lifted)

| Remote key | Expected result |
| --- | --- |
| 107 | Red LED blinks for 1.5 s, then remote control mode is active |
| 108 | Green LED blinks, then the robot drives forward until a bumper is pressed |
| 109 | Yellow LED blinks, then the robot follows the line |
| 12 | Robot stops |

In remote control mode: 80 = forward (until the next key), 81 = backward, 85 = rotate left,
86 = rotate right (each for about 0.5 s), 87 = stop.

## Common problems

| Problem | What to try |
| --- | --- |
| No `ttyACM0` or `ttyUSB0` port | Try another cable (data cable) or another USB port. |
| `Permission denied` on the port | Close the serial monitor. Check that your user is in the `dialout` group with `id -nG`. |
| `not in sync` from avrdude | Unplug anything on pins 0 and 1. Press the reset button and retry. A clone board may need a different bootloader setting. |
| Upload works but the motors do not move | The motors have their own power supply. Check that it is on. |
| No lines in the serial monitor when you press keys | Check the IR receiver wiring (signal on pin 3) and the remote batteries. |
| Warning about `99-platformio-udev.rules` | Harmless when the upload succeeds. It only matters for some other boards. |

## Useful commands

| Command | Purpose |
| --- | --- |
| `pio run` | Build only |
| `pio run -t upload` | Build and upload |
| `pio run -t clean` | Delete the build output (forces a full rebuild) |
| `pio device list` | List serial ports |
| `pio device monitor -b 9600` | Open the serial monitor |
