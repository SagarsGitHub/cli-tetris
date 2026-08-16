#pragma once
#include <list>
#include <cstdio>
#include <cstdint>
#include <iostream>
#include "globals.h"


enum invert_option{
    INVERTED,
    NOT_INVERTED
};


class Frame {
    protected:
        int x_,y_;
        invert_option inverted_ = NOT_INVERTED;
    public:
        Frame(int x = SCREEN_X,int y = SCREEN_Y): x_(x), y_(y){}
        void setX(int in) {x_ = in;};
        void setY(int in) {y_ = in;};
        void setInvert(invert_option in) {inverted_ = in;};
        int getX() {return x_;};
        int getY() {return y_;};
        virtual void display(char (&arr)[SCREEN_Y][SCREEN_X]) = 0;
        virtual void update() = 0;
        virtual ~Frame() = default;
};


class PlayFieldFrame: public Frame {
    void display(char (&arr)[SCREEN_Y][SCREEN_X]) override;
    void update() override;
};

class StorageFrame: public Frame {
    void display(char (&arr)[SCREEN_Y][SCREEN_X]) override;
    void update() override;
};

class BackgroundFrame: public Frame {
    void display(char (&arr)[SCREEN_Y][SCREEN_X]) override;
    void update() override;
};

struct FrameControlBlock {
    public:
    Frame* frame = nullptr;

};

class Display {
public:

    char screenData[SCREEN_Y][SCREEN_X]{};

    std::list<FrameControlBlock> frameControlBlockList;

    void addControlBlock(const FrameControlBlock&);

    void drawFrames();

    void printToScreen();

    void printScreenData();
};