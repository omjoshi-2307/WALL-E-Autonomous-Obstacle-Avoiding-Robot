#pragma once
#include <vector>
using boolean = bool;
#define A0 14
#define A1 15
#define MOTOR12_1KHZ 1
#define MOTOR34_1KHZ 2
#define RELEASE 0
#define FORWARD 1
#define BACKWARD 2

struct MotorRunCall {
  int channel;
  int command;
};

extern std::vector<MotorRunCall> motorRunCalls;

class AF_DCMotor {
  int channel_;

public:
  AF_DCMotor(int channel, int) : channel_(channel) {}
  void run(int command) { motorRunCalls.push_back({channel_, command}); }
  void setSpeed(int) {}
};
