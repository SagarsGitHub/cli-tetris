#include "objects.h"


Piece::Shape STARTING_PIECE_SHAPE{{
    {0, 0},
    {-1, 0},
    {1, 0},
    {0, 1}
}};

Piece::Shape O_PIECE_SHAPE{{
    {0, 0},
    {1, 0},
    {0, 1},
    {1, 1}
}};

Piece::Shape L_PIECE_SHAPE{{
    {-1, -1},
    {-1, 0},
    {-1, 1},
    {0, 1}
}};

Piece::Shape J_PIECE_SHAPE{{
    {1, -1},
    {1, 0},
    {1, 1},
    {0, 1}
}};
Piece::Shape I_PIECE_SHAPE{{
    {0, -1},
    {0, 0},
    {0, 1},
    {0, 2}
}};

Piece::Shape S_PIECE_SHAPE{{
    {1, 0},
    {0, 0},
    {0, 1},
    {-1, 1}
}};

Piece::Shape Z_PIECE_SHAPE{{
    {-1, 0},
    {0, 0},
    {0, 1},
    {1, 1}
}};

Piece::Shape T_PIECE_SHAPE{{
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

char PIECE_COLOR[7] = {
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

bool Piece::pieceUnderneath(const Board& board) const {
    // check if any cell in the piece has a cell directly below it that is occupied
    CellOffset rotated;
    for (const CellOffset& cell : shape_) {
        rotated = rotatePoint(cell);
        const int screenX = getX() + rotated.x;
        const int screenY = getY() + rotated.y + 1; // check cell below

        if (board.isOccupied(screenX, screenY)) {
            return true;
        }
    }
    return false;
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
    return true;
}

bool Piece::fitsAtRebound(int dr, const Board& board){
    // for each cell in piece, check if it fits at the new position after rotation
    // if that rotated cell is out of bounds, compare with rotated origin to try a fits at with a rebound in oposite direction of the out of bounds cell
    CellOffset rotated;
    setRotation(rotation_ + dr);
    for (const CellOffset& cell : shape_) {
        rotated = rotatePoint(cell);
        const int screenX = x_ + rotated.x;
        const int screenY = y_ + rotated.y;
        if (
            screenX < 0 ||
            screenX >= xBounds_ ||
            screenY < 0 ||
            screenY >= yBounds_||
            board.isOccupied(screenX,screenY)
        ) {
            // if out of bounds, try to move piece in the opposite direction of the out of bounds point
            int reboundX = x_;
            int reboundY = y_;
            if (screenX < 0) reboundX += 1;
            if (screenX >= xBounds_) reboundX -= 1;
            if (screenY < 0) reboundY += 1;
            if (screenY >= yBounds_) reboundY -= 1;


            
            
            
            if (!fitsAt(reboundX, reboundY, board)) {
                // if occupied, move left, try
            
                //printf("trying left");
                if (fitsAt(reboundX-1, reboundY, board)) {
                    //printf("success");
                    x_ = reboundX - 1;
                    y_ = reboundY;
                    return true;
                }
                // if fail, move right, try
                //printf("trying right");
                if (fitsAt(reboundX+1, reboundY, board)) {
                    //printf("success");
                    x_ = reboundX + 1;
                    y_ = reboundY;
                    return true;
                }
                //printf("trying left down");
                if (fitsAt(reboundX-1, reboundY-1, board)) {
                    //printf("success");
                    x_ = reboundX - 1;
                    y_ = reboundY + 1;
                    return true;
                }
                // if fail, move right, try
                //printf("trying right down");
                if (fitsAt(reboundX+1, reboundY-1, board)) {
                    //printf("success");
                    x_ = reboundX + 1;
                    y_ = reboundY + 1;
                    return true;
                }
                // if fail, move up, try
                //printf("trying up");
                if (fitsAt(reboundX, reboundY-1, board)) {
                    //printf("success");
                    x_ = reboundX;
                    y_ = reboundY - 1;
                    return true;
                }
            }
            if (!fitsAt(reboundX, reboundY, board)) {
                setRotation(rotation_ - dr);
                return false;
            } else {
                // once the first valid rebound is found, set the piece to that position and return true
                x_ = reboundX;
                y_ = reboundY;
                return true;
            }
        }
    }
    return true;
}

bool Piece::tryRotate(int dr, const Board& board) {
    // if landed return false
    // index == 1 refers to O piece, change to enumeration for pieces later, if O piece return false
    if (landed_ || index_ == 1) {
        return false;
    }

    if (!fitsAtRebound(dr, board)) {
        return false;
    }

    // use fitsAt with an indication of what points are out of bounds
    // if out of bounds, try to move piece in the opposite direction of the out of bounds point
    // if still out of bounds, return false
    return true;
}

// ---------------------------------------------------------
// Attempt to move the entire piece.
// ---------------------------------------------------------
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
    while (tryMove(0, 1, board)) {
        // Keep moving down until it can't move anymore.
    }
    landed_ = true;  
}

void Piece::move(State& state) {
    if (commands.size() == 0) return;
    int command = commands.front();
    commands.pop();
    switch (command) {
        case COMMAND_DOWN:
            //command.exchange(COMMAND_NONE);
            tryMove(0, 1, state.getBoard());
            break;
        case COMMAND_LEFT:
            //command.exchange(COMMAND_NONE);
            tryMove(-1, 0, state.getBoard());
            break;
        case COMMAND_RIGHT:
            //command.exchange(COMMAND_NONE);
            tryMove(1, 0, state.getBoard());
            break;
        case COMMAND_ROTATE_LEFT:
            //command.exchange(COMMAND_NONE);
            tryRotate(-1, state.getBoard());
            if (pieceUnderneath(state.getBoard())) lastFallTick_ = tick; // reset fall timer if piece is above another piece after rotation
            break;
        case COMMAND_ROTATE_RIGHT:
            //command.exchange(COMMAND_NONE);
            tryRotate(1, state.getBoard());
            if (pieceUnderneath(state.getBoard())) lastFallTick_ = tick; // reset fall timer if piece is above another piece after rotation
            break;
        case COMMAND_SPACE:
            //command.exchange(COMMAND_NONE);
            fall(state.getBoard());
            break;
        case COMMAND_STORE:
            //command.exchange(COMMAND_NONE);
            state.getStoredPiece().updateState(state);
            break;
        default:
            //command.exchange(COMMAND_NONE);
            break;
    }
}


// ---------------------------------------------------------
// Tick update
// ---------------------------------------------------------

void Piece::updateState(State& state) {

    if (landed_) {
        return;
    }

    
    move(state);
    
    // Move once for every fallInterval_ ticks.
    //
    // Using subtraction instead of:
    //
    //     tick % 60 == 0
    //
    // makes each piece keep track of its own timing.
    if (tick - lastFallTick_ >= fallInterval_) {

        lastFallTick_ = tick;

        
        if (!tryMove(0, 1, state.getBoard())) {
            landed_ = true;
        }
        

    }
}


// ---------------------------------------------------------
// Draw piece
// ---------------------------------------------------------

void Piece::display(
    char (&screenData)[SCREEN_Y][SCREEN_X],
    bool safe
) {
    CellOffset rotated;
    for (const CellOffset& cell : shape_) {
        rotated = rotatePoint(cell);
        const int screenX = getX() + rotated.x;
        const int screenY = getY() + rotated.y;
        
        // Defensive bounds check. if not safe, ignore bounds check
        if ((
            screenX >= 0 &&
            screenX < PLAY_FIELD_X &&
            screenY >= 0 &&
            screenY < PLAY_FIELD_Y)
            || !safe
        ) {
            screenData[screenY][screenX] = symbol_;
        }
    }
}


// ---------------------------------------------------------
// Placeholder
// ---------------------------------------------------------

void Piece::select() {
}

// ---------------------------------------------------------
// Ghost Piece
// ---------------------------------------------------------

GhostPiece::GhostPiece(Piece& activePiece)
    : Object(activePiece.getX(), activePiece.getY(), false),
      activePiece_(activePiece),
      ghost(activePiece)
{
}

void GhostPiece::updateState(State& state) {
    ghost = state.getPiece();
    ghost.setSymbol('#');
    ghost.fall(state.getBoard());
}


void GhostPiece::display(
    char (&screenData)[SCREEN_Y][SCREEN_X],
    bool safe
) {
    ghost.display(screenData);
}

void GhostPiece::select() {
}


// ---------------------------------------------------------
// Stored Piece
// ---------------------------------------------------------

StoredPiece::StoredPiece(Piece& activePiece)
    : Object(STORED_PIECE_X,STORED_PIECE_Y, false),
    activePiece_(activePiece),
    storedPiece(activePiece)
{
    this->setX(STORED_PIECE_X);
    this->setY(STORED_PIECE_Y);
}

void StoredPiece::updateState(State& state) {
    Shape tempShape = storedPiece.getShape();
    char tempChar = storedPiece.getSymbol();

    storedPiece.setShape(activePiece_.getShape());
    storedPiece.setSymbol(activePiece_.getSymbol());
    setX(STORED_PIECE_X);
    setY(STORED_PIECE_Y);
    if (stored_){ 
        activePiece_.setShape(tempShape);
        activePiece_.setSymbol(tempChar);
        activePiece_.setRotation(0);
    } else {
        state.spawnPiece();
    }

    toggleStored(true);

}

void StoredPiece::display(
    char (&screenData)[SCREEN_Y][SCREEN_X],
    bool safe
) {
    for (const CellOffset& cell : storedPiece.getShape()) {

        const int screenX = getX() + cell.x;
        const int screenY = getY() + cell.y;

        if (
            screenX >= 0 &&
            screenX < SCREEN_X &&
            screenY >= 0 &&
            screenY < SCREEN_Y
        ) {
            screenData[screenY][screenX] = storedPiece.getSymbol();
        }
    }
}

void StoredPiece::select() {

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


}

bool Board::detectOverlap(const Piece& piece) {
    CellOffset rotated;
    for (const CellOffset& cell : piece.getShape()) {
        rotated = piece.rotatePoint(cell);
        const int boardX = piece.getX() + rotated.x;
        const int boardY = piece.getY() + rotated.y;
        // Ignoring pieces outside of the board
        if (isInside(boardX, boardY)) {
            // return true if there is an overlap
            if (isOccupied(boardX,boardY)) return true;
        }
    }
    return false;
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

void Board::clearRows(
    char (&screenData)[SCREEN_Y][SCREEN_X]
){  
    //printf("clearing Rows\r\n");
    bool rowFilled = true;
    int cleared = 0;
    for (int y = PLAY_FIELD_Y - 1; y > 0; y--) {
        for (int x = 0; x < PLAY_FIELD_X; x++) {
            if (cells_[y][x] == '\0') {
                rowFilled = false;
                break;
            }
        }
        // row cleared! shift entire array down
        if (rowFilled == true) {
            shiftRows(screenData,y);
            cleared++;
            y++;
        }
        rowFilled = true;
    }
    for (int i = 0; i < cleared;i++){
        FALL_INTERVAL.exchange(FALL_INTERVAL.load() - 2);
    }

    switch(cleared){
        case(0):
            break;
        case(1):
            score += 300;
            break;
        case(2):
            score += 500;
            break;
        case(3):
            score += 700;
            break;
        case(4):

            score += 1000;
            break;
        case(5):
            printf("how tf did you do that???");
            score += 10000;
            break;
        default:
            break;
    }
}

void Board::shiftRows(
    char (&screenData)[SCREEN_Y][SCREEN_X],
    int row
){  
    bool cleared = true;
    for (int y = row; y > 1; y--) {
        for (int x = 0; x < PLAY_FIELD_X; x++) {
            cells_[y][x] = cells_[y-1][x];
        }
    }
    for (int x = 0; x < PLAY_FIELD_X; x++) {
            cells_[0][x] = '\0';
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
    ),
    ghostPiece_(activePiece_),
    storedPiece_(activePiece_)
{
}


void State::spawnPiece() {
    int randomIndex = rand() % 7;

    activePiece_.reset(
        PLAY_FIELD_X / 2 - 1,
        0,
        randomIndex,
        PIECE_SHAPES[randomIndex],
        PIECE_COLOR[randomIndex],
        FALL_INTERVAL.load()
    );
    if (board_.detectOverlap(activePiece_)) {
        gameEnd.exchange(true);
    }
}


void State::lockActivePiece(
    char (&screenData)[SCREEN_Y][SCREEN_X]
) {
    board_.lockPiece(activePiece_);
    // TODO: Clear full rows after locking a piece.
    // starting from the bottom, check if a row if cleared, if it is, shift all rows down and update score
    board_.clearRows(screenData);
    // TODO: This is where score updates and level/speed changes can live.
    spawnPiece();
}


void State::update(
    char (&screenData)[SCREEN_Y][SCREEN_X]
) {
    activePiece_.updateState(*this);
    ghostPiece_.updateState(*this);

    if (activePiece_.hasLanded()) {
        lockActivePiece(screenData);
    }
}


void State::draw(
    char (&screenData)[SCREEN_Y][SCREEN_X]
) {
    board_.display(screenData);
    ghostPiece_.display(screenData);
    activePiece_.display(screenData);
    if (storedPiece_.stored()) storedPiece_.display(screenData);
}


void State::updateAndDraw(
    char (&screenData)[SCREEN_Y][SCREEN_X]
) {
    update(screenData);
    draw(screenData);
}
