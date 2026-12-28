#include <raylib.h>
#include <stdbool.h>
#include <unistd.h>

#define HEIGHT_AND_WIDTH 1064 

#define WHITE_ROCK  LoadTexture("./DATA/GRAFFITI/wr.png")
#define WHITE_KNIGHT LoadTexture("./DATA/GRAFFITI/wn.png")
#define WHITE_BISHOP LoadTexture("./DATA/GRAFFITI/wb.png")
#define WHITE_QUEEN LoadTexture("./DATA/GRAFFITI/wq.png")
#define WHITE_PAWN LoadTexture("./DATA/GRAFFITI/wp.png")
#define WHITE_KING LoadTexture("./DATA/GRAFFITI/wk.png")
#define BLACK_PAWN LoadTexture("./DATA/GRAFFITI/bp.png")
#define BLACK_ROCK LoadTexture("./DATA/GRAFFITI/br.png")
#define BLACK_KNIGHT LoadTexture("./DATA/GRAFFITI/bn.png")
#define BLACK_BISHOP LoadTexture("./DATA/GRAFFITI/bb.png")
#define BLACK_QUEEN LoadTexture("./DATA/GRAFFITI/bq.png")
#define BLACK_KING LoadTexture("./DATA/GRAFFITI/bk.png")

int main() {
    InitWindow(HEIGHT_AND_WIDTH, HEIGHT_AND_WIDTH, "CHESS GAMEE");

  while(!WindowShouldClose()) {
        BeginDrawing();
        DrawTexture(WHITE_ROCK, 900, 900, WHITE);
        DrawTexture(WHITE_KING, 900, 900, WHITE);
        DrawTexture(WHITE_PAWN, 900, 900, WHITE);
        DrawTexture(WHITE_PAWN, 900, 900, WHITE);
        DrawTexture(WHITE_PAWN, 900, 900, WHITE);
        DrawTexture(WHITE_PAWN, 900, 900, WHITE);
        DrawTexture(WHITE_PAWN, 900, 900, WHITE);
        DrawTexture(WHITE_PAWN, 900, 900, WHITE);
        DrawTexture(WHITE_PAWN, 900, 900, WHITE);
        DrawTexture(WHITE_PAWN, 900, 900, WHITE);
        DrawTexture(WHITE_PAWN, 900, 900, WHITE);
        DrawTexture(WHITE_BISHOP, 900, 900, WHITE);
        DrawTexture(WHITE_KNIGHT, 900, 900, WHITE);
        DrawTexture(WHITE_QUEEN, 900, 900, WHITE);
        DrawTexture(BLACK_KNIGHT, 900, 900, WHITE);
        DrawTexture(BLACK_ROCK, 900, 900, WHITE);
        DrawTexture(BLACK_BISHOP, 900, 900, WHITE);
        DrawTexture(BLACK_PAWN, 900, 900, WHITE);
        DrawTexture(BLACK_PAWN, 900, 900, WHITE);
        DrawTexture(BLACK_PAWN, 900, 900, WHITE);
        DrawTexture(BLACK_PAWN, 900, 900, WHITE);
        DrawTexture(BLACK_PAWN, 900, 900, WHITE);
        DrawTexture(BLACK_PAWN, 900, 900, WHITE);
        DrawTexture(BLACK_PAWN, 900, 900, WHITE);
        DrawTexture(BLACK_PAWN, 900, 900, WHITE);
        DrawTexture(BLACK_QUEEN, 900, 900, WHITE);
        DrawTexture(BLACK_KING, 900, 900, WHITE);
        DrawTexture(BLACK_ROCK, 900, 900, WHITE);
        DrawTexture(BLACK_ROCK, 900, 900, WHITE);
        EndDrawing();
  }
  CloseWindow();
}
