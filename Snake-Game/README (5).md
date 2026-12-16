# Snake Game on an 8x8 LED Matrix

A classic Snake game built on the Elegoo Mega 2560 R3. The snake is displayed on a MAX7219 8x8 LED matrix, steered with an analog joystick, and the game plays sounds through a passive buzzer. Part of my Elegoo Arduino Mastery portfolio.

## Features

- Joystick controls with no reversing into yourself
- Food spawns at random spots that are never on the snake
- Snake grows each time it eats
- Game speeds up with every piece of food, down to a minimum step time
- Buzzer sounds for eating and for game over
- Wall and self collision detection
- Press the joystick button to restart after game over

## Hardware

| Part | Quantity |
|---|---|
| Elegoo Mega 2560 R3 | 1 |
| MAX7219 8x8 LED matrix module | 1 |
| Analog joystick module | 1 |
| Passive buzzer | 1 |
| Breadboard and jumper wires | as needed |

No resistors are needed. See [WIRING.md](WIRING.md) for the full wiring description.

## Wiring Summary

| Part | Pin | Mega 2560 |
|---|---|---|
| Matrix | VCC | 5V |
| Matrix | GND | GND |
| Matrix | DIN | 2 |
| Matrix | CS | 3 |
| Matrix | CLK | 4 |
| Joystick | VRx | A0 |
| Joystick | VRy | A1 |
| Joystick | SW | 7 |
| Joystick | +5V / GND | 5V / GND |
| Buzzer | + / - | 8 / GND |

Use the DIN side of the matrix module. The DOUT side is only for chaining extra modules, so nothing connects there.

## Software

- Arduino IDE 2.x
- **LedControl** library by Eberhard Fahle (install through Sketch > Include Library > Manage Libraries)

## How to Run

1. Wire everything as shown in [WIRING.md](WIRING.md).
2. Install the LedControl library.
3. Open `Snake_Game.ino` in the Arduino IDE.
4. Select **Arduino Mega or Mega 2560** under Tools > Board, and choose the correct port.
5. Upload the sketch.
6. Move the joystick to steer. Press the joystick button to restart after game over.

## How It Works

**Non-blocking timing.** The game uses `millis()` to decide when the snake moves instead of `delay()`. This keeps the joystick being read constantly, so turns feel responsive. It is the same idea I used to fix the timing in my Parking Toll Sensor project.

**Snake as an array.** The snake is stored as an array of x and y points, with the head at index 0. Each move shifts every segment forward by one position and places the new head. Eating adds one to the length, so the tail stays in place for that move.

**Collision checks.** The new head position is checked against the walls (0 to 7 on both axes) and against the body. When the snake is not eating, the last tail segment is skipped in the check because it moves out of the way on the same step.

**Food placement.** Random positions are tried until one is found that does not overlap the snake.

**Difficulty.** Step time starts at 400 ms and drops by 15 ms for each piece of food, with a floor of 120 ms.

**Display.** The MAX7219 handles the multiplexing itself, so the sketch only calls `setLed(device, row, column, state)` through the LedControl library. Brightness is set with `setIntensity` (0 to 15).

## Troubleshooting

| Problem | Fix |
|---|---|
| Matrix stays dark | Check VCC and GND, make sure you are on the DIN side, and confirm DIN, CS, CLK go to pins 2, 3, 4 in order |
| Snake moves the wrong way for the joystick | Swap the `+1` and `-1` values in `readJoystick()` |
| Display is mirrored or rotated | Swap `x` and `y` in `lc.setLed(...)` or use `7 - x` or `7 - y` |
| Matrix too bright | Lower the number in `lc.setIntensity(0, 4)` |
| Buzzer makes no sound | Passive buzzers need `tone()`, not `digitalWrite()` |

## What I Learned

- How a driver chip like the MAX7219 handles LED multiplexing so the Arduino does not have to
- Using a struct array to represent a moving object and its history
- Keeping input responsive with non-blocking timing
- Reading analog joystick values and turning them into directions with thresholds
- Checking wiring on a module by reading its pin labels (DIN, CS, CLK, DOUT) instead of guessing

## Future Improvements

- Show the score on the 4-digit 7-segment display
- Add a start-up animation and a game over animation
- Save a high score
- Upgrade to a WS2812 RGB matrix for a green snake and red food

## Files

| File | Description |
|---|---|
| `Snake_Game.ino` | Arduino sketch |
| `WIRING.md` | Full wiring description |
| `README.md` | Project overview |
