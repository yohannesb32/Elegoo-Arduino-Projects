
#include <LedControl.h>

// ---------- Pins ----------
const byte DIN_PIN = 2, CS_PIN = 3, CLK_PIN = 4;
LedControl lc = LedControl(DIN_PIN, CLK_PIN, CS_PIN, 1);  // data, clock, cs, number of devices

const byte JOY_X = A0, JOY_Y = A1, JOY_SW = 7, BUZZER = 8;

// ---------- Game state ----------
struct Pt { int8_t x, y; };
Pt body[64], dir, nextDir, food;
byte len;
unsigned long lastStep = 0;
unsigned int stepMs = 400;   // time between moves, gets smaller as the snake grows
bool gameOver = false;

// Pick a random spot for the food that is not on the snake
void placeFood() {
  bool ok;
  do {
    food = { (int8_t)random(8), (int8_t)random(8) };
    ok = true;
    for (byte i = 0; i < len; i++)
      if (body[i].x == food.x && body[i].y == food.y) ok = false;
  } while (!ok);
}

// Redraw the whole board: snake body plus food
void draw() {
  lc.clearDisplay(0);
  for (byte i = 0; i < len; i++) lc.setLed(0, body[i].y, body[i].x, true);
  lc.setLed(0, food.y, food.x, true);
}

// Start a new game
void resetGame() {
  len = 3;
  body[0] = {4, 4}; body[1] = {3, 4}; body[2] = {2, 4};
  dir = nextDir = {1, 0};
  stepMs = 400;
  gameOver = false;
  placeFood();
  draw();
}

// Read the joystick and queue the next direction.
// The snake cannot reverse straight into itself.
// If a direction feels flipped, swap the +1 and -1 values.
void readJoystick() {
  int x = analogRead(JOY_X), y = analogRead(JOY_Y);
  if (x < 300 && dir.x != 1)       nextDir = {-1, 0};
  else if (x > 700 && dir.x != -1) nextDir = {1, 0};
  else if (y < 300 && dir.y != 1)  nextDir = {0, -1};
  else if (y > 700 && dir.y != -1) nextDir = {0, 1};
}

// Move the snake one square
void stepGame() {
  dir = nextDir;
  Pt head = { (int8_t)(body[0].x + dir.x), (int8_t)(body[0].y + dir.y) };
  bool eat = (head.x == food.x && head.y == food.y);

  // Wall collision
  bool hit = (head.x < 0 || head.x > 7 || head.y < 0 || head.y > 7);

  // Self collision (the tail moves away if the snake is not eating)
  byte check = eat ? len : len - 1;
  for (byte i = 0; i < check && !hit; i++)
    if (body[i].x == head.x && body[i].y == head.y) hit = true;

  if (hit) {
    gameOver = true;
    tone(BUZZER, 150, 500);   // low game over sound
    return;
  }

  if (eat) {
    len++;
    tone(BUZZER, 1000, 80);                 // eat sound
    stepMs = max(120, stepMs - 15);         // speed up, but not faster than 120 ms
  }

  // Shift every segment forward, then place the new head
  for (byte i = len - 1; i > 0; i--) body[i] = body[i - 1];
  body[0] = head;

  if (eat) placeFood();
  draw();
}

void setup() {
  lc.shutdown(0, false);       // wake the MAX7219 from power-saving mode
  lc.setIntensity(0, 4);       // brightness 0-15
  lc.clearDisplay(0);
  pinMode(JOY_SW, INPUT_PULLUP);
  randomSeed(analogRead(A5));  // floating analog pin gives a random seed
  resetGame();
}

void loop() {
  if (!gameOver) {
    readJoystick();
    // millis() timing instead of delay() so the joystick is always being read
    if (millis() - lastStep >= stepMs) {
      lastStep = millis();
      stepGame();
    }
  } else if (digitalRead(JOY_SW) == LOW) {
    resetGame();               // press the joystick to restart
  }
}
