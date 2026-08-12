#include "globals.h"
#pragma once
#include <array>
#include <cstdint>

class Board;

// Position of one block relative to the piece's origin.
struct CellOffset {
    int x;
    int y;
};


class Object {
protected:
    int x_;
    int y_;
    int rotation_ = 0;
    int xBounds_ = PLAY_FIELD_X;
    int yBounds_ = PLAY_FIELD_Y;

    bool overlap_;

public:
    Object(int x = 0, int y = 0, bool overlap = true)
        : x_(x),
          y_(y),
          overlap_(overlap)
    {}

    virtual void display(
        char (&arr)[SCREEN_Y][SCREEN_X]
    ) = 0;

    virtual void updateState(const Board& board) = 0;
    virtual void move(const Board& board) = 0;
    virtual bool tryMove(int dx, int dy, const Board& board) = 0;
    virtual void select() = 0;

    virtual ~Object() = default;
};


// ---------------------------------------------------------
// Generic Tetris piece
// ---------------------------------------------------------

class Piece : public Object {
public:

    // Every tetromino consists of four cells.
    using Shape = std::array<CellOffset, 4>;
    // TO DO: make index_ protected, have getter, make enumeration for pieces
    int index_;
    Piece(
        int x,
        int y,
        int index,
        const Shape& shape,
        char symbol = '#',
        uint32_t fallInterval = FALL_INTERVAL.load()
    );

    void display(
        char (&arr)[SCREEN_Y][SCREEN_X]
    ) override;

    void updateState(const Board& board) override;

    CellOffset rotatePoint(const CellOffset& point) const;

    void fall(const Board& board);
    // Default move() means gravity:
    // move down one cell.
    void move(const Board& board) override;

    // Placeholder for future piece-selection logic.
    void select() override;

    // Useful later for keyboard input.
    bool tryMove(int dx, int dy, const Board& board) override;

    bool hasLanded() const {
        return landed_;
    }

    void reset(
        int x,
        int y,
        int index,
        const Shape& shape,
        char symbol = '#',
        uint32_t fallInterval = FALL_INTERVAL.load()
    );

    int getX() const {
        return x_;
    }

    int getY() const {
        return y_;
    }

    int getRotation() const {
        return rotation_;
    }

    void setRotation(int in){
        if (in < 0) in = 3;
        if (in > 3) in = 0;
        rotation_ = in;

    }

    const Shape& getShape() const {
        return shape_;
    }

    char getSymbol() const {
        return symbol_;
    }

    // For now this checks screen boundaries.
    // Later this is where board collision can be added.
    bool fitsAt(int newX, int newY, const Board& board) const;

protected:

    Shape shape_;

    char symbol_;

    uint32_t fallInterval_;
    uint32_t lastFallTick_;

    bool landed_ = false;


};


// Basic T piece shape used while the rest of the piece system
// is still being built.
extern const Piece::Shape STARTING_PIECE_SHAPE;
extern const Piece::Shape I_PIECE_SHAPE;
extern const Piece::Shape O_PIECE_SHAPE;
extern const Piece::Shape L_PIECE_SHAPE;
extern const Piece::Shape J_PIECE_SHAPE;
extern const Piece::Shape S_PIECE_SHAPE;
extern const Piece::Shape Z_PIECE_SHAPE;
extern const Piece::Shape T_PIECE_SHAPE;

extern const Piece::Shape PIECE_SHAPES[7];

extern const char PIECE_COLOR[7];
// ---------------------------------------------------------
// Settled playfield cells
// ---------------------------------------------------------

class Board {
public:
    Board();

    void clear();

    bool isInside(int x, int y) const;
    bool isOccupied(int x, int y) const;

    void lockPiece(const Piece& piece);

    void display(
        char (&screenData)[SCREEN_Y][SCREEN_X]
    ) const;

private:
    std::array<std::array<char, PLAY_FIELD_X>, PLAY_FIELD_Y> cells_{};
};


class State {
public:
    State();

    // Update all objects and draw them into the supplied
    // display buffer.
    void updateAndDraw(
        char (&screenData)[SCREEN_Y][SCREEN_X]
    );

private:
    Board board_;
    Piece activePiece_;

    void update();
    void draw(
        char (&screenData)[SCREEN_Y][SCREEN_X]
    );

    void spawnPiece();
    void lockActivePiece();
};
