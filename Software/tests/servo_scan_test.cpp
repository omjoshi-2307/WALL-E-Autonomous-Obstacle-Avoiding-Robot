#include <cassert>
#include <iostream>
#include <vector>

std::vector<int> servoWrites;
std::vector<unsigned long> delayCalls;
int pingResult = 42;
void delay(unsigned long ms) { delayCalls.push_back(ms); }

int readPing();
int lookRight();
int lookLeft();
void moveStop();
void moveForward();
void moveBackward();
void turnRight();
void turnLeft();

#include "../code.cpp"

std::vector<MotorRunCall> motorRunCalls;

void verifyScan(int angle, int expectedDistance) {
  servoWrites.clear();
  delayCalls.clear();
  pingResult = expectedDistance;
  const int measured = angle == 50 ? lookRight() : lookLeft();
  const int normalized = expectedDistance == 0 ? 250 : expectedDistance;

  assert(measured == normalized);
  assert((servoWrites == std::vector<int>{angle, 115}));
  assert((delayCalls == std::vector<unsigned long>{500, 70, 100, 100}));
}

void verifyMotorCommands(const std::vector<MotorRunCall>& expected) {
  assert(motorRunCalls.size() == expected.size());
  for (std::size_t i = 0; i < expected.size(); ++i) {
    assert(motorRunCalls[i].channel == expected[i].channel);
    assert(motorRunCalls[i].command == expected[i].command);
  }
}

void verifyTurnRight() {
  motorRunCalls.clear();
  delayCalls.clear();
  turnRight();
  verifyMotorCommands({
      {1, FORWARD}, {2, FORWARD}, {3, BACKWARD}, {4, BACKWARD},
      {1, FORWARD}, {2, FORWARD}, {3, FORWARD}, {4, FORWARD},
  });
  assert((delayCalls == std::vector<unsigned long>{500}));
}

void verifyTurnLeft() {
  motorRunCalls.clear();
  delayCalls.clear();
  turnLeft();
  verifyMotorCommands({
      {1, BACKWARD}, {2, BACKWARD}, {3, FORWARD}, {4, FORWARD},
      {1, FORWARD}, {2, FORWARD}, {3, FORWARD}, {4, FORWARD},
  });
  assert((delayCalls == std::vector<unsigned long>{500}));
}

void verifyMoveStop() {
  motorRunCalls.clear();
  moveStop();
  verifyMotorCommands({{1, RELEASE}, {2, RELEASE}, {3, RELEASE}, {4, RELEASE}});
}

int main() {
  verifyScan(50, 42);
  verifyScan(170, 42);
  verifyScan(170, 0);
  verifyTurnRight();
  verifyTurnLeft();
  verifyMoveStop();
  std::cout << "robot control host regression tests passed (6 cases)\n";
}
