#pragma once
#include <list>
#include <cstdio>
#include <thread>
#include <cstdint>
#include <string>
#include <atomic>
#include <queue>
#include <chrono>
#include <thread>
#define SCREEN_X 21
#define SCREEN_Y 15
#define PLAY_FIELD_X 10
#define PLAY_FIELD_Y 15
#define STORED_PIECE_X  15
#define STORED_PIECE_Y  2

extern uint32_t tick;

extern std::atomic<uint32_t> FALL_INTERVAL;

extern std::atomic<bool> gameEnd;

enum Command {
    COMMAND_NONE,
    COMMAND_UP,
    COMMAND_DOWN,
    COMMAND_LEFT,
    COMMAND_RIGHT,
    COMMAND_ROTATE_LEFT,
    COMMAND_ROTATE_RIGHT,
    COMMAND_SPACE,
    COMMAND_STORE,
    COMMAND_ENTER
};

extern std::queue<Command> commands;
extern int score;