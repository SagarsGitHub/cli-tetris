#include "input.h"
using namespace std;

char getch() {
    char buf = 0;
    struct termios old = {0};
    tcgetattr(STDIN_FILENO, &old);
    old.c_lflag &= ~(ICANON | ECHO); // Disable canonical mode & echo
    tcsetattr(STDIN_FILENO, TCSANOW, &old);
    read(STDIN_FILENO, &buf, 1);
    old.c_lflag |= (ICANON | ECHO); // Restore settings
    tcsetattr(STDIN_FILENO, TCSADRAIN, &old);
    return buf;
}

void recordInput(){
    char c;

    while (!gameEnd.load()){
        c = getch();
        //std::cout << "You pressed: " << c << std::endl;
        parse(c);
        //if (c == 'q') break; // Exit on 'q'
    }
}


void parse(char in){
    switch (in) {
        case 'w': command = COMMAND_UP; break;
        case 'a': command = COMMAND_LEFT; break;
        case 's': command = COMMAND_DOWN; break;
        case 'd': command = COMMAND_RIGHT; break;
        case 'q': command = COMMAND_ROTATE_LEFT; break;
        case 'e': command = COMMAND_ROTATE_RIGHT; break;
        case ' ': command = COMMAND_SPACE; break;
        case 'r': command = COMMAND_STORE; break;
        case '\n': command = COMMAND_ENTER; break;
        default: break;
    }
}



