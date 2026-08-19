#include "globals.h"


uint32_t tick = 0;
std::atomic<bool> gameEnd = false;

//std::atomic<int> command{COMMAND_NONE};
std::atomic<uint32_t> FALL_INTERVAL{60};
std::queue<Command> commands = {};
int score = 0;