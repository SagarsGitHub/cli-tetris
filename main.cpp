#include "main.h"
using std::cout, std::endl;

int main() {
    // Clear terminal, move home, hide cursor
    std::cout << "\033[2J\033[H\033[?25l";

    Display screen;
    State state;

    PlayFieldFrame playFieldFrame;

    FrameControlBlock playFieldControl;
    playFieldControl.frame = &playFieldFrame;

    screen.addControlBlock(playFieldControl);

    std::thread input(recordInput);


    while (!gameEnd.load()) {

        tick++;
        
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
