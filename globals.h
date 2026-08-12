#pragma once
#include <list>
#include <cstdio>
#include <thread>
#include <cstdint>
#include <string>
#include <atomic>
#define SCREEN_X 100
#define SCREEN_Y 20
#define PLAY_FIELD_X 10
#define PLAY_FIELD_Y 15

extern uint32_t tick;

extern std::atomic<uint32_t> FALL_INTERVAL;
extern std::atomic<int> command;
extern std::atomic<bool> gameEnd;

enum Command {
    COMMAND_NONE,
    COMMAND_UP,
    COMMAND_DOWN,
    COMMAND_LEFT,
    COMMAND_RIGHT,
    COMMAND_ROTATE_LEFT,
    COMMAND_ROTATE_RIGHT,
    COMMAND_ENTER
};