#include "frame.h"

void PlayFieldFrame::display(char (&screenData)[SCREEN_Y][SCREEN_X]){
    for (int y = 0; y < PLAY_FIELD_Y; y++) {
        for (int x = 0; x < PLAY_FIELD_X; x++) {
            screenData[y][x] = '_';
        }
    }
}

void PlayFieldFrame::update(){
}

void Display::addControlBlock(const FrameControlBlock& frameToAdd){
    frameControlBlockList.push_back(frameToAdd);
}

void Display::drawFrames() {

    for (FrameControlBlock& block : frameControlBlockList) {

        if (block.frame == nullptr) {
            continue;
        }

        block.frame->update();

        block.frame->display(screenData);
    }
}


void Display::printToScreen() {

    drawFrames();

    printScreenData();
}

void Display::printScreenData() {
    // Return to top-left
    std::cout << "\033[H";

    for (int y = 0; y < SCREEN_Y; y++) {
        for (int x = 0; x < SCREEN_X; x++) {
            std::cout << screenData[y][x];
        }

        // Clear anything left on this terminal line
        std::cout << "\033[K\n";
    }

    std::cout << "Command: "
              << command.load()
              << "\033[K\n";

    std::cout << "Tick: "
              << tick
              << "\033[K\n";

    std::cout << std::flush;
}