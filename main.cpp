#include "main.h"
using std::cout, std::endl;

int main() {
    // Clear terminal, move home, hide cursor
    std::cout << "\033[2J\033[H\033[?25l";
    srand(static_cast<unsigned int>(time(nullptr)));
    Display screen;
    State state;
    state.spawnPiece();
    PlayFieldFrame playFieldFrame;
    StorageFrame storageFrame;
    BackgroundFrame backgroundFrame;
    FrameControlBlock playFieldControl;
    FrameControlBlock storageControl;
    FrameControlBlock backgroundControl;
    playFieldControl.frame = &playFieldFrame;
    storageControl.frame = &storageFrame;
    backgroundControl.frame = &backgroundFrame;

    screen.addControlBlock(backgroundControl);
    screen.addControlBlock(playFieldControl);
    screen.addControlBlock(storageControl);


    
    std::thread input(recordInput);

    

    while (!gameEnd.load()) {

        tick++;
        //score++;
        screen.drawFrames();

        state.updateAndDraw(screen.screenData);

        screen.printScreenData();

        std::this_thread::sleep_for(
            std::chrono::milliseconds(16)
        );

    }

    std::cout << "\033[2J\033[H\033[?25l" << "\n\n\n\n\n\nGame Ended!" << std::endl;
    input.join();
}
