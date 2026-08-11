#pragma once
#include <iostream>
#include <thread>
#include "globals.h"
#include <termios.h>
#include <unistd.h>


void recordInput();

void parse(char in);