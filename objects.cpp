#include "objects.h"


const Piece::Shape STARTING_PIECE_SHAPE{{
    {0, 0},
    {-1, 0},
    {1, 0},
    {0, 1}
}};

const Piece::Shape O_PIECE_SHAPE{{
    {0, 0},
    {1, 0},
    {0, 1},
    {1, 1}
}};

const Piece::Shape L_PIECE_SHAPE{{
    {-1, -1},
    {-1, 0},
    {-1, 1},
    {0, 1}
}};

const Piece::Shape J_PIECE_SHAPE{{
    {1, -1},
    {1, 0},
    {1, 1},
    {0, 1}
}};
const Piece::Shape I_PIECE_SHAPE{{
    {0, -1},
    {0, 0},
    {0, 1},
    {0, 2}
}};

const Piece::Shape S_PIECE_SHAPE{{
    {1, 0},
    {0, 0},
    {0, 1},
    {-1, 1}
}};

const Piece::Shape Z_PIECE_SHAPE{{
    {-1, 0},
    {0, 0},
    {0, 1},
    {1, 1}
}};

const Piece::Shape T_PIECE_SHAPE{{
    {0, 0},
    {-1, 0},
    {1, 0},
    {0, 1}
}};


const Piece::Shape PIECE_SHAPES[7] = {
    I_PIECE_SHAPE,
    O_PIECE_SHAPE,
    T_PIECE_SHAPE,
    S_PIECE_SHAPE,
    Z_PIECE_SHAPE,
    J_PIECE_SHAPE,
    L_PIECE_SHAPE
};

const char PIECE_COLOR[7] = {
    'I',
    'O',
    'T',
    'S',
    'Z',
    'J',
    'L'
};

// =========================================================
// Piece
// =========================================================

Piece::Piece(
    int x,
    int y,
    int index,
    const Shape& shape,
    char symbol,
    uint32_t fallInterval
)
    : Object(x, y, false),
    index_(index),
      shape_(shape),
      symbol_(symbol),
      fallInterval_(fallInterval),
      lastFallTick_(tick)
{
}


void Piece::reset(
    int x,
    int y,
    int index,
    const Shape& shape,
    char symbol,
    uint32_t fallInterval
) {
    x_ = x;
    y_ = y;
    index_ = index;
    rotation_ = 0;
    shape_ = shape;
    symbol_ = symbol;
    fallInterval_ = fallInterval;
    lastFallTick_ = tick;
    landed_ = false;
}

CellOffset Piece::rotatePoint(const CellOffset& point) const{
    CellOffset rotatedPoint;
    switch (rotation_){
        case (0):
            rotatedPoint.x = point.x;
            rotatedPoint.y = point.y;
            return rotatedPoint;
        break;
        case (1):
            rotatedPoint.x = point.y;
            rotatedPoint.y = -point.x;
            return rotatedPoint;
        break;
        case (2):
            rotatedPoint.x = -point.x;
            rotatedPoint.y = -point.y;
            return rotatedPoint;
        break;
        case (3):
            rotatedPoint.x = -point.y;
            rotatedPoint.y = point.x;
            return rotatedPoint;
        break;
    }
    return point;
}

// ---------------------------------------------------------
// Check whether the piece would fit at a new origin.
// ---------------------------------------------------------

bool Piece::fitsAt(int newX, int newY, const Board& board) const {
    CellOffset rotated;
    for (const CellOffset& cell : shape_) {
        rotated = rotatePoint(cell);
        const int screenX = newX + rotated.x;
        const int screenY = newY + rotated.y;

        if (
            screenX < 0 ||
            screenX >= xBounds_ ||
            screenY < 0 ||
            screenY >= yBounds_||
            board.isOccupied(screenX,screenY)
        ) {
            return false;
        }
    }

    // TODO: Also check the Board here, or move this logic into
    // State/Board so pieces cannot pass through settled blocks.
    return true;
}


// ---------------------------------------------------------
// Attempt to move the entire piece.
// ---------------------------------------------------------
// check if landed
// check new coordinates screen collision
// TO DO: add collision with current pieces
bool Piece::tryMove(int dx, int dy, const Board& board) {

    if (landed_) {
        return false;
    }

    const int newX = x_ + dx;
    const int newY = y_ + dy;

    if (!fitsAt(newX, newY, board)) {
        return false;
    }

    x_ = newX;
    y_ = newY;

    return true;
}


// ---------------------------------------------------------
// Gravity movement
// ---------------------------------------------------------
//  if a piece cannot fit below in any way, lock
void Piece::fall(const Board& board) {

    // Positive Y means downward on screen.
    if (!tryMove(0, 1, board)) {
        // State will notice this and lock the piece into the board.
        landed_ = true;
    }
}

void Piece::move(const Board& board) {

    // Positive Y means downward on screen.
    // TO DO: add checking logic for rotations before rotating piece. Plus add wall kicks potentially recursive try rotate w/ try move calls
    switch (command.load()) {
        case COMMAND_DOWN:
            command.exchange(COMMAND_NONE);
            while (tryMove(0, 1, board)) {
                // Keep moving down until we can't.
            }
            landed_ = true;
            break;
        case COMMAND_LEFT:
            command.exchange(COMMAND_NONE);
            tryMove(-1, 0, board);
            break;
        case COMMAND_RIGHT:
            command.exchange(COMMAND_NONE);
            tryMove(1, 0, board);
            break;
        case COMMAND_ROTATE_LEFT:
            command.exchange(COMMAND_NONE);
            if (index_ != 1) setRotation(getRotation() - 1);
            break;
        case COMMAND_ROTATE_RIGHT:
            command.exchange(COMMAND_NONE);
            if (index_ != 1) setRotation(getRotation() + 1);
            break;
        default:
            break;
    }
}


// ---------------------------------------------------------
// Tick update
// ---------------------------------------------------------

void Piece::updateState(const Board& board) {

    if (landed_) {
        return;
    }

    if (command.load() == COMMAND_LEFT || command.load() == COMMAND_RIGHT || command.load() == COMMAND_DOWN || command.load() == COMMAND_ROTATE_LEFT || command.load() == COMMAND_ROTATE_RIGHT) {
        move(board);
    }
    // Move once for every fallInterval_ ticks.
    //
    // Using subtraction instead of:
    //
    //     tick % 60 == 0
    //
    // makes each piece keep track of its own timing.
    if (tick - lastFallTick_ >= fallInterval_) {

        lastFallTick_ = tick;

        if (command.load() == COMMAND_NONE) {
            fall(board);
        }

    }
}


// ---------------------------------------------------------
// Draw piece
// ---------------------------------------------------------

void Piece::display(
    char (&screenData)[SCREEN_Y][SCREEN_X]
) {
    CellOffset rotated;
    for (const CellOffset& cell : shape_) {
        rotated = rotatePoint(cell);
        const int screenX = getX() + rotated.x;
        const int screenY = getY() + rotated.y;

        // Defensive bounds check.
        if (
            screenX >= 0 &&
            screenX < PLAY_FIELD_X &&
            screenY >= 0 &&
            screenY < PLAY_FIELD_Y
        ) {
            screenData[screenY][screenX] = symbol_;
        }
    }
}


// ---------------------------------------------------------
// Placeholder
// ---------------------------------------------------------

void Piece::select() {

    // You could eventually use this for determining which
    // object currently receives keyboard input.
}


// =========================================================
// Board
// =========================================================

Board::Board() {
    clear();
}


void Board::clear() {
    for (auto& row : cells_) {
        row.fill('\0');
    }
}


bool Board::isInside(int x, int y) const {
    return (
        x >= 0 &&
        x < PLAY_FIELD_X &&
        y >= 0 &&
        y < PLAY_FIELD_Y
    );
}


bool Board::isOccupied(int x, int y) const {
    if (!isInside(x, y)) {
        return true;
    }

    return cells_[y][x] != '\0';
}


void Board::lockPiece(const Piece& piece) {
    CellOffset rotated;
    for (const CellOffset& cell : piece.getShape()) {
        rotated = piece.rotatePoint(cell);
        const int boardX = piece.getX() + rotated.x;
        const int boardY = piece.getY() + rotated.y;

        if (isInside(boardX, boardY)) {
            cells_[boardY][boardX] = piece.getSymbol();
        }
    }

    // TODO: Clear full rows after locking a piece.
}


void Board::display(
    char (&screenData)[SCREEN_Y][SCREEN_X]
) const {
    for (int y = 0; y < PLAY_FIELD_Y; y++) {
        for (int x = 0; x < PLAY_FIELD_X; x++) {
            if (cells_[y][x] != '\0') {
                screenData[y][x] = cells_[y][x];
            }
        }
    }
}


// =========================================================
// State
// =========================================================

State::State()
    : activePiece_(
        PLAY_FIELD_X / 2 - 1,
        0,
        2,
        STARTING_PIECE_SHAPE,
        'T',
        60
    )
{
}


void State::spawnPiece() {
    int randomIndex = rand() % 7;
    // TODO: Add game-over detection if the spawn location is blocked.
    activePiece_.reset(
        PLAY_FIELD_X / 2 - 1,
        0,
        randomIndex,
        PIECE_SHAPES[randomIndex],
        PIECE_COLOR[randomIndex],
        FALL_INTERVAL.load()
    );
    if (board_.isOccupied(activePiece_.getX(),activePiece_.getY())) {
        gameEnd.exchange(true);
    }
}


void State::lockActivePiece() {
    board_.lockPiece(activePiece_);

    // TODO: This is where score updates and level/speed changes can live.
    spawnPiece();
}


void State::update() {
    activePiece_.updateState(board_);

    if (activePiece_.hasLanded()) {
        lockActivePiece();
    }
}


void State::draw(
    char (&screenData)[SCREEN_Y][SCREEN_X]
) {
    board_.display(screenData);
    activePiece_.display(screenData);
}


void State::updateAndDraw(
    char (&screenData)[SCREEN_Y][SCREEN_X]
) {
    update();
    draw(screenData);
}
