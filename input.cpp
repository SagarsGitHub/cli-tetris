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
        case 'w': commands.push(COMMAND_UP); break;
        case 'a': commands.push(COMMAND_LEFT); break;
        case 's': commands.push(COMMAND_DOWN); break;
        case 'd': commands.push(COMMAND_RIGHT); break;
        case 'q': commands.push(COMMAND_ROTATE_LEFT); break;
        case 'e': commands.push(COMMAND_ROTATE_RIGHT); break;
        case ' ': commands.push(COMMAND_SPACE); break;
        case 'r': commands.push(COMMAND_STORE); break;
        case '\n': commands.push(COMMAND_ENTER); break;
        default: break;
    }
}



