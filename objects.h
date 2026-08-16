#include "globals.h"
#pragma once
#include <array>
#include <cstdint>

class Board;
class State;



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
    Object(int x = 0, int y = 0, bool overlap = false)
        : x_(x),
          y_(y),
          overlap_(overlap)
    {}

    virtual void display(
        char (&arr)[SCREEN_Y][SCREEN_X],
        bool safe = true
    ) = 0;

    virtual void updateState(State& state) = 0;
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
        char (&arr)[SCREEN_Y][SCREEN_X],
        bool safe = true
    ) override;

    void updateState(State& state) override;
    // Placeholder for future piece-selection logic.
    void select() override;

    CellOffset rotatePoint(const CellOffset& point) const;
    bool pieceUnderneath(const Board& board) const;

    void fall(const Board& board);

    void move(State& state);

    

    bool tryMove(int dx, int dy, const Board& board);
    bool tryRotate(int dr, const Board& board);
    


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

    void setX(int x) {
        x_ = x;
    }

    int getY() const {
        return y_;
    }

    void setY(int y){
        y_ = y;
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

    void setSymbol(char c) {symbol_ = c;};

    void setShape(const Shape& shape) {shape_ = shape;};

    bool fitsAt(int newX, int newY, const Board& board) const;
    // only have screen and collision push logic when rotating
    bool fitsAtRebound(int dr, const Board& board);

protected:

    Shape shape_;

    char symbol_;

    uint32_t fallInterval_;
    uint32_t lastFallTick_;

    bool landed_ = false;


};


class GhostPiece : public Object {
    // Every tetromino consists of four cells.
    using Shape = std::array<CellOffset, 4>;
    public:
        explicit GhostPiece(Piece& activePiece);

    void display(
        char (&arr)[SCREEN_Y][SCREEN_X],
        bool safe = true
    ) override;

    void updateState(State& state) override;
    // Placeholder for future piece-selection logic.
    void select() override;
    private:
        Piece& activePiece_;
        Piece ghost;
};

class StoredPiece : public Object {
    // Every tetromino consists of four cells.
    using Shape = std::array<CellOffset, 4>;
    
    public:
        
        explicit StoredPiece(Piece& activePiece);

    void display(
        char (&arr)[SCREEN_Y][SCREEN_X],
        bool safe = true
    ) override;

    int getX() const {
        return x_;
    }

    void setX(int x) {
        x_ = x;
    }

    int getY() const {
        return y_;
    }

    void setY(int y){
        y_ = y;
    }
    void updateState(State& state) override;
    // Placeholder for future piece-selection logic.
    void select() override;

    void toggleStored(bool in) {stored_ = in;};

    bool stored() {return stored_;};

    private:
        bool stored_ = false;
        Piece& activePiece_;
        Piece storedPiece;
};


// Basic T piece shape used while the rest of the piece system
// is still being built.
extern Piece::Shape STARTING_PIECE_SHAPE;
extern Piece::Shape I_PIECE_SHAPE;
extern Piece::Shape O_PIECE_SHAPE;
extern Piece::Shape L_PIECE_SHAPE;
extern Piece::Shape J_PIECE_SHAPE;
extern Piece::Shape S_PIECE_SHAPE;
extern Piece::Shape Z_PIECE_SHAPE;
extern Piece::Shape T_PIECE_SHAPE;

extern const Piece::Shape PIECE_SHAPES[7];

extern char PIECE_COLOR[7];
// ---------------------------------------------------------
// Settled playfield cells
// ---------------------------------------------------------

class Board {
public:
    Board();

    void clear();

    bool isInside(int x, int y) const;
    bool isOccupied(int x, int y) const;
    bool detectOverlap(const Piece& piece);

    void lockPiece(const Piece& piece);
    void clearRows(
        char (&screenData)[SCREEN_Y][SCREEN_X]
    );
    void shiftRows(
        char (&screenData)[SCREEN_Y][SCREEN_X],
        int row
    );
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
    void spawnPiece();
    const Board& getBoard(){return board_;};
    Piece& getPiece(){return activePiece_;};
    GhostPiece& getGhostPiece(){return ghostPiece_;};
    StoredPiece& getStoredPiece(){return storedPiece_;};

private:
    Board board_;
    Piece activePiece_;
    GhostPiece ghostPiece_;
    StoredPiece storedPiece_;
    void update(
        char (&screenData)[SCREEN_Y][SCREEN_X]
    );
    void draw(
        char (&screenData)[SCREEN_Y][SCREEN_X]
    );

    
    void lockActivePiece(
        char (&screenData)[SCREEN_Y][SCREEN_X]
    );
};
