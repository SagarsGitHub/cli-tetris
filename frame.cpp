#include "frame.h"

void PlayFieldFrame::display(char (&screenData)[SCREEN_Y][SCREEN_X]){
    for (int y = 0; y < PLAY_FIELD_Y; y++) {
        for (int x = 0; x < PLAY_FIELD_X; x++) {
            screenData[y][x] = '.';
        }
    }
}

void PlayFieldFrame::update(){
}

void StorageFrame::display(char (&screenData)[SCREEN_Y][SCREEN_X]){
    for (int y = 0; y < 5; y++) {
        for (int x = PLAY_FIELD_X + 2; x < SCREEN_X - 2; x++) {
            screenData[y][x] = '_';
        }
    }
    screenData[0][12] = 'S';
    screenData[0][13] = 'T';
    screenData[0][14] = 'O';
    screenData[0][15] = 'R';
    screenData[0][16] = 'A';
    screenData[0][17] = 'G';
    screenData[0][18] = 'E';

}

void StorageFrame::update(){
}

void BackgroundFrame::display(char (&screenData)[SCREEN_Y][SCREEN_X]){
    for (int y = 0; y < SCREEN_Y; y++) {
        for (int x = 0; x < SCREEN_X; x++) {
            screenData[y][x] = '/';
        }
    }
}

void BackgroundFrame::update(){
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