#include <stdio.h>
#include <raylib.h>
#include <stdlib.h> 
#include <string.h>
#include <strings.h>
#include <unistd.h>

#define HEIGHT_AND_WIDTH 1064 
#define SQUARE_HEIGHT_AND_WIDTH 133
#define CHESS_BOARD_DIMENSION 8
#define rows 8
#define columns 8
#define FPS 60

bool state = false;
bool chess_board_rab_drawing_stat = false;
char buf[255];
int role = 0;
int castling_inializer = 0;

// DIN RAB PEICES TEXTURESSS 
// INSTEAD OF DECLARING THOSE VARIABLES LIKEEE THIS IF WE USE "#define" THE PROGRAM LITERALLY BECOMES A MEMORY BOMBINGGG


Texture2D WHITE_ROCK;
Texture2D WHITE_KNIGHT; 
Texture2D WHITE_BISHOP; 
Texture2D WHITE_QUEEN; 
Texture2D WHITE_PAWN; 
Texture2D WHITE_KING; 

Texture2D BLACK_PAWN; 
Texture2D BLACK_ROCK; 
Texture2D BLACK_KNIGHT; 
Texture2D BLACK_BISHOP; 
Texture2D BLACK_QUEEN; 
Texture2D BLACK_KING; 



// DIN RAB SOUND :
//

Sound piece_moved;
Sound piece_clicked;

Sound Button_pressed;

// DIN RABBBB L PAWN TRACKING VARIABLESS 
int w_p_t[8];
int pawn_rab_index;

int b_p_t = 0;

// DIN RABBB YA ZIBII ZOKOMM PRESSING VARIABLES : 
int p_p_o_n = 0;

typedef struct {
    int x;
    int y;
}piece_pos;

typedef struct{
    int x;
    int y;
}piece_rab_possible_moves; 


typedef struct {
    piece_pos pos;
    char *piece_rab_name;
    bool stat;
    bool CLICKED_RAB_STAT_1;
    bool CLICKED_RAB_STAT_2;
    Vector2 POSSIBLE_RAB_MOVES[28];
    int table_index;
    int din_rab_en_passant;
    int din_rab_en_passant_rab_counter;
    int predator;
    int prey;
    int DIN_RAB_PROMOTION_COUNTER;
    int moved;
}piece;

// RAB CHESS BOARDDD 
piece CHESS_RAB_BOARD[8][8]; 

bool chess_board_iniatlizer_stat = false;

void CLEAN_RAB_TEXTURE() {
    UnloadTexture(WHITE_ROCK);
    UnloadTexture(WHITE_KNIGHT);
    UnloadTexture(WHITE_BISHOP);
    UnloadTexture(WHITE_QUEEN);
    UnloadTexture(WHITE_PAWN);
    UnloadTexture(WHITE_KING);


    UnloadTexture(BLACK_ROCK);
    UnloadTexture(BLACK_KNIGHT);
    UnloadTexture(BLACK_BISHOP);
    UnloadTexture(BLACK_QUEEN);
    UnloadTexture(BLACK_PAWN);
    UnloadTexture(BLACK_KING);
}

int w_r = 0;
int w_k = 0;
int w_b = 0;
int w_p = 1;

int b_r = 0;
int b_k = 0;
int b_b = 0;
int b_p = 1;

Vector2 pawnn;

bool k;


void DRAW(char RAB_PIECE, int XPOS, int YPOS, int RAB_SIDE, piece CHESS_RAB_BOARD[rows][columns]) {
                if(RAB_SIDE == 0) {
                    if(RAB_PIECE == 'R') {
                        DrawTexture(WHITE_ROCK, (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH, (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH, WHITE);
                      if(w_r == 0) {
                          CHESS_RAB_BOARD[0][0].pos.x = (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH; 
                          CHESS_RAB_BOARD[0][0].pos.y = (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH;
                          CHESS_RAB_BOARD[0][0].piece_rab_name = "w_r_1";
                          w_r++;
                      }else {
                          CHESS_RAB_BOARD[0][7].pos.x = (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH; 
                          CHESS_RAB_BOARD[0][7].pos.y = (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH;
                          CHESS_RAB_BOARD[0][7].piece_rab_name = "w_r_2";
                          w_r++;
                      }
                    }else if(RAB_PIECE == 'K') {
                        DrawTexture(WHITE_KNIGHT, (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH, (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH, WHITE);
                        if(w_k == 0)  {
                             CHESS_RAB_BOARD[0][1].pos.x = (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH; 
                             CHESS_RAB_BOARD[0][1].pos.y = (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH;
                             CHESS_RAB_BOARD[0][1].piece_rab_name = "w_k_1";
                             w_k++;
                        }else {
                             CHESS_RAB_BOARD[0][6].pos.x = (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH; 
                             CHESS_RAB_BOARD[0][6].pos.y = (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH;
                             CHESS_RAB_BOARD[0][6].piece_rab_name = "w_k_2";
                             w_k++;
                        }
                                              
                    }else if(RAB_PIECE== 'B') {
                        DrawTexture(WHITE_BISHOP, (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH, (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH, WHITE);
                        if(w_b == 0) {
                            CHESS_RAB_BOARD[0][2].pos.x = (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH; 
                            CHESS_RAB_BOARD[0][2].pos.y = (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH;
                            CHESS_RAB_BOARD[0][2].piece_rab_name = "w_b_1";
                            w_b++;
                        }else {
                            CHESS_RAB_BOARD[0][5].pos.x = (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH; 
                            CHESS_RAB_BOARD[0][5].pos.y = (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH;
                            CHESS_RAB_BOARD[0][5].piece_rab_name = "w_b_2";
                            w_b++;
                        }
                    }else if(RAB_PIECE== 'G') {
                        DrawTexture(WHITE_KING, (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH, (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH, WHITE);
                            CHESS_RAB_BOARD[0][3].pos.x = (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH; 
                            CHESS_RAB_BOARD[0][3].pos.y = (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH;
                            CHESS_RAB_BOARD[0][3].piece_rab_name = "w_k";
                       
                    }else if(RAB_PIECE== 'Q') {
                        DrawTexture(WHITE_QUEEN, (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH, (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH, WHITE);
                        CHESS_RAB_BOARD[0][4].pos.x = (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH; 
                        CHESS_RAB_BOARD[0][4].pos.y = (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH;
                        CHESS_RAB_BOARD[0][4].piece_rab_name = "w_q";

                      
                    }else if (RAB_PIECE == 'P') {
                        DrawTexture(WHITE_PAWN, (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH, (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH, WHITE);
                        if(w_p == 1) {
                            CHESS_RAB_BOARD[1][0].pos.x = (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH; 
                            CHESS_RAB_BOARD[1][0].pos.y = (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH;
                            CHESS_RAB_BOARD[1][0].piece_rab_name = "w_p_1";
                            w_p++;
                        }else if(w_p == 2) {

                            CHESS_RAB_BOARD[1][1].pos.x = (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH; 
                            CHESS_RAB_BOARD[1][1].pos.y = (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH;
                            CHESS_RAB_BOARD[1][1].piece_rab_name = "w_p_2";
                            w_p++;

                        }else if(w_p == 3) {
                            CHESS_RAB_BOARD[1][2].pos.x = (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH; 
                            CHESS_RAB_BOARD[1][2].pos.y = (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH;
                            CHESS_RAB_BOARD[1][2].piece_rab_name = "w_p_3";
                            w_p++;

                        }else if(w_p == 4) {
                            CHESS_RAB_BOARD[1][3].pos.x = (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH; 
                            CHESS_RAB_BOARD[1][3].pos.y = (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH;
                            CHESS_RAB_BOARD[1][3].piece_rab_name = "w_p_4";

                            w_p++;
                            
                        }else if(w_p == 5) {
                            CHESS_RAB_BOARD[1][4].pos.x = (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH; 
                            CHESS_RAB_BOARD[1][4].pos.y = (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH;
                            CHESS_RAB_BOARD[1][4].piece_rab_name = "w_p_5";

                            w_p++;
                        }else if(w_p == 6) {
                            CHESS_RAB_BOARD[1][5].pos.x = (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH; 
                            CHESS_RAB_BOARD[1][5].pos.y = (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH;
                            CHESS_RAB_BOARD[1][5].piece_rab_name = "w_p_6";

                            w_p++;

                        }else if(w_p == 7) {
                            CHESS_RAB_BOARD[1][6].pos.x = (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH; 
                            CHESS_RAB_BOARD[1][6].pos.y = (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH;
                            CHESS_RAB_BOARD[1][6].piece_rab_name = "w_p_7";

                            w_p++;
                        }else if(w_p == 8) {
                            CHESS_RAB_BOARD[1][7].pos.x = (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH; 
                            CHESS_RAB_BOARD[1][7].pos.y = (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH;
                            CHESS_RAB_BOARD[1][7].piece_rab_name = "w_p_8";

                            w_p++;
                        }
                    }
                }else if(RAB_SIDE == 1) {
                    if(RAB_PIECE == 'P') {
                        DrawTexture(BLACK_PAWN, (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH, (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH, WHITE);
                        if(b_p == 1) {
                            CHESS_RAB_BOARD[6][0].pos.x = (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH; 
                            CHESS_RAB_BOARD[6][0].pos.y = (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH;
                            CHESS_RAB_BOARD[6][0].piece_rab_name = "b_p_1";

                            b_p++;

                        }else if(b_p == 2) {
                            CHESS_RAB_BOARD[6][1].pos.x = (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH; 
                            CHESS_RAB_BOARD[6][1].pos.y = (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH;
                            CHESS_RAB_BOARD[6][1].piece_rab_name = "b_p_2";

                            b_p++;
                        }else if(b_p == 3) {
                            CHESS_RAB_BOARD[6][2].pos.x = (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH; 
                            CHESS_RAB_BOARD[6][2].pos.y = (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH;
                            CHESS_RAB_BOARD[6][2].piece_rab_name = "b_p_3";

                            b_p++;

                        }else if(b_p == 4) {
                            CHESS_RAB_BOARD[6][3].pos.x = (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH; 
                            CHESS_RAB_BOARD[6][3].pos.y = (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH;
                            CHESS_RAB_BOARD[6][3].piece_rab_name = "b_p_4";

                            b_p++;

                        }else if(b_p == 5) {
                            CHESS_RAB_BOARD[6][4].pos.x = (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH; 
                            CHESS_RAB_BOARD[6][4].pos.y = (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH;
                            CHESS_RAB_BOARD[6][4].piece_rab_name = "b_p_5";

                            b_p++;

                        }else if(b_p == 6) {
                            CHESS_RAB_BOARD[6][5].pos.x = (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH; 
                            CHESS_RAB_BOARD[6][5].pos.y = (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH;
                            CHESS_RAB_BOARD[6][5].piece_rab_name = "b_p_6";

                            b_p++;

                        }else if(b_p == 7) {
                            CHESS_RAB_BOARD[6][6].pos.x = (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH; 
                            CHESS_RAB_BOARD[6][6].pos.y = (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH;
                            CHESS_RAB_BOARD[6][6].piece_rab_name = "b_p_7";

                            b_p++;

                        }else if(b_p == 8) {
                            CHESS_RAB_BOARD[6][7].pos.x = (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH; 
                            CHESS_RAB_BOARD[6][7].pos.y = (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH;
                            CHESS_RAB_BOARD[6][7].piece_rab_name = "b_p_8";

                            b_p++;

                        }
 

                        
                    }else if(RAB_PIECE == 'R') {
                        DrawTexture(BLACK_ROCK, (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH, (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH, WHITE);
                        if(b_r == 0) {
                            CHESS_RAB_BOARD[7][0].pos.x = (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH; 
                            CHESS_RAB_BOARD[7][0].pos.y = (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH;
                            CHESS_RAB_BOARD[7][0].piece_rab_name = "b_r_1";

                            b_r++;
                        }else {
                            CHESS_RAB_BOARD[7][7].pos.x = (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH; 
                            CHESS_RAB_BOARD[7][7].pos.y = (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH;
                            CHESS_RAB_BOARD[7][7].piece_rab_name = "b_r_8";

                            b_r++;
                        }

                    }else if(RAB_PIECE == 'K') {
                        DrawTexture(BLACK_KNIGHT, (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH, (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH, WHITE);
                        if(b_k == 0) {
                           CHESS_RAB_BOARD[7][1].pos.x = (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH; 
                           CHESS_RAB_BOARD[7][1].pos.y = (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH;
                           CHESS_RAB_BOARD[7][1].piece_rab_name = "b_k_1";

                           b_k++;
                        }else {
                           CHESS_RAB_BOARD[7][6].pos.x = (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH; 
                           CHESS_RAB_BOARD[7][6].pos.y = (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH;
                           CHESS_RAB_BOARD[7][6].piece_rab_name = "b_k_2";

                           b_k++;
                        }
                                                 
                    }else if(RAB_PIECE == 'B') {
                        DrawTexture(BLACK_BISHOP, (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH, (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH, WHITE);

                        if(b_b == 0) {
                           CHESS_RAB_BOARD[7][2].pos.x = (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH; 
                           CHESS_RAB_BOARD[7][2].pos.y = (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH;
                           CHESS_RAB_BOARD[7][2].piece_rab_name = "b_b_1";

                           b_b++;
                        }else {
                           CHESS_RAB_BOARD[7][5].pos.x = (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH; 
                           CHESS_RAB_BOARD[7][5].pos.y = (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH;
                           CHESS_RAB_BOARD[7][5].piece_rab_name = "b_b_2";

                           b_b++;
                        }
                         

                        
                    }else if(RAB_PIECE == 'G') {
                        DrawTexture(BLACK_KING, (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH, (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH, WHITE);
                        CHESS_RAB_BOARD[7][3].pos.x = (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH; 
                        CHESS_RAB_BOARD[7][3].pos.y = (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH;
                        CHESS_RAB_BOARD[7][3].piece_rab_name = "b_k";

                       
                    }else if(RAB_PIECE == 'Q') {
                        DrawTexture(BLACK_QUEEN, (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH, (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH, WHITE);
                        CHESS_RAB_BOARD[7][4].pos.x = (YPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH; 
                        CHESS_RAB_BOARD[7][4].pos.y = (XPOS*SQUARE_HEIGHT_AND_WIDTH)-SQUARE_HEIGHT_AND_WIDTH;
                        CHESS_RAB_BOARD[7][4].piece_rab_name = "b_q";
                    }
                }else if(RAB_SIDE == 10) {
                    CHESS_RAB_BOARD[XPOS][YPOS].piece_rab_name = "";
                    CHESS_RAB_BOARD[XPOS][YPOS].pos.x = -1;
                    CHESS_RAB_BOARD[XPOS][YPOS].pos.y = -1;
                }
}





void RAB_DRAW_PIECES(int XPOS, int YPOS, piece CHESS_RAB_BOARD[rows][columns]) {
            if(XPOS == 1 && YPOS == 1) {
                    DRAW('R', XPOS, YPOS, 0, CHESS_RAB_BOARD);
            }else if(XPOS == 1 && YPOS == 2) {
                    DRAW('K', XPOS, YPOS, 0, CHESS_RAB_BOARD);
            }else if(XPOS == 1 && YPOS == 3) {
                    DRAW('B', XPOS, YPOS, 0, CHESS_RAB_BOARD);
            }else if(XPOS == 1 && YPOS == 4) {
                    DRAW('G', XPOS, YPOS, 0, CHESS_RAB_BOARD);
            }else if(XPOS == 1 && YPOS == 5) {
                    DRAW('Q', XPOS, YPOS, 0, CHESS_RAB_BOARD);
            }else if(XPOS == 1 && YPOS == 6) {
                    DRAW('B', XPOS, YPOS, 0, CHESS_RAB_BOARD);
            }else if(XPOS == 1 && YPOS == 7) {
                    DRAW('K', XPOS, YPOS, 0, CHESS_RAB_BOARD);
            }else if(XPOS == 1 && YPOS == 8) {
                    DRAW('R', XPOS, YPOS, 0, CHESS_RAB_BOARD);
            }else if(XPOS == 2) {
                    DRAW('P', XPOS, YPOS, 0, CHESS_RAB_BOARD);
            }
            
            // NOW DIN RABB ZOKOMMM THE BLACKK RAB PIECESS
            else if (XPOS == 7) {
                    DRAW('P', XPOS, YPOS, 1, CHESS_RAB_BOARD);
            }else if(XPOS == 8 && YPOS == 1) {
                    DRAW('R', XPOS, YPOS, 1, CHESS_RAB_BOARD);
            }else if(XPOS == 8 && YPOS == 2) {
                    DRAW('K', XPOS, YPOS, 1, CHESS_RAB_BOARD);
            }else if(XPOS == 8 && YPOS == 3) {
                    DRAW('B', XPOS, YPOS, 1, CHESS_RAB_BOARD);
            }else if(XPOS == 8 && YPOS == 4) {
                    DRAW('G', XPOS, YPOS, 1, CHESS_RAB_BOARD);
            }else if(XPOS == 8 && YPOS == 5) {
                    DRAW('Q', XPOS, YPOS, 1, CHESS_RAB_BOARD);
            }else if(XPOS == 8 && YPOS == 6) {
                    DRAW('B', XPOS, YPOS, 1, CHESS_RAB_BOARD);
            }else if(XPOS == 8 && YPOS == 7) {
                    DRAW('K', XPOS, YPOS, 1, CHESS_RAB_BOARD);
            }else if(XPOS == 8 && YPOS == 8) {
                    DRAW('R', XPOS, YPOS, 1, CHESS_RAB_BOARD);
            }else {
                DRAW('V', XPOS, YPOS, 10, CHESS_RAB_BOARD);
            }
            chess_board_rab_drawing_stat = true;
}



// -------------------------------------------------------------------------------------------------------------------------------------------------



void CLEAN_RAB_SOUND() {
  UnloadSound(piece_moved);
}


void DRAWING_RAB_ZOKOM_STAT(int k, int g, piece CHESS_RAB_BOARD[rows][rows], piece *piece) {
    piece->CLICKED_RAB_STAT_1 = true;
    piece->CLICKED_RAB_STAT_2 = true;
    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < rows; j++) {
            if(i != k || j != g) {
                CHESS_RAB_BOARD[i][j].CLICKED_RAB_STAT_1 = false;
                CHESS_RAB_BOARD[i][j].CLICKED_RAB_STAT_2 = false;
            }
        }
    }
}


// LAST DIN RAB TRY : 

void WHITE_PAWN_DIN_RAB_EN_PASSANT(piece CHESS_RAB_BOARD[rows][rows]) {
    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < rows; j++) {
            if(i == 4) {
                if(CHESS_RAB_BOARD[i][j].piece_rab_name != NULL && strlen(CHESS_RAB_BOARD[i][j].piece_rab_name) != 0) {
                    if(strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_p", 3) == 0) {
                        if((CHESS_RAB_BOARD[i+2][j+1].piece_rab_name != NULL || strlen(CHESS_RAB_BOARD[i+2][j+1].piece_rab_name) != 0) && 
                            (CHESS_RAB_BOARD[i+2][j-1].piece_rab_name != NULL || strlen(CHESS_RAB_BOARD[i+2][j-1].piece_rab_name) != 0) 
                          ) {
                            if(strncmp(CHESS_RAB_BOARD[i+2][j+1].piece_rab_name, "b_p", 3) == 0 && strncmp(CHESS_RAB_BOARD[i+2][j-1].piece_rab_name, "b_p", 3) == 0) {
                                CHESS_RAB_BOARD[i+1][j+1].din_rab_en_passant_rab_counter = 1;
                                CHESS_RAB_BOARD[i+1][j-1].din_rab_en_passant_rab_counter = 1;
                            }else if(strncmp(CHESS_RAB_BOARD[i+2][j+1].piece_rab_name, "b_p", 3) == 0) {
                                CHESS_RAB_BOARD[i+1][j+1].din_rab_en_passant_rab_counter = 1;
                            }else if(strncmp(CHESS_RAB_BOARD[i+2][j-1].piece_rab_name, "b_p", 3) == 0) {
                                CHESS_RAB_BOARD[i+1][j-1].din_rab_en_passant_rab_counter = 1;
                            }
                        } 
                    }
                }
            }
        }
    }

    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < rows; j++) {
            if(i == 4) {
                if(CHESS_RAB_BOARD[i][j].piece_rab_name != NULL && strlen(CHESS_RAB_BOARD[i][j].piece_rab_name) != 0) {
                    if(strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_p", 3) == 0) {

                        if((CHESS_RAB_BOARD[i][j+1].piece_rab_name != NULL && strlen(CHESS_RAB_BOARD[i][j+1].piece_rab_name) != 0) && (strncmp(CHESS_RAB_BOARD[i][j+1].piece_rab_name, "b_p", 3) == 0) && CHESS_RAB_BOARD[i+1][j+1].din_rab_en_passant_rab_counter == 1) {
                                CHESS_RAB_BOARD[i+1][j+1].din_rab_en_passant_rab_counter = 2;
                        }
                       
                        else if((CHESS_RAB_BOARD[i][j-1].piece_rab_name != NULL && strlen(CHESS_RAB_BOARD[i][j-1].piece_rab_name) != 0) && (strncmp(CHESS_RAB_BOARD[i][j-1].piece_rab_name, "b_p", 3) == 0) && CHESS_RAB_BOARD[i+1][j-1].din_rab_en_passant_rab_counter == 1) {
                            CHESS_RAB_BOARD[i+1][j-1].din_rab_en_passant_rab_counter = 2;
                        }
                    }
                }
            }
        }
    }

  for(int i = 0; i < rows; i++) {
      for(int j = 0; j < rows; j++) {
          if(i == 4) {
              if(role == 1) {
                  if(CHESS_RAB_BOARD[i][j].piece_rab_name != NULL && strlen(CHESS_RAB_BOARD[i][j].piece_rab_name) != 0) {
                      if(strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_p", 3) == 0) {
                          if((CHESS_RAB_BOARD[i][j+1].piece_rab_name != NULL && strlen(CHESS_RAB_BOARD[i][j+1].piece_rab_name) != 0) && (strncmp(CHESS_RAB_BOARD[i][j+1].piece_rab_name, "b_p", 3) == 0) && CHESS_RAB_BOARD[i+1][j+1].din_rab_en_passant_rab_counter == 2) {
                              CHESS_RAB_BOARD[i+1][j+1].din_rab_en_passant_rab_counter = 0;
                          }else if((CHESS_RAB_BOARD[i][j-1].piece_rab_name != NULL && strlen(CHESS_RAB_BOARD[i][j-1].piece_rab_name) != 0) && (strncmp(CHESS_RAB_BOARD[i][j-1].piece_rab_name, "b_p", 3) == 0) && CHESS_RAB_BOARD[i+1][j-1].din_rab_en_passant_rab_counter == 2) {
                              CHESS_RAB_BOARD[i+1][j-1].din_rab_en_passant_rab_counter = 0;
                          }
                      }
                  }
              }
          }
      }
  }
}


void BLACK_PAWN_DIN_RAB_EN_PASSANT(piece CHESS_RAB_BOARD[rows][rows]) {
    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < rows; j++) {
            if(i == 3) {
                if(CHESS_RAB_BOARD[i][j].piece_rab_name != NULL) {
                    if(strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_p", 3) == 0) {
                        if(((j < 7) ? (CHESS_RAB_BOARD[i-2][j+1].piece_rab_name != NULL && strlen(CHESS_RAB_BOARD[i-2][j+1].piece_rab_name) != 0) : (true)) &&
                            ((j > 0) ? (CHESS_RAB_BOARD[i-2][j-1].piece_rab_name != NULL && strlen(CHESS_RAB_BOARD[i-2][j-1].piece_rab_name) != 0) : (true))
                            ) {
                            if((j+1) < rows) {
                                
                              if(strncmp(CHESS_RAB_BOARD[i-2][j+1].piece_rab_name, "w_p", 3) == 0 && strncmp(CHESS_RAB_BOARD[i-2][j-1].piece_rab_name, "w_p", 3) == 0) {
                                CHESS_RAB_BOARD[i-1][j+1].din_rab_en_passant_rab_counter = 1;
                                CHESS_RAB_BOARD[i-1][j-1].din_rab_en_passant_rab_counter = 1;
                              }else if((j < 7) ? (strncmp(CHESS_RAB_BOARD[i-2][j+1].piece_rab_name, "w_p", 3) == 0) : (false)) {
                                CHESS_RAB_BOARD[i-1][j+1].din_rab_en_passant_rab_counter = 1;
                              }else if((j > 0) ? (strncmp(CHESS_RAB_BOARD[i-2][j-1].piece_rab_name, "w_p", 3) == 0) : (false)) {
                                printf("FIRSTTT\n");
                                CHESS_RAB_BOARD[i-1][j-1].din_rab_en_passant_rab_counter = 1;
                              }
                            }
                        }
                    }
                }
            }
        }
    } 

    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < rows; j++) {
            if(i == 3) {
                if(CHESS_RAB_BOARD[i][j].piece_rab_name != NULL) {

                    if(strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_p", 3) == 0) {
                        if((CHESS_RAB_BOARD[i][j+1].piece_rab_name != NULL && strlen(CHESS_RAB_BOARD[i][j+1].piece_rab_name) != 0) && (
                                ((CHESS_RAB_BOARD[i][j+1].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[i][j+1].piece_rab_name, "w_p", 3) == 0) : (false))) 
                                && CHESS_RAB_BOARD[i-1][j+1].din_rab_en_passant_rab_counter == 1) {
                                CHESS_RAB_BOARD[i-1][j+1].din_rab_en_passant_rab_counter = 2;
                        }
                       
                        else if((CHESS_RAB_BOARD[i][j-1].piece_rab_name != NULL && (CHESS_RAB_BOARD[i][j-1].piece_rab_name != NULL) ? (strlen(CHESS_RAB_BOARD[i][j-1].piece_rab_name) != 0) : (false)) && 
                            ((CHESS_RAB_BOARD[i][j-1].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[i][j-1].piece_rab_name, "w_p", 3) == 0) : (false)) && 
                            CHESS_RAB_BOARD[i-1][j-1].din_rab_en_passant_rab_counter == 1) {


                            CHESS_RAB_BOARD[i-1][j-1].din_rab_en_passant_rab_counter = 2;

                        }
                    }
                }
            }
        }
    }

    for(int i = 0; i < rows; i++) {
      for(int j = 0; j < rows; j++) {
          if(i == 3) {
              if(role == 0) {
                  if(CHESS_RAB_BOARD[i][j].piece_rab_name != NULL) {
                      if(strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_p", 3) == 0) {
                          if((CHESS_RAB_BOARD[i][j+1].piece_rab_name != NULL && strlen(CHESS_RAB_BOARD[i][j+1].piece_rab_name) != 0) && (strncmp(CHESS_RAB_BOARD[i][j+1].piece_rab_name, "w_p", 3) == 0) && CHESS_RAB_BOARD[i-1][j+1].din_rab_en_passant_rab_counter == 2) {
                              CHESS_RAB_BOARD[i-1][j+1].din_rab_en_passant_rab_counter = 0;
                          }else if((CHESS_RAB_BOARD[i][j-1].piece_rab_name != NULL && (CHESS_RAB_BOARD[i][j-1].piece_rab_name != NULL) ? (strlen(CHESS_RAB_BOARD[i][j-1].piece_rab_name) != 0) && (strncmp(CHESS_RAB_BOARD[i][j-1].piece_rab_name, "w_p", 3) == 0) : (false)) && CHESS_RAB_BOARD[i-1][j-1].din_rab_en_passant_rab_counter == 2) {
                              CHESS_RAB_BOARD[i-1][j-1].din_rab_en_passant_rab_counter = 0;
                          }
                      }
                  }
              }
          }
      }
  }
}

int DIN_RAB_THEME(void) {
    return 0;
}

int DIN_RAB_L_MENU(void) {
    Rectangle btn1 = { 250, 180, 300, 45 };

    Rectangle btn2 = { 250, 235, 300, 45 };

    Rectangle btn3 = { 250, 290, 300, 45 };

    Rectangle btn4 = { 250, 345, 300, 45 };



    while (!WindowShouldClose()) {
        Vector2 mouse = GetMousePosition();
        bool clicked = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

        if (IsKeyPressed(KEY_ONE)   || (clicked && CheckCollisionPointRec(mouse, btn1))) return 1; // RAB L QUEEN LENAA 
                                                                                                   
        if (IsKeyPressed(KEY_TWO)   || (clicked && CheckCollisionPointRec(mouse, btn2))) return 2; // RAB L ROOCK 
                                                                                                   
        if (IsKeyPressed(KEY_THREE) || (clicked && CheckCollisionPointRec(mouse, btn3))) return 3; // RAB L BISHOPPP 
                                                                                                   
        if (IsKeyPressed(KEY_FOUR)  || (clicked && CheckCollisionPointRec(mouse, btn4))) return 4; // ZOKOMM KNIGHT LENAA 


        BeginDrawing();

            ClearBackground(RAYWHITE);


            DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.65f));

            DrawRectangleRec(btn1, CheckCollisionPointRec(mouse, btn1) ? GRAY : BLACK);
            DrawText("STARTSSS", 270, 192, 20, WHITE);

            DrawRectangleRec(btn2, CheckCollisionPointRec(mouse, btn2) ? GRAY : BLACK);
            DrawText("2. Rook", 270, 247, 20, WHITE);

            DrawRectangleRec(btn3, CheckCollisionPointRec(mouse, btn3) ? GRAY : BLACK);
            DrawText("3. Bishop", 270, 302, 20, WHITE);

            DrawRectangleRec(btn4, CheckCollisionPointRec(mouse, btn4) ? GRAY : BLACK);
            DrawText("4. Knight", 270, 357, 20, WHITE);

        EndDrawing();
    }

    return 1; 
}



int DIN_RAB_PROMOTION_MENU(void) {

    while(!WindowShouldClose()) {

        Rectangle btn1 = {360, 297, 382, 86};

        Rectangle btn2 = {360, 450, 382, 86};

        Rectangle btn3 = {360, 603, 382, 86};

        Rectangle btn4 = {360, 756, 382, 86};

        Vector2 mouse = GetMousePosition();
        bool RAB_CLICKED = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);



        if(CheckCollisionPointRec(mouse, btn1) || CheckCollisionPointRec(mouse, btn2) || CheckCollisionPointRec(mouse, btn3) || CheckCollisionPointRec(mouse, btn4)) {
            SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
        }else {
            
            SetMouseCursor(MOUSE_CURSOR_DEFAULT);
        }

        if (IsKeyPressed(KEY_ONE)   || (RAB_CLICKED && CheckCollisionPointRec(mouse, btn1))) return 1; // RAB L QUEEN LENAA 
                                                                                                   
        if (IsKeyPressed(KEY_TWO)   || (RAB_CLICKED && CheckCollisionPointRec(mouse, btn2))) return 2; // RAB L ROOCK 
                                                                                                   
        if (IsKeyPressed(KEY_THREE) || (RAB_CLICKED && CheckCollisionPointRec(mouse, btn3))) return 3; // RAB L BISHOPPP 
                                                                                                   
        if (IsKeyPressed(KEY_FOUR)  || (RAB_CLICKED && CheckCollisionPointRec(mouse, btn4))) return 4; // ZOKOMM KNIGHT LENAA 





        BeginDrawing();
            ClearBackground(BLACK);


            DrawRectangleRec(btn1, RED);
            DrawText("1. Queen", 399, 299, 50, WHITE);

            DrawRectangleRec(btn2, RED);
            DrawText("2. ROCK", 399, 452, 50, WHITE);

            DrawRectangleRec(btn3, RED);
            DrawText("3. BISHOP", 399, 606, 50, WHITE);

            DrawRectangleRec(btn4, RED);
            DrawText("4. KNIGHT", 399, 758, 50, WHITE);

            
            // DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), BLACK);
        EndDrawing();

    }
}


int SHOW_DIN_RAB_PAWN_ZOKOM_PROMOTION(void) {
    Rectangle btn1 = { 250, 180, 300, 45 };

    Rectangle btn2 = { 250, 235, 300, 45 };

    Rectangle btn3 = { 250, 290, 300, 45 };

    Rectangle btn4 = { 250, 345, 300, 45 };



    while (!WindowShouldClose()) {
        Vector2 mouse = GetMousePosition();
        bool clicked = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

        if (IsKeyPressed(KEY_ONE)   || (clicked && CheckCollisionPointRec(mouse, btn1))) return 1; // RAB L QUEEN LENAA 
                                                                                                   
        if (IsKeyPressed(KEY_TWO)   || (clicked && CheckCollisionPointRec(mouse, btn2))) return 2; // RAB L ROOCK 
                                                                                                   
        if (IsKeyPressed(KEY_THREE) || (clicked && CheckCollisionPointRec(mouse, btn3))) return 3; // RAB L BISHOPPP 
                                                                                                   
        if (IsKeyPressed(KEY_FOUR)  || (clicked && CheckCollisionPointRec(mouse, btn4))) return 4; // ZOKOMM KNIGHT LENAA 


        BeginDrawing();

            ClearBackground(RAYWHITE);


            DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.65f));

            DrawRectangle(220, 120, 360, 295, DARKGRAY);
            DrawRectangleLinesEx((Rectangle){ 220, 120, 360, 295 }, 3, WHITE);
            DrawText("PROMOTE PAWN TO:", 265, 140, 20, YELLOW);

            DrawRectangleRec(btn1, CheckCollisionPointRec(mouse, btn1) ? GRAY : BLACK);
            DrawText("1. Queen", 270, 192, 20, WHITE);

            DrawRectangleRec(btn2, CheckCollisionPointRec(mouse, btn2) ? GRAY : BLACK);
            DrawText("2. Rook", 270, 247, 20, WHITE);

            DrawRectangleRec(btn3, CheckCollisionPointRec(mouse, btn3) ? GRAY : BLACK);
            DrawText("3. Bishop", 270, 302, 20, WHITE);

            DrawRectangleRec(btn4, CheckCollisionPointRec(mouse, btn4) ? GRAY : BLACK);
            DrawText("4. Knight", 270, 357, 20, WHITE);

        EndDrawing();
    }

    return 1; 
}


//
// IT'S DIN RABBBBB WORKING AS INTENDED 
void DRAW_RAB_WHITE_PAWN_MOVES(piece CHESS_RAB_BOARD[rows][rows], piece *piece, int i, int j, int mode) {
  if(strncmp(piece->piece_rab_name, "w_p_", 4) == 0 ) {
    
      // FIRST RAB MOVE
      // LEHNEE AWELL RAB IF KI THALI LPIECE MAZELET MA3AMLETECH L FIRST MOVE MTE3HA SO 3NADHA ZOUZ L9ODEM
      

      if (
          piece->pos.y == SQUARE_HEIGHT_AND_WIDTH && 
          (CHESS_RAB_BOARD[i+1][j].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i+1][j].piece_rab_name) == 0) && 
          (CHESS_RAB_BOARD[i+2][j].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i+2][j].piece_rab_name) == 0 ) && 
          // (
          //   (j != 7) ? (CHESS_RAB_BOARD[i+1][j+1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i+1][j+1].piece_rab_name) == 0) : (true)
          // ) && 
          // (
          //   (j != 0) ? (CHESS_RAB_BOARD[i+1][j-1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i+1][j-1].piece_rab_name) == 0) : (true) 
          // ) && 
          // (
          //     (CHESS_RAB_BOARD[i+1][j+1].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[i+1][j+1].piece_rab_name, "w_", 2) == 0) : (true)
          // ) && 

          // LENA NA3EMLOU CHECK KEN I+1 J+1 EMA EMPTY STRING OR A WHITE PIECE THEN WE CAN MOVE NORMALLY AND 
          // I+1 J-1 EMPTY STRING OR A WHITE PIECE

          (
              ((j > 0) ? (CHESS_RAB_BOARD[i+1][j-1].piece_rab_name != NULL) : (false)) ? (strncmp(CHESS_RAB_BOARD[i+1][j-1].piece_rab_name, "w_", 2) == 0 || strlen(CHESS_RAB_BOARD[i+1][j-1].piece_rab_name) == 0) : (true) 
          ) && 
          (
              ((j < 7) ? (CHESS_RAB_BOARD[i+1][j+1].piece_rab_name != NULL) : (false)) ? (strncmp(CHESS_RAB_BOARD[i+1][j+1].piece_rab_name, "w_", 2) == 0 || strlen(CHESS_RAB_BOARD[i+1][j+1].piece_rab_name) == 0) : (true)
          )
          ) {



          printf("MOVE 1\n");
          piece->table_index = 0;
          Vector2 p1 = {piece->pos.x, piece->pos.y + SQUARE_HEIGHT_AND_WIDTH};
          Vector2 p2 = {piece->pos.x + SQUARE_HEIGHT_AND_WIDTH, piece->pos.y + (SQUARE_HEIGHT_AND_WIDTH * 2)};
          Vector2 RAB_MIDDLE_POINT_1 = {(p1.x + p2.x) / 2, (p1.y + p2.y)/2};

          Vector2 p3 = {p1.x, p1.y + SQUARE_HEIGHT_AND_WIDTH};
          Vector2 p4 = {p2.x, p2.y + SQUARE_HEIGHT_AND_WIDTH};
          Vector2 RAB_MIDDLE_POINT_2 = {(p3.x + p4.x)/2, (p3.y + p4.y)/2};
          if(mode == 0) {
            DrawCircle(RAB_MIDDLE_POINT_1.x, RAB_MIDDLE_POINT_1.y, 9.2, RED);
            DrawCircle(RAB_MIDDLE_POINT_2.x, RAB_MIDDLE_POINT_2.y, 9.2, RED);
          }
          
          piece->POSSIBLE_RAB_MOVES[0] = p1;
          piece->POSSIBLE_RAB_MOVES[1] = p3;
          piece->table_index = 2;

      }



      // NORMAL MOVE
      // LEHNEEEE BA3EDD MA3AMLET L FIRST MOVE MTE3HAA KEN MAFAM HATA PIECE 9ODEMHAAA TNAJEM T9ADEM 1 FUCKING SQUARE
      
      
      else if(
          // (CHESS_RAB_BOARD[i][j].pos.y != SQUARE_HEIGHT_AND_WIDTH) && 
           
          (CHESS_RAB_BOARD[i+1][j].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i+1][j].piece_rab_name) == 0 || CHESS_RAB_BOARD[i+1][j].pos.x == -1 || strlen(CHESS_RAB_BOARD[i+1][j].piece_rab_name) != 0 || i == 4) && 
          (
           (j != 7) ?
           (CHESS_RAB_BOARD[i+1][j+1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i+1][j+1].piece_rab_name) == 0 || strncmp(CHESS_RAB_BOARD[i+1][j+1].piece_rab_name, "w_", 2) == 0 || CHESS_RAB_BOARD[i+1][j+1].pos.x == -1) : (true)
          ) && 
          (
           (j != 0) ?
           (CHESS_RAB_BOARD[i+1][j-1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i+1][j-1].piece_rab_name) == 0 || strncmp(CHESS_RAB_BOARD[i+1][j-1].piece_rab_name, "w_", 2) == 0 || CHESS_RAB_BOARD[i+1][j-1].pos.x == -1) : (true)
           )
          ) {



        printf("MOVE 2\n");
        printf("THIS IS I : %d\n", i);
        printf("THIS IS J : %d\n", j);
        printf("THIS IS THE FUCKING I+1 J+1 : %s\n", CHESS_RAB_BOARD[i+1][j+1].piece_rab_name);
        printf("THIS IS THE FUCKING I+1 J-1 : %s\n", CHESS_RAB_BOARD[i+1][j-1].piece_rab_name);
        printf("THIS IS THE FUCKING I+2 J+1 : %s\n", CHESS_RAB_BOARD[i+1][j+1].piece_rab_name);
        printf("THIS IS THE FUCKING I+2 J+1 : %s\n", CHESS_RAB_BOARD[i+1][j+1].piece_rab_name);
        piece->table_index = 0;
        Vector2 p3;
        Vector2 p4;

        
        printf("ENTERING THE FUCKING CONDITION IN MOVE 2\n");
        if(CHESS_RAB_BOARD[i+1][j].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i+1][j].piece_rab_name) == 0) {
            Vector2 p1 = {piece->pos.x, piece->pos.y + SQUARE_HEIGHT_AND_WIDTH};
            Vector2 p2 = {piece->pos.x + SQUARE_HEIGHT_AND_WIDTH, piece->pos.y + (SQUARE_HEIGHT_AND_WIDTH * 2)};
            Vector2 RAB_MIDDLE_POINT_1 = {(p1.x + p2.x) / 2, (p1.y + p2.y)/2};
            if(mode == 0)
              DrawCircle(RAB_MIDDLE_POINT_1.x, RAB_MIDDLE_POINT_1.y, 9.2, RED);

            piece->POSSIBLE_RAB_MOVES[piece->table_index] = p1;
            piece->table_index++;
        }
        
          if(i == 4) {
                       
            if((CHESS_RAB_BOARD[i+1][j+1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i+1][j+1].piece_rab_name) == 0) && (CHESS_RAB_BOARD[i+1][j+1].din_rab_en_passant_rab_counter == 2) && (strncmp(CHESS_RAB_BOARD[i][j+1].piece_rab_name, "b_p", 3) == 0) ){

                p3.x = piece->pos.x + SQUARE_HEIGHT_AND_WIDTH;
                p3.y = piece->pos.y + SQUARE_HEIGHT_AND_WIDTH;
                p4.x = piece->pos.x + (SQUARE_HEIGHT_AND_WIDTH * 2);
                p4.y = piece->pos.y + (SQUARE_HEIGHT_AND_WIDTH * 2);
                Vector2 RAB_MIDDLE_POINT_2 = {(p3.x + p4.x)/2, (p3.y + p4.y)/2};

                if(mode == 0)
                  DrawCircle(RAB_MIDDLE_POINT_2.x, RAB_MIDDLE_POINT_2.y, 9.2, RED);

                piece->POSSIBLE_RAB_MOVES[piece->table_index] = p3;
                if(CHESS_RAB_BOARD[i][j].table_index < 27) CHESS_RAB_BOARD[i][j].table_index++;

            }else if((CHESS_RAB_BOARD[i+1][j-1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i+1][j-1].piece_rab_name) == 0) && (CHESS_RAB_BOARD[i+1][j-1].din_rab_en_passant_rab_counter == 2) && (strncmp(CHESS_RAB_BOARD[i][j-1].piece_rab_name, "b_p", 3) == 0)) {
                p3.x = piece->pos.x - SQUARE_HEIGHT_AND_WIDTH;
                p3.y = piece->pos.y + SQUARE_HEIGHT_AND_WIDTH;
                p4.x = piece->pos.x;
                p4.y = piece->pos.y + (SQUARE_HEIGHT_AND_WIDTH*2);
                Vector2 RAB_MIDDLE_POINT_2 = {(p3.x + p4.x)/2, (p3.y + p4.y)/2};
                if(mode == 0)
                  DrawCircle(RAB_MIDDLE_POINT_2.x, RAB_MIDDLE_POINT_2.y, 9.2, RED);
                piece->POSSIBLE_RAB_MOVES[piece->table_index] = p3;
                if(CHESS_RAB_BOARD[i][j].table_index < 27) CHESS_RAB_BOARD[i][j].table_index++;
            }
        }



        if(piece->table_index < 27)
          piece->table_index++;
        else {
          printf("ERRORRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR\n");
          return;
        }

      }


      // RAB EATING LOGIC LENAAA
      // LEHNEEE L EATINGGG WA9ETTTT MAYTHALII HATA 9ET3AAA 9ODEMHAAA W FAMAAA ZOUZZZ BIJNABHAAA L9ODEMMM :
      else if(
          // (CHESS_RAB_BOARD[i+1][j].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i+1][j].piece_rab_name) == 0) && 
          (j < 7) && (j > 0) &&
          (
           (CHESS_RAB_BOARD[i+1][j+1].piece_rab_name != NULL && strlen(CHESS_RAB_BOARD[i+1][j+1].piece_rab_name) != 0) ?
            (strncmp(CHESS_RAB_BOARD[i+1][j+1].piece_rab_name, "b_", 2) == 0) : (false)
          ) 
          &&
          (
           (CHESS_RAB_BOARD[i+1][j-1].piece_rab_name != NULL && strlen(CHESS_RAB_BOARD[i+1][j-1].piece_rab_name) != 0)) ? 
            (strncmp(CHESS_RAB_BOARD[i+1][j-1].piece_rab_name, "b_", 2) == 0) : (false)
          ) 
          {
          
          

          printf("MOVE 3\n");
          piece->table_index = 0;

          if(CHESS_RAB_BOARD[i+1][j].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i+1][j].piece_rab_name) == 0) {
              Vector2 p1 = {piece->pos.x, piece->pos.y + SQUARE_HEIGHT_AND_WIDTH};
              Vector2 p2 = {piece->pos.x + SQUARE_HEIGHT_AND_WIDTH, piece->pos.y + (SQUARE_HEIGHT_AND_WIDTH * 2)};
              Vector2 RAB_MIDDLE_POINT_1 = {(p1.x + p2.x) / 2, (p1.y + p2.y)/2};
              if(mode == 0)
                DrawCircle(RAB_MIDDLE_POINT_1.x, RAB_MIDDLE_POINT_1.y, 9.2, RED);
              piece->POSSIBLE_RAB_MOVES[0] = p1;
              piece->table_index ++;
          }

          
          

          if(strncmp(CHESS_RAB_BOARD[i+1][j+1].piece_rab_name, "b_", 2) == 0 && strncmp(CHESS_RAB_BOARD[i+1][j-1].piece_rab_name, "b_", 2) == 0) {
              // LENAA DIN RAB L MIDDLE POINT LOULA ELI FI J+1
              Vector2 p4 = {piece->pos.x +SQUARE_HEIGHT_AND_WIDTH, piece->pos.y + SQUARE_HEIGHT_AND_WIDTH};
              Vector2 p5 = {piece->pos.x + (SQUARE_HEIGHT_AND_WIDTH * 2), piece->pos.y + (SQUARE_HEIGHT_AND_WIDTH*2)};
              Vector2 RAB_MIDDLE_POINT_2 = {(p4.x + p5.x)/2, (p4.y + p5.y)/2};

              if(mode == 0)
                DrawRing(RAB_MIDDLE_POINT_2, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));



              // LENAA DIN RABB L MIDDLE POINT THENIYAA ELI FI J-1
              Vector2 p6 = {piece->pos.x - SQUARE_HEIGHT_AND_WIDTH, piece->pos.y + SQUARE_HEIGHT_AND_WIDTH};
              Vector2 p7 = {piece->pos.x , piece->pos.y + (SQUARE_HEIGHT_AND_WIDTH*2)};
              Vector2 RAB_MIDDLE_POINT_3 = {(p6.x + p7.x)/2, (p6.y + p7.y)/2};
              if(mode == 0)
                DrawRing(RAB_MIDDLE_POINT_3, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));

              if(piece->table_index != 0) {

                piece->POSSIBLE_RAB_MOVES[1] = p4;
                piece->POSSIBLE_RAB_MOVES[2] = p6;

              }else if(piece->table_index == 0) {
                piece->POSSIBLE_RAB_MOVES[0] = p4;
                piece->POSSIBLE_RAB_MOVES[1] = p6;
              }

              piece->table_index++;
              piece->table_index++;
          }

          if(CHESS_RAB_BOARD[i][j].pos.y == SQUARE_HEIGHT_AND_WIDTH) {
              if(CHESS_RAB_BOARD[i+2][j].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i+2][j].piece_rab_name) == 0) {
                  Vector2 p6 = {piece->pos.x, piece->pos.y + (SQUARE_HEIGHT_AND_WIDTH * 2)};
                  Vector2 p7 = {piece->pos.x + SQUARE_HEIGHT_AND_WIDTH, piece->pos.y + (SQUARE_HEIGHT_AND_WIDTH * 3)};

                  Vector2 RAB_MIDDLE_POINT_4 = {(p6.x + p7.x) / 2, (p6.y + p7.y)/2};
                  if(mode == 0)
                    DrawCircle(RAB_MIDDLE_POINT_4.x, RAB_MIDDLE_POINT_4.y, 9.2, RED);


                  Vector2 RAB_MIDDLE_POINT_2 = {(p6.x + p7.x)/2, (p6.y + p7.y)/2};
                  DrawCircle(RAB_MIDDLE_POINT_2.x, RAB_MIDDLE_POINT_2.y, 9.2, RED);
                  if(piece->table_index >= 2) {
                      if(piece->table_index == 2) {
                          piece->POSSIBLE_RAB_MOVES[2] = p6;
                      }else if(piece->table_index > 2) {
                          piece->POSSIBLE_RAB_MOVES[3] = p6;
                      }
                  }
                  piece->table_index++;
              }
          }

      }


      // RAB L EATING LOGIC 
      // LEHNEEE WA9ETTT MAYTHALI 9ODEMHAA HATA 9ET3AAA BUT BIJNABHA J+1 FAMAA 9ET3AAA
      else if(
          (
            (j < 7) ? (
              (CHESS_RAB_BOARD[i+1][j+1].piece_rab_name != NULL && strlen(CHESS_RAB_BOARD[i+1][j+1].piece_rab_name) != 0) ?
                (strncmp(CHESS_RAB_BOARD[i+1][j+1].piece_rab_name, "b_", 2) == 0) : (false)
            ) : (false)
          ) 
      ) {

          printf("MOVE 4\n");
          piece->table_index = 0;

          if(CHESS_RAB_BOARD[i+1][j].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i+1][j].piece_rab_name) == 0) {
              Vector2 p1 = {piece->pos.x, piece->pos.y + SQUARE_HEIGHT_AND_WIDTH};
              Vector2 p2 = {piece->pos.x + SQUARE_HEIGHT_AND_WIDTH, piece->pos.y + (SQUARE_HEIGHT_AND_WIDTH * 2)};
              Vector2 RAB_MIDDLE_POINT_1 = {(p1.x + p2.x) / 2, (p1.y + p2.y)/2};
              if(mode == 0)
                DrawCircle(RAB_MIDDLE_POINT_1.x, RAB_MIDDLE_POINT_1.y, 9.2, RED);
              piece->POSSIBLE_RAB_MOVES[0] = p1;
              piece->table_index++;
          }
          


          Vector2 p4 = {piece->pos.x + SQUARE_HEIGHT_AND_WIDTH, piece->pos.y + SQUARE_HEIGHT_AND_WIDTH};
          Vector2 p5 = {piece->pos.x + (2*SQUARE_HEIGHT_AND_WIDTH) , piece->pos.y + (SQUARE_HEIGHT_AND_WIDTH*2)};
          Vector2 RAB_MIDDLE_POINT_2 = {(p4.x + p5.x)/2, (p4.y + p5.y)/2};

          if(mode == 0)
            DrawRing(RAB_MIDDLE_POINT_2, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));

          if(piece->table_index != 0) {
            piece->POSSIBLE_RAB_MOVES[1] = p4;
          }else if(piece->table_index == 0) {
              piece->POSSIBLE_RAB_MOVES[0] = p4;
          }

          piece->table_index++;

          if(piece->pos.y == SQUARE_HEIGHT_AND_WIDTH) {
                 Vector2 p6 = {piece->pos.x, piece->pos.y + (2*SQUARE_HEIGHT_AND_WIDTH)};
                 Vector2 p7 = {piece->pos.x + SQUARE_HEIGHT_AND_WIDTH , piece->pos.y + (SQUARE_HEIGHT_AND_WIDTH*3)};

                 Vector2 RAB_MIDDLE_POINT_3 = {(p6.x + p7.x) / 2, (p6.y + p7.y)/2};
                 if(mode == 0)
                  DrawCircle(RAB_MIDDLE_POINT_3.x, RAB_MIDDLE_POINT_3.y, 9.2, RED);

                 if(piece->table_index == 2) {
                    piece->POSSIBLE_RAB_MOVES[2] = p6;
                 }else if(piece->table_index == 1) {
                    piece->POSSIBLE_RAB_MOVES[1] = p6;
                 }
                 piece->table_index++;
            }
            

          
      }


      // RAB L EATING LOGICCC
      // LEHNEEEE KI THALI 9ODEMHAA HATA 9ET3AA BUT BIJNABHA J-1 FAMA WAHDA TNAJEM TEKELHAAA
      else if(
            (
              (j>0) ?  (
                (
                 (CHESS_RAB_BOARD[i+1][j-1].piece_rab_name != NULL && strlen(CHESS_RAB_BOARD[i+1][j-1].piece_rab_name) != 0) ? 
                    (strncmp(CHESS_RAB_BOARD[i+1][j-1].piece_rab_name, "b_", 2) == 0) : (false)
                )
                ) : (false)
            )
          ) {


             printf("MOVE 5\n");
             piece->table_index = 0;

             if(CHESS_RAB_BOARD[i+1][j].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i+1][j].piece_rab_name) == 0) {
                Vector2 p1 = {piece->pos.x, piece->pos.y + SQUARE_HEIGHT_AND_WIDTH};
                Vector2 p2 = {piece->pos.x + SQUARE_HEIGHT_AND_WIDTH, piece->pos.y + (SQUARE_HEIGHT_AND_WIDTH * 2)};
                Vector2 RAB_MIDDLE_POINT_1 = {(p1.x + p2.x) / 2, (p1.y + p2.y)/2};

                if(mode == 0)
                  DrawCircle(RAB_MIDDLE_POINT_1.x, RAB_MIDDLE_POINT_1.y, 9.2, RED);

                piece->POSSIBLE_RAB_MOVES[0] = p1;
                piece->table_index++;
             }
                     


            Vector2 p4 = {piece->pos.x - SQUARE_HEIGHT_AND_WIDTH, piece->pos.y + SQUARE_HEIGHT_AND_WIDTH};
            Vector2 p5 = {piece->pos.x , piece->pos.y + (SQUARE_HEIGHT_AND_WIDTH*2)};
            Vector2 RAB_MIDDLE_POINT_2 = {(p4.x + p5.x)/2, (p4.y + p5.y)/2};

            if(mode == 0)
              DrawRing(RAB_MIDDLE_POINT_2, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));

            if(piece->table_index != 0)
              piece->POSSIBLE_RAB_MOVES[1] = p4;
            else if(piece->table_index == 0) 
              piece->POSSIBLE_RAB_MOVES[0] = p4;

            piece->table_index++;

            if(piece->pos.y == SQUARE_HEIGHT_AND_WIDTH) {
                 Vector2 p6 = {piece->pos.x, piece->pos.y + (2*SQUARE_HEIGHT_AND_WIDTH)};
                 Vector2 p7 = {piece->pos.x + SQUARE_HEIGHT_AND_WIDTH , piece->pos.y + (SQUARE_HEIGHT_AND_WIDTH*3)};

                 Vector2 RAB_MIDDLE_POINT_3 = {(p6.x + p7.x) / 2, (p6.y + p7.y)/2};
                 DrawCircle(RAB_MIDDLE_POINT_3.x, RAB_MIDDLE_POINT_3.y, 9.2, RED);

                 if(piece->table_index == 2) {
                    piece->POSSIBLE_RAB_MOVES[2] = p6;
                 }else if(piece->table_index == 1) {
                    piece->POSSIBLE_RAB_MOVES[1] = p6;
                 }
                 piece->table_index++;
            }
            
          }


      // LEHNEEE MAZELLL WA9ETTT ELI L PIECE ELI L 9ODEMMM MAHICHHH FER8A AMA 3ANA CHNOU BICH NEKLOU INK THIS THREEE RAB CASESS : 
      // - [] J+1 AND J-1 
      // - [] J+1
      // - [] J-1
      else if(true) {

              
      }else {
              return;
      } 
  }

}

// DIN RAB L POSSIBLE MOVES FOR THE WHITE_KNIGHT : 
// J+2 I+1
// J+2 I-1 
// J-2 I+1 
// J-2 I-1 
// I+2 J+1 
// I+2 J-1 
// I-2 J+1 
// I-2 J-1

void DRAW_RAB_KNIGHT_MOVES(piece CHESS_RAB_BOARD[rows][rows], piece *piece, int i, int j, int mode) {
    if(strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_k_", 4) == 0 || strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_k_" ,4) == 0) {
          CHESS_RAB_BOARD[i][j].table_index = 0;
          if((j+2) < rows) {
              if((i+1) < rows) {
                  if(CHESS_RAB_BOARD[i+1][j+2].piece_rab_name != NULL) {
                            Vector2 p1 = {piece->pos.x + (2*SQUARE_HEIGHT_AND_WIDTH), piece->pos.y + SQUARE_HEIGHT_AND_WIDTH};
                            Vector2 p2 = {piece->pos.x + (3*SQUARE_HEIGHT_AND_WIDTH), piece->pos.y + (2*SQUARE_HEIGHT_AND_WIDTH)};
                            Vector2 RAB_MIDDLE_POINT_1 = {(p1.x + p2.x) / 2, (p1.y + p2.y)/2};

                            if(strlen(CHESS_RAB_BOARD[i+1][j+2].piece_rab_name) == 0) {

                              if(mode == 0)
                                DrawCircle(RAB_MIDDLE_POINT_1.x, RAB_MIDDLE_POINT_1.y, 9.2, RED);

                            }else if(strncmp(CHESS_RAB_BOARD[i+1][j+2].piece_rab_name, (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) ? ("b_") : ("w_"), 2) == 0) {
                              if(mode == 0)
                                DrawRing(RAB_MIDDLE_POINT_1, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));
                              }    
                            
                            
                            piece->POSSIBLE_RAB_MOVES[piece->table_index] = p1;
                            piece->table_index++;
                            
                  }else if(CHESS_RAB_BOARD[i+1][j+2].piece_rab_name == NULL) {
                      CHESS_RAB_BOARD[i+1][j+2].piece_rab_name = "";
                      Vector2 p1 = {piece->pos.x + (2*SQUARE_HEIGHT_AND_WIDTH), piece->pos.y + SQUARE_HEIGHT_AND_WIDTH};
                      Vector2 p2 = {piece->pos.x + (3*SQUARE_HEIGHT_AND_WIDTH), piece->pos.y + (2*SQUARE_HEIGHT_AND_WIDTH)};
                      Vector2 RAB_MIDDLE_POINT_1 = {(p1.x + p2.x) / 2, (p1.y + p2.y)/2};

                      if(mode == 0)
                        DrawCircle(RAB_MIDDLE_POINT_1.x, RAB_MIDDLE_POINT_1.y, 9.2, RED);

                      piece->POSSIBLE_RAB_MOVES[piece->table_index] = p1;
                      piece->table_index++;


                  }
              }

              if((i-1) < rows && (i-1) >= 0) {
                  if(CHESS_RAB_BOARD[i-1][j+2].piece_rab_name != NULL) {
                        Vector2 p1 = {piece->pos.x + (2*SQUARE_HEIGHT_AND_WIDTH), piece->pos.y - SQUARE_HEIGHT_AND_WIDTH};
                        Vector2 p2 = {piece->pos.x + (3*SQUARE_HEIGHT_AND_WIDTH), piece->pos.y};
                        Vector2 RAB_MIDDLE_POINT_1 = {(p1.x + p2.x) / 2, (p1.y + p2.y)/2};

                        if(strlen(CHESS_RAB_BOARD[i-1][j+2].piece_rab_name) == 0) {
                            if(mode == 0)
                              DrawCircle(RAB_MIDDLE_POINT_1.x, RAB_MIDDLE_POINT_1.y, 9.2, RED);
                        }else if(strncmp(CHESS_RAB_BOARD[i-1][j+2].piece_rab_name, (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) ? ("b_") : ("w_"), 2) == 0) {
                            if(mode == 0)
                              DrawRing(RAB_MIDDLE_POINT_1, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));
                          }
                        
                        piece->POSSIBLE_RAB_MOVES[piece->table_index] = p1;
                        piece->table_index++;
                  }else if(CHESS_RAB_BOARD[i+1][j+2].piece_rab_name == NULL) {
                        Vector2 p1 = {piece->pos.x + (2*SQUARE_HEIGHT_AND_WIDTH), piece->pos.y - SQUARE_HEIGHT_AND_WIDTH};
                        Vector2 p2 = {piece->pos.x + (3*SQUARE_HEIGHT_AND_WIDTH), piece->pos.y};
                        Vector2 RAB_MIDDLE_POINT_1 = {(p1.x + p2.x) / 2, (p1.y + p2.y)/2};

                        if(mode == 0)
                          DrawCircle(RAB_MIDDLE_POINT_1.x, RAB_MIDDLE_POINT_1.y, 9.2, RED);

                        piece->POSSIBLE_RAB_MOVES[piece->table_index] = p1;
                        piece->table_index++;


                  }
                  
              }
          }

          if((j-2) < rows && (j-2) >= 0) {
              if((i+1) < rows) {
                    if(CHESS_RAB_BOARD[i+1][j-2].piece_rab_name != NULL) {
                          Vector2 p1 = {piece->pos.x - (2*SQUARE_HEIGHT_AND_WIDTH), piece->pos.y + SQUARE_HEIGHT_AND_WIDTH};
                          Vector2 p2 = {piece->pos.x - SQUARE_HEIGHT_AND_WIDTH, piece->pos.y + (2 * SQUARE_HEIGHT_AND_WIDTH)};
                          Vector2 RAB_MIDDLE_POINT_1 = {(p1.x + p2.x) / 2, (p1.y + p2.y)/2};

                          if(strlen(CHESS_RAB_BOARD[i+1][j-2].piece_rab_name) == 0) {
                              if(mode == 0)
                                DrawCircle(RAB_MIDDLE_POINT_1.x, RAB_MIDDLE_POINT_1.y, 9.2, RED);
                          }

                            if(strncmp(CHESS_RAB_BOARD[i+1][j-2].piece_rab_name, (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) ? ("b_") : ("w_"), 2) == 0) {
                              if(mode == 0)
                                DrawRing(RAB_MIDDLE_POINT_1, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));
                            }
                          
                          
                          piece->POSSIBLE_RAB_MOVES[piece->table_index] = p1;
                          piece->table_index++;

                    }else if(CHESS_RAB_BOARD[i+1][j-2].piece_rab_name == NULL) {
                          Vector2 p1 = {piece->pos.x - (2*SQUARE_HEIGHT_AND_WIDTH), piece->pos.y + SQUARE_HEIGHT_AND_WIDTH};
                          Vector2 p2 = {piece->pos.x - SQUARE_HEIGHT_AND_WIDTH, piece->pos.y + (2 * SQUARE_HEIGHT_AND_WIDTH)};
                          Vector2 RAB_MIDDLE_POINT_1 = {(p1.x + p2.x) / 2, (p1.y + p2.y)/2};

                          if(mode == 0)
                            DrawCircle(RAB_MIDDLE_POINT_1.x, RAB_MIDDLE_POINT_1.y, 9.2, RED);

                          piece->POSSIBLE_RAB_MOVES[piece->table_index] = p1;
                          piece->table_index++;
                    }
              }

              if((i-1) < rows && (i-1) >= 0) {
                        if(CHESS_RAB_BOARD[i-1][j-2].piece_rab_name != NULL) {
                           Vector2 p1 = {piece->pos.x - (2*SQUARE_HEIGHT_AND_WIDTH), piece->pos.y - SQUARE_HEIGHT_AND_WIDTH};
                           Vector2 p2 = {piece->pos.x - SQUARE_HEIGHT_AND_WIDTH, piece->pos.y};
                           Vector2 RAB_MIDDLE_POINT_1 = {(p1.x + p2.x) / 2, (p1.y + p2.y)/2};

                           if(strlen(CHESS_RAB_BOARD[i-1][j-2].piece_rab_name) == 0) {
                              if(mode == 0)
                                DrawCircle(RAB_MIDDLE_POINT_1.x, RAB_MIDDLE_POINT_1.y, 9.2, RED);
                           }

                              if(strncmp(CHESS_RAB_BOARD[i-1][j-2].piece_rab_name, (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) ? ("b_") : ("w_"), 2) == 0) {
                                if(mode == 0)
                                  DrawRing(RAB_MIDDLE_POINT_1, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));
                              }
                           piece->POSSIBLE_RAB_MOVES[piece->table_index] = p1;
                           piece->table_index++;

                        }else if(CHESS_RAB_BOARD[i-1][j-2].piece_rab_name == NULL) {
                            Vector2 p1 = {piece->pos.x - (2*SQUARE_HEIGHT_AND_WIDTH), piece->pos.y - SQUARE_HEIGHT_AND_WIDTH};
                            Vector2 p2 = {piece->pos.x - SQUARE_HEIGHT_AND_WIDTH, piece->pos.y};
                            Vector2 RAB_MIDDLE_POINT_1 = {(p1.x + p2.x) / 2, (p1.y + p2.y)/2};
                            if(mode == 0)
                              DrawCircle(RAB_MIDDLE_POINT_1.x, RAB_MIDDLE_POINT_1.y, 9.2, RED);
                            piece->POSSIBLE_RAB_MOVES[piece->table_index] = p1;
                            piece->table_index++;
                        }
              }
          }


          if((i+2) < rows) {
              if((j+1) < rows) {
                      if(CHESS_RAB_BOARD[i+2][j+1].piece_rab_name != NULL) {
                        Vector2 p1 = {piece->pos.x + SQUARE_HEIGHT_AND_WIDTH, piece->pos.y + (2*SQUARE_HEIGHT_AND_WIDTH)};
                        Vector2 p2 = {piece->pos.x + (2*SQUARE_HEIGHT_AND_WIDTH), piece->pos.y + (3*SQUARE_HEIGHT_AND_WIDTH)};
                        Vector2 RAB_MIDDLE_POINT_1 = {(p1.x + p2.x) / 2, (p1.y + p2.y)/2};

                        if(strlen(CHESS_RAB_BOARD[i+2][j+1].piece_rab_name) == 0) {
                          
                          if(mode == 0)
                            DrawCircle(RAB_MIDDLE_POINT_1.x, RAB_MIDDLE_POINT_1.y, 9.2, RED);

                        }else if(strncmp(CHESS_RAB_BOARD[i+2][j+1].piece_rab_name, (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) ? ("b_") : ("w_"), 2) == 0) {
                          if(mode == 0)
                              DrawRing(RAB_MIDDLE_POINT_1, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));
                        }    
                        
                        
                        piece->POSSIBLE_RAB_MOVES[piece->table_index] = p1;
                        piece->table_index++;
                      }else if(CHESS_RAB_BOARD[i+2][j+1].piece_rab_name == NULL) {
                          CHESS_RAB_BOARD[i+2][j+1].piece_rab_name = "";
                          Vector2 p1 = {piece->pos.x + SQUARE_HEIGHT_AND_WIDTH, piece->pos.y + (2*SQUARE_HEIGHT_AND_WIDTH)};
                          Vector2 p2 = {piece->pos.x + (2*SQUARE_HEIGHT_AND_WIDTH), piece->pos.y + (3*SQUARE_HEIGHT_AND_WIDTH)};
                          Vector2 RAB_MIDDLE_POINT_1 = {(p1.x + p2.x) / 2, (p1.y + p2.y)/2};

                          if(mode == 0)
                            DrawCircle(RAB_MIDDLE_POINT_1.x, RAB_MIDDLE_POINT_1.y, 9.2, RED);

                          piece->POSSIBLE_RAB_MOVES[piece->table_index] = p1;
                          piece->table_index++;


                      }
              }

              if((j-1) < rows && (j-1) >= 0) {
                      if(CHESS_RAB_BOARD[i+2][j-1].piece_rab_name != NULL){
                        Vector2 p1 = {piece->pos.x - SQUARE_HEIGHT_AND_WIDTH, piece->pos.y + (2*SQUARE_HEIGHT_AND_WIDTH)};
                        Vector2 p2 = {piece->pos.x, piece->pos.y + (3*SQUARE_HEIGHT_AND_WIDTH)};
                        Vector2 RAB_MIDDLE_POINT_1 = {(p1.x + p2.x) / 2, (p1.y + p2.y)/2};

                        if(strlen(CHESS_RAB_BOARD[i+2][j-1].piece_rab_name) == 0) {
                            if(mode == 0)
                              DrawCircle(RAB_MIDDLE_POINT_1.x, RAB_MIDDLE_POINT_1.y, 9.2, RED);
                        }else if(strncmp(CHESS_RAB_BOARD[i+2][j-1].piece_rab_name, (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) ? ("b_") : ("w_"), 2) == 0) {
                            if(mode == 0)
                                DrawRing(RAB_MIDDLE_POINT_1, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));
                        }    
                        
                        
                        piece->POSSIBLE_RAB_MOVES[piece->table_index] = p1;
                        piece->table_index++;
                      }else if(CHESS_RAB_BOARD[i+2][j-1].piece_rab_name == NULL) {
                          CHESS_RAB_BOARD[i+2][j-1].piece_rab_name = "";
                          Vector2 p1 = {piece->pos.x - SQUARE_HEIGHT_AND_WIDTH, piece->pos.y + (2*SQUARE_HEIGHT_AND_WIDTH)};
                          Vector2 p2 = {piece->pos.x, piece->pos.y + (3*SQUARE_HEIGHT_AND_WIDTH)};
                          Vector2 RAB_MIDDLE_POINT_1 = {(p1.x + p2.x) / 2, (p1.y + p2.y)/2};

                          if(mode == 0)
                            DrawCircle(RAB_MIDDLE_POINT_1.x, RAB_MIDDLE_POINT_1.y, 9.2, RED);

                          piece->POSSIBLE_RAB_MOVES[piece->table_index] = p1;
                          piece->table_index++;


                      }
              }
          }

          if((i-2) < rows && (i-2) >= 0) {
              if((j+1) < rows) {
                      if(CHESS_RAB_BOARD[i-2][j+1].piece_rab_name != NULL){
                        Vector2 p1 = {piece->pos.x + SQUARE_HEIGHT_AND_WIDTH, piece->pos.y - (2*SQUARE_HEIGHT_AND_WIDTH)};
                        Vector2 p2 = {piece->pos.x + (2*SQUARE_HEIGHT_AND_WIDTH), piece->pos.y - SQUARE_HEIGHT_AND_WIDTH};
                        Vector2 RAB_MIDDLE_POINT_1 = {(p1.x + p2.x) / 2, (p1.y + p2.y)/2};

                        if(strlen(CHESS_RAB_BOARD[i-2][j+1].piece_rab_name) == 0) {
                            DrawCircle(RAB_MIDDLE_POINT_1.x, RAB_MIDDLE_POINT_1.y, 9.2, RED);
                        }else if(strncmp(CHESS_RAB_BOARD[i-2][j+1].piece_rab_name, strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0 ? ("b_") : ("w_"), 2) == 0) {
                          if(mode == 0)
                            DrawRing(RAB_MIDDLE_POINT_1, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));
                        }
                        piece->POSSIBLE_RAB_MOVES[piece->table_index] = p1;
                        piece->table_index++;
                      }else if(CHESS_RAB_BOARD[i-2][j+1].piece_rab_name == NULL) {
                          CHESS_RAB_BOARD[i-2][j+1].piece_rab_name = "";
                          Vector2 p1 = {piece->pos.x + SQUARE_HEIGHT_AND_WIDTH, piece->pos.y - (2*SQUARE_HEIGHT_AND_WIDTH)};
                          Vector2 p2 = {piece->pos.x + (2*SQUARE_HEIGHT_AND_WIDTH), piece->pos.y - SQUARE_HEIGHT_AND_WIDTH};
                          Vector2 RAB_MIDDLE_POINT_1 = {(p1.x + p2.x) / 2, (p1.y + p2.y)/2};

                          if(mode == 0)
                            DrawCircle(RAB_MIDDLE_POINT_1.x, RAB_MIDDLE_POINT_1.y, 9.2, RED);

                          piece->POSSIBLE_RAB_MOVES[piece->table_index] = p1;
                          piece->table_index++;


                      }
              }

              if((j-1) < rows && (j-1 >= 0)) {
                      if(CHESS_RAB_BOARD[i-2][j-1].piece_rab_name != NULL){
                        Vector2 p1 = {piece->pos.x - SQUARE_HEIGHT_AND_WIDTH, piece->pos.y - (2*SQUARE_HEIGHT_AND_WIDTH)};
                        Vector2 p2 = {piece->pos.x, piece->pos.y - SQUARE_HEIGHT_AND_WIDTH};
                        Vector2 RAB_MIDDLE_POINT_1 = {(p1.x + p2.x) / 2, (p1.y + p2.y)/2};

                        if(strlen(CHESS_RAB_BOARD[i-2][j-1].piece_rab_name) == 0) {
                            if(mode == 0)
                            DrawCircle(RAB_MIDDLE_POINT_1.x, RAB_MIDDLE_POINT_1.y, 9.2, RED);
                        }else if(strncmp(CHESS_RAB_BOARD[i-2][j-1].piece_rab_name, (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) ? ("b_") : ("w_"), 2) == 0) {
                          if(mode == 0)
                            DrawRing(RAB_MIDDLE_POINT_1, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));
                        }
                        piece->POSSIBLE_RAB_MOVES[piece->table_index] = p1;
                        piece->table_index++;

                      }else if(CHESS_RAB_BOARD[i-2][j-1].piece_rab_name == NULL) {
                          CHESS_RAB_BOARD[i-2][j-1].piece_rab_name = "";
                          Vector2 p1 = {piece->pos.x - SQUARE_HEIGHT_AND_WIDTH, piece->pos.y - (2*SQUARE_HEIGHT_AND_WIDTH)};
                          Vector2 p2 = {piece->pos.x, piece->pos.y - SQUARE_HEIGHT_AND_WIDTH};
                          Vector2 RAB_MIDDLE_POINT_1 = {(p1.x + p2.x) / 2, (p1.y + p2.y)/2};

                          if(mode == 0)
                            DrawCircle(RAB_MIDDLE_POINT_1.x, RAB_MIDDLE_POINT_1.y, 9.2, RED);

                          piece->POSSIBLE_RAB_MOVES[piece->table_index] = p1;
                          piece->table_index++;


                      }
              }
          }
     }
}



void DIN_RAB_BISHOP_AND_ROCK_RAB_VARS_RAB_INITIALIZER(int *row, int *column, int *i, int *j,int *indicator, Vector2 *tmp, piece *piece) {
    *row = *i;
    *column = *j;
    *indicator = 0;
    tmp->x = piece->pos.x;
    tmp->y = piece->pos.y;
}

void DRAW_RAB_BISHOP_MOVES(piece CHESS_RAB_BOARD[rows][rows], piece *piece, int i, int j, int mode) {
          // d 5 
          // f 7

          int row = i;
          int column = j;
          int index = 1;
          int indicator = 0;

          Vector2 tmp = {piece->pos.x, piece->pos.y};
          piece->table_index = 0;

          while((column + 1) < rows && (row+1) < rows) {
                if(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name) == 0 || strlen(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name) != 0) {
                   Vector2 v = {tmp.x + SQUARE_HEIGHT_AND_WIDTH, tmp.y + SQUARE_HEIGHT_AND_WIDTH};
                   Vector2 v2 = {v.x + SQUARE_HEIGHT_AND_WIDTH, v.y + SQUARE_HEIGHT_AND_WIDTH};
                   if(
                       (CHESS_RAB_BOARD[row+1][column+1].piece_rab_name == NULL || 
                          ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name, "b_", 2) == 0))  || 
                          ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name, "w_", 2) == 0)) || 
                          (strlen(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name) == 0)
                       )
                     ) {
                      CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[CHESS_RAB_BOARD[i][j].table_index] = v;
                      piece->table_index++;
                     
                      
                   }else if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name, "w_", 2) == 0)) || (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name, "b_", 2) == 0))   
                      indicator = 1;

                   if(indicator == 1) break;
                   Vector2 RAB_MIDDLE_POINT = {(v.x + v2.x) /2, (v.y + v2.y) / 2};

                   if(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name) == 0) {
                       if(mode == 0){
                          printf("DRAWEDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDDD\n");
                          DrawCircle(RAB_MIDDLE_POINT.x, RAB_MIDDLE_POINT.y, 9.2, RED);
                       }
                        
                   }
                   else if(strlen(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name)  != 0)  {
                      if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name, "w_", 2) == 0)) || ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name, "b_", 2) == 0))) {
                          
                        if(mode == 0)
                           DrawRing(RAB_MIDDLE_POINT, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));
                        indicator = 1;
                      }
                   }
                      
                   column++;
                   row++;
                   tmp = v;
                   if(indicator == 1) break;
               }
          }

          DIN_RAB_BISHOP_AND_ROCK_RAB_VARS_RAB_INITIALIZER(&row, &column, &i, &j, &indicator, &tmp, piece); 

          while(((column + 1) < rows) && (row - 1) >= 0) {
              if(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name) == 0 || strlen(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name) != 0) {
                   Vector2 v = {tmp.x + SQUARE_HEIGHT_AND_WIDTH, tmp.y - SQUARE_HEIGHT_AND_WIDTH};
                   Vector2 v2 = {v.x + SQUARE_HEIGHT_AND_WIDTH, v.y + SQUARE_HEIGHT_AND_WIDTH};
                   if(
                       (CHESS_RAB_BOARD[row-1][column+1].piece_rab_name == NULL || 
                          ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name, "b_", 2) == 0))  || 
                          ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name, "w_", 2) == 0)) || 
                          (strlen(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name) == 0)
                       )
                     ) {
                      CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[CHESS_RAB_BOARD[i][j].table_index] = v;
                      piece->table_index++;
                     
                      
                   }else if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name, "w_", 2) == 0)) || ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name, "b_", 2) == 0))){
                      indicator = 1;
                   }
                   if(indicator == 1) break;

                   Vector2 RAB_MIDDLE_POINT = {(v.x + v2.x) /2, (v.y + v2.y) / 2};
                   if(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name) == 0) 
                       DrawCircle(RAB_MIDDLE_POINT.x, RAB_MIDDLE_POINT.y, 9.2, RED);
                   else if(strlen(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name)  != 0)
                          if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name, "w_", 2) == 0)) || ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name, "b_", 2) == 0))) {
                              
                            
                            if(mode == 0)
                              DrawRing(RAB_MIDDLE_POINT, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));
                            indicator = 1;
                          }
                   column++;
                   row--;
                   tmp = v;
                   if(indicator == 1) break;
               }

          }

        DIN_RAB_BISHOP_AND_ROCK_RAB_VARS_RAB_INITIALIZER(&row, &column, &i, &j, &indicator, &tmp, piece); 


        while((row + 1) < rows && (column - 1) >= 0) {
            if((CHESS_RAB_BOARD[row+1][column-1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name) == 0) || strlen(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name) != 0) {
                Vector2 v = {tmp.x - SQUARE_HEIGHT_AND_WIDTH, tmp.y + SQUARE_HEIGHT_AND_WIDTH};
                Vector2 v2 = {v.x + SQUARE_HEIGHT_AND_WIDTH, v.y + SQUARE_HEIGHT_AND_WIDTH};
                if(
                       (CHESS_RAB_BOARD[row+1][column-1].piece_rab_name == NULL || 
                          ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name, "b_", 2) == 0))  || 
                          ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name, "w_", 2) == 0)) || 
                          (strlen(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name) == 0)
                       )
                     ) {
                      CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[CHESS_RAB_BOARD[i][j].table_index] = v;
                      piece->table_index++;
                }
                else if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name, "w_", 2) == 0)) || ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name, "b_", 2) == 0))){
                      indicator = 1;
                   }
                   if(indicator == 1) break;


                 
                Vector2 RAB_MIDDLE_POINT = {(v.x + v2.x) / 2, (v.y + v2.y) / 2};
                if(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name) == 0) 
                       DrawCircle(RAB_MIDDLE_POINT.x, RAB_MIDDLE_POINT.y, 9.2, RED);
                else if(strlen(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name)  != 0)
                          if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name, "w_", 2) == 0)) || ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name, "b_", 2) == 0))) {
                              
                          if(mode == 0)
                            DrawRing(RAB_MIDDLE_POINT, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));
                          indicator = 1;
                          }
                   column--;
                   row++;
                   tmp = v;
                   if (indicator == 1)
                    break;
             
            }
            
            
        }


        DIN_RAB_BISHOP_AND_ROCK_RAB_VARS_RAB_INITIALIZER(&row, &column, &i, &j, &indicator, &tmp, piece); 
        
          while((column-1) >= 0 && (row - 1) >= 0) {
              if((CHESS_RAB_BOARD[row-1][column-1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name) == 0) || strlen(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name) != 0) {
                Vector2 v = {tmp.x - SQUARE_HEIGHT_AND_WIDTH, tmp.y - SQUARE_HEIGHT_AND_WIDTH};
                Vector2 v2 = {v.x + SQUARE_HEIGHT_AND_WIDTH, v.y + SQUARE_HEIGHT_AND_WIDTH};
                if(
                       (CHESS_RAB_BOARD[row-1][column-1].piece_rab_name == NULL || 
                          ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name, "b_", 2) == 0))  || 
                          ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name, "w_", 2) == 0)) || 
                          (strlen(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name) == 0)
                       )
                     ) {
                      CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[CHESS_RAB_BOARD[i][j].table_index] = v;
                      piece->table_index++;
                }

                else if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name, "w_", 2) == 0)) || ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name, "b_", 2) == 0))){
                      indicator = 1;
                   }
                   if(indicator == 1) break;


                 
                Vector2 RAB_MIDDLE_POINT = {(v.x + v2.x) / 2, (v.y + v2.y) / 2};
                if(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name) == 0) 
                       DrawCircle(RAB_MIDDLE_POINT.x, RAB_MIDDLE_POINT.y, 9.2, RED);
                else if(strlen(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name)  != 0)
                          if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name, "w_", 2) == 0)) || ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name, "b_", 2) == 0))) {
                              
                          if(mode == 0)
                            DrawRing(RAB_MIDDLE_POINT, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));
                          indicator = 1;
                          }
                   column--;
                   row--;
                   tmp = v;
                   if (indicator == 1)
                    break;
             
            }
            
     
          }



        
}


void DRAW_DIN_RAB_ROCK_MOVES(piece CHESS_RAB_BOARD[rows][rows], piece *piece, int i, int j, int mode) {
          int row = i;
          int column = j;
          int index = 1;
          int indicator = 0;

          Vector2 tmp = {piece->pos.x, piece->pos.y};
          piece->table_index = 0;

          while((column+1) < rows) {
                if(CHESS_RAB_BOARD[row][column+1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[row][column+1].piece_rab_name) == 0 || strlen(CHESS_RAB_BOARD[row][column+1].piece_rab_name) != 0) {
                   Vector2 v = {tmp.x + SQUARE_HEIGHT_AND_WIDTH, tmp.y};
                   Vector2 v2 = {v.x + SQUARE_HEIGHT_AND_WIDTH, v.y + SQUARE_HEIGHT_AND_WIDTH};
                   if(
                       (CHESS_RAB_BOARD[row][column+1].piece_rab_name == NULL || 
                          ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row][column+1].piece_rab_name, "b_", 2) == 0))  || 
                          ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row][column+1].piece_rab_name, "w_", 2) == 0)) || 
                          (strlen(CHESS_RAB_BOARD[row][column+1].piece_rab_name) == 0)
                       )
                     ) {
                      CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[CHESS_RAB_BOARD[i][j].table_index] = v;
                      piece->table_index++;
                     
                      
                   }else if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row][column+1].piece_rab_name, "w_", 2) == 0)) || (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row][column+1].piece_rab_name, "b_", 2) == 0))   
                      indicator = 1;

                   if(indicator == 1) break;
                   Vector2 RAB_MIDDLE_POINT = {(v.x + v2.x) /2, (v.y + v2.y) / 2};
                   if(CHESS_RAB_BOARD[row][column+1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[row][column+1].piece_rab_name) == 0) 
                       DrawCircle(RAB_MIDDLE_POINT.x, RAB_MIDDLE_POINT.y, 9.2, RED);
                   else if(strlen(CHESS_RAB_BOARD[row][column+1].piece_rab_name)  != 0) 
                      if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row][column+1].piece_rab_name, "w_", 2) == 0)) || ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row][column+1].piece_rab_name, "b_", 2) == 0))) {
                          
                        if(mode == 0)
                           DrawRing(RAB_MIDDLE_POINT, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));
                        indicator = 1;
                      }
                   column++;
                   tmp = v;
                   if(indicator == 1)
                      break;
                   
               }
          }

          DIN_RAB_BISHOP_AND_ROCK_RAB_VARS_RAB_INITIALIZER(&row, &column, &i, &j, &indicator, &tmp, piece); 

          while((row+1) < rows) {
                if(CHESS_RAB_BOARD[row+1][column].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[row+1][column].piece_rab_name) == 0 || strlen(CHESS_RAB_BOARD[row+1][column].piece_rab_name) != 0) {
                   Vector2 v = {tmp.x, tmp.y+SQUARE_HEIGHT_AND_WIDTH};
                   Vector2 v2 = {v.x + SQUARE_HEIGHT_AND_WIDTH, v.y + SQUARE_HEIGHT_AND_WIDTH};
                   if(
                       (CHESS_RAB_BOARD[row+1][column].piece_rab_name == NULL || 
                          ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column].piece_rab_name, "b_", 2) == 0))  || 
                          ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column].piece_rab_name, "w_", 2) == 0)) || 
                          (strlen(CHESS_RAB_BOARD[row+1][column].piece_rab_name) == 0)
                       )
                     ) {
                      CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[CHESS_RAB_BOARD[i][j].table_index] = v;
                      piece->table_index++;


                   }else if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column].piece_rab_name, "w_", 2) == 0)) || (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column].piece_rab_name, "b_", 2) == 0))   
                      indicator = 1;

                   if(indicator == 1) break;
                   Vector2 RAB_MIDDLE_POINT = {(v.x + v2.x) /2, (v.y + v2.y) / 2};
                   if(CHESS_RAB_BOARD[row+1][column].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[row+1][column].piece_rab_name) == 0) 
                       DrawCircle(RAB_MIDDLE_POINT.x, RAB_MIDDLE_POINT.y, 9.2, RED);
                   else if(strlen(CHESS_RAB_BOARD[row+1][column].piece_rab_name)  != 0) 
                      if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column].piece_rab_name, "w_", 2) == 0)) || ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column].piece_rab_name, "b_", 2) == 0))) {

                           if(mode == 0)
                            DrawRing(RAB_MIDDLE_POINT, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));
                           indicator = 1;
                      }
                   row++;
                   tmp = v;
                   if(indicator == 1){
                      break;
                   }
               }
          }

          DIN_RAB_BISHOP_AND_ROCK_RAB_VARS_RAB_INITIALIZER(&row, &column, &i, &j, &indicator, &tmp, piece); 

          while((row-1) >= 0) {
                if(CHESS_RAB_BOARD[row-1][column].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[row-1][column].piece_rab_name) == 0 || strlen(CHESS_RAB_BOARD[row-1][column].piece_rab_name) != 0) {
                   Vector2 v = {tmp.x, tmp.y-SQUARE_HEIGHT_AND_WIDTH};
                   Vector2 v2 = {v.x + SQUARE_HEIGHT_AND_WIDTH, v.y + SQUARE_HEIGHT_AND_WIDTH};
                   if(
                       (CHESS_RAB_BOARD[row-1][column].piece_rab_name == NULL || 
                          ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column].piece_rab_name, "b_", 2) == 0))  || 
                          ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column].piece_rab_name, "w_", 2) == 0)) || 
                          (strlen(CHESS_RAB_BOARD[row-1][column].piece_rab_name) == 0)
                       )
                     ) {
                      CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[CHESS_RAB_BOARD[i][j].table_index] = v;
                      piece->table_index++;


                   }else if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column].piece_rab_name, "w_", 2) == 0)) || (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column].piece_rab_name, "b_", 2) == 0))   
                      indicator = 1;

                   if(indicator == 1) break;
                   Vector2 RAB_MIDDLE_POINT = {(v.x + v2.x) /2, (v.y + v2.y) / 2};
                   if(CHESS_RAB_BOARD[row-1][column].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[row-1][column].piece_rab_name) == 0)  {
                      if(mode == 0) {
                        DrawCircle(RAB_MIDDLE_POINT.x, RAB_MIDDLE_POINT.y, 9.2, RED);
                       }
                   }
                       
                   else if(strlen(CHESS_RAB_BOARD[row-1][column].piece_rab_name)  != 0) 
                      if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column].piece_rab_name, "w_", 2) == 0)) || ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column].piece_rab_name, "b_", 2) == 0))) {

                           if(mode == 0)
                             DrawRing(RAB_MIDDLE_POINT, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));
                           indicator = 1;
                      }
                   row--;
                   tmp = v;
                   if(indicator == 1){
                      break;
                   }
               }
          }

          DIN_RAB_BISHOP_AND_ROCK_RAB_VARS_RAB_INITIALIZER(&row, &column, &i, &j, &indicator, &tmp, piece); 

         while((column-1) >= 0) {
                if(CHESS_RAB_BOARD[row][column-1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[row][column-1].piece_rab_name) == 0 || strlen(CHESS_RAB_BOARD[row][column-1].piece_rab_name) != 0) {
                   Vector2 v = {tmp.x - SQUARE_HEIGHT_AND_WIDTH, tmp.y};
                   Vector2 v2 = {v.x + SQUARE_HEIGHT_AND_WIDTH, v.y + SQUARE_HEIGHT_AND_WIDTH};
                   if(
                       (CHESS_RAB_BOARD[row][column-1].piece_rab_name == NULL || 
                          ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row][column-1].piece_rab_name, "b_", 2) == 0))  || 
                          ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row][column-1].piece_rab_name, "w_", 2) == 0)) || 
                          (strlen(CHESS_RAB_BOARD[row][column-1].piece_rab_name) == 0)
                       )
                     ) {
                      CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[CHESS_RAB_BOARD[i][j].table_index] = v;
                      piece->table_index++;


                   }else if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row][column-1].piece_rab_name, "w_", 2) == 0)) || (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row][column-1].piece_rab_name, "b_", 2) == 0))   
                      indicator = 1;

                   if(indicator == 1) break;
                   Vector2 RAB_MIDDLE_POINT = {(v.x + v2.x) /2, (v.y + v2.y) / 2};
                   if(CHESS_RAB_BOARD[row][column-1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[row][column-1].piece_rab_name) == 0) 
                       DrawCircle(RAB_MIDDLE_POINT.x, RAB_MIDDLE_POINT.y, 9.2, RED);
                   else if(strlen(CHESS_RAB_BOARD[row][column-1].piece_rab_name)  != 0) 
                      if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row][column-1].piece_rab_name, "w_", 2) == 0)) || ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row][column-1].piece_rab_name, "b_", 2) == 0))) {

                          if(mode == 0)
                           DrawRing(RAB_MIDDLE_POINT, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));

                          indicator = 1;
                      }

                   column--;
                   tmp = v;
                   if(indicator == 1){
                      break;
                   }
               }
          }
}


void DRAW_DIN_RAB_QUEEN_MOVES(piece CHESS_RAB_BOARD[rows][rows], piece *piece, int i, int j, int mode) {

          int row = i;
          int column = j;
          int index = 1;
          int indicator = 0;

          Vector2 tmp = {piece->pos.x, piece->pos.y};
          piece->table_index = 0;

          while((column + 1) < rows && (row+1) < rows) {
                if(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name) == 0 || strlen(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name) != 0) {
                   Vector2 v = {tmp.x + SQUARE_HEIGHT_AND_WIDTH, tmp.y + SQUARE_HEIGHT_AND_WIDTH};
                   Vector2 v2 = {v.x + SQUARE_HEIGHT_AND_WIDTH, v.y + SQUARE_HEIGHT_AND_WIDTH};
                   if(
                       (CHESS_RAB_BOARD[row+1][column+1].piece_rab_name == NULL || 
                          ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name, "b_", 2) == 0))  || 
                          ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name, "w_", 2) == 0)) || 
                          (strlen(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name) == 0)
                       )
                     ) {
                      CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[CHESS_RAB_BOARD[i][j].table_index] = v;
                      piece->table_index++;
                     
                      
                   }else if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name, "w_", 2) == 0)) || (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name, "b_", 2) == 0))   
                      indicator = 1;

                   if(indicator == 1) break;
                   Vector2 RAB_MIDDLE_POINT = {(v.x + v2.x) /2, (v.y + v2.y) / 2};
                   if(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name) == 0) {
                      if(mode == 0)
                          DrawCircle(RAB_MIDDLE_POINT.x, RAB_MIDDLE_POINT.y, 9.2, RED);

                   }
                   else if(strlen(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name)  != 0) 
                      if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name, "w_", 2) == 0)) || ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name, "b_", 2) == 0))) {
                          
                           if(mode == 0)
                              DrawRing(RAB_MIDDLE_POINT, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));
                           indicator = 1;
                      }
                   column++;
                   row++;
                   tmp = v;
                   if(indicator == 1) break;
               }
          }

          DIN_RAB_BISHOP_AND_ROCK_RAB_VARS_RAB_INITIALIZER(&row, &column, &i, &j, &indicator, &tmp, piece); 

          while(((column + 1) < rows) && (row - 1) >= 0) {
              if(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name) == 0 || strlen(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name) != 0) {
                   Vector2 v = {tmp.x + SQUARE_HEIGHT_AND_WIDTH, tmp.y - SQUARE_HEIGHT_AND_WIDTH};
                   Vector2 v2 = {v.x + SQUARE_HEIGHT_AND_WIDTH, v.y + SQUARE_HEIGHT_AND_WIDTH};
                   if(
                       (CHESS_RAB_BOARD[row-1][column+1].piece_rab_name == NULL || 
                          ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name, "b_", 2) == 0))  || 
                          ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name, "w_", 2) == 0)) || 
                          (strlen(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name) == 0)
                       )
                     ) {
                      CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[CHESS_RAB_BOARD[i][j].table_index] = v;
                      piece->table_index++;
                     
                      
                   }else if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name, "w_", 2) == 0)) || ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name, "b_", 2) == 0))){
                      indicator = 1;
                   }
                   if(indicator == 1) break;

                   Vector2 RAB_MIDDLE_POINT = {(v.x + v2.x) /2, (v.y + v2.y) / 2};
                   if(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name) == 0) {

                         if(mode == 0)
                           DrawCircle(RAB_MIDDLE_POINT.x, RAB_MIDDLE_POINT.y, 9.2, RED);

                   }
                   else if(strlen(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name)  != 0)
                          if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name, "w_", 2) == 0)) || ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name, "b_", 2) == 0))) {
                              
                            
                            if(mode == 0)
                              DrawRing(RAB_MIDDLE_POINT, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));
                            indicator = 1;
                          }
                   column++;
                   row--;
                   tmp = v;
                   if(indicator == 1) break;
               }

          }

        DIN_RAB_BISHOP_AND_ROCK_RAB_VARS_RAB_INITIALIZER(&row, &column, &i, &j, &indicator, &tmp, piece); 


        while((row + 1) < rows && (column - 1) >= 0) {
            if((CHESS_RAB_BOARD[row+1][column-1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name) == 0) || strlen(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name) != 0) {
                Vector2 v = {tmp.x - SQUARE_HEIGHT_AND_WIDTH, tmp.y + SQUARE_HEIGHT_AND_WIDTH};
                Vector2 v2 = {v.x + SQUARE_HEIGHT_AND_WIDTH, v.y + SQUARE_HEIGHT_AND_WIDTH};
                if(
                       (CHESS_RAB_BOARD[row+1][column-1].piece_rab_name == NULL || 
                          ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name, "b_", 2) == 0))  || 
                          ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name, "w_", 2) == 0)) || 
                          (strlen(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name) == 0)
                       )
                     ) {
                      CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[CHESS_RAB_BOARD[i][j].table_index] = v;
                      piece->table_index++;
                }
                else if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name, "w_", 2) == 0)) || ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name, "b_", 2) == 0))){
                      indicator = 1;
                   }
                   if(indicator == 1) break;


                 
                Vector2 RAB_MIDDLE_POINT = {(v.x + v2.x) / 2, (v.y + v2.y) / 2};
                if(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name) == 0) {
                    if(mode == 0)
                          DrawCircle(RAB_MIDDLE_POINT.x, RAB_MIDDLE_POINT.y, 9.2, RED);

                }

                else if(strlen(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name)  != 0)
                          if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name, "w_", 2) == 0)) || ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name, "b_", 2) == 0))) {
                              
                          if(mode == 0)
                             DrawRing(RAB_MIDDLE_POINT, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));
                          indicator = 1;
                          }
                   column--;
                   row++;
                   tmp = v;
                   if (indicator == 1)
                    break;
             
            }
            
            
        }


        DIN_RAB_BISHOP_AND_ROCK_RAB_VARS_RAB_INITIALIZER(&row, &column, &i, &j, &indicator, &tmp, piece); 
        
          while((column-1) >= 0 && (row - 1) >= 0) {
              if((CHESS_RAB_BOARD[row-1][column-1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name) == 0) || strlen(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name) != 0) {
                Vector2 v = {tmp.x - SQUARE_HEIGHT_AND_WIDTH, tmp.y - SQUARE_HEIGHT_AND_WIDTH};
                Vector2 v2 = {v.x + SQUARE_HEIGHT_AND_WIDTH, v.y + SQUARE_HEIGHT_AND_WIDTH};
                if(
                       (CHESS_RAB_BOARD[row-1][column-1].piece_rab_name == NULL || 
                          ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name, "b_", 2) == 0))  || 
                          ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name, "w_", 2) == 0)) || 
                          (strlen(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name) == 0)
                       )
                     ) {
                      CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[CHESS_RAB_BOARD[i][j].table_index] = v;
                      piece->table_index++;
                }

                else if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name, "w_", 2) == 0)) || ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name, "b_", 2) == 0))){
                      indicator = 1;
                   }
                   if(indicator == 1) break;


                 
                Vector2 RAB_MIDDLE_POINT = {(v.x + v2.x) / 2, (v.y + v2.y) / 2};
                if(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name) == 0) {
                    if(mode == 0) {
                       DrawCircle(RAB_MIDDLE_POINT.x, RAB_MIDDLE_POINT.y, 9.2, RED);
                    }
                }
                else if(strlen(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name)  != 0)
                          if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name, "w_", 2) == 0)) || ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name, "b_", 2) == 0))) {
                              
                              if(mode == 0)
                                 DrawRing(RAB_MIDDLE_POINT, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));
                              indicator = 1;
                          }
                   column--;
                   row--;
                   tmp = v;
                   if (indicator == 1)
                    break;
             
            }
            
     
          }


        DIN_RAB_BISHOP_AND_ROCK_RAB_VARS_RAB_INITIALIZER(&row, &column, &i, &j, &indicator, &tmp, piece); 


          while((column+1) < rows) {
                if(CHESS_RAB_BOARD[row][column+1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[row][column+1].piece_rab_name) == 0 || strlen(CHESS_RAB_BOARD[row][column+1].piece_rab_name) != 0) {
                   Vector2 v = {tmp.x + SQUARE_HEIGHT_AND_WIDTH, tmp.y};
                   Vector2 v2 = {v.x + SQUARE_HEIGHT_AND_WIDTH, v.y + SQUARE_HEIGHT_AND_WIDTH};
                   if(
                       (CHESS_RAB_BOARD[row][column+1].piece_rab_name == NULL || 
                          ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row][column+1].piece_rab_name, "b_", 2) == 0))  || 
                          ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row][column+1].piece_rab_name, "w_", 2) == 0)) || 
                          (strlen(CHESS_RAB_BOARD[row][column+1].piece_rab_name) == 0)
                       )
                     ) {
                      CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[CHESS_RAB_BOARD[i][j].table_index] = v;
                      piece->table_index++;
                     
                      
                   }else if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row][column+1].piece_rab_name, "w_", 2) == 0)) || (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row][column+1].piece_rab_name, "b_", 2) == 0))   
                      indicator = 1;

                   if(indicator == 1) break;
                   Vector2 RAB_MIDDLE_POINT = {(v.x + v2.x) /2, (v.y + v2.y) / 2};
                   if(CHESS_RAB_BOARD[row][column+1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[row][column+1].piece_rab_name) == 0) {
                      if(mode == 0) {
                        DrawCircle(RAB_MIDDLE_POINT.x, RAB_MIDDLE_POINT.y, 9.2, RED);
                      }
                   }
                   else if(strlen(CHESS_RAB_BOARD[row][column+1].piece_rab_name)  != 0) 
                      if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row][column+1].piece_rab_name, "w_", 2) == 0)) || ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row][column+1].piece_rab_name, "b_", 2) == 0))) {
                          
                           if(mode == 0) {
                              DrawRing(RAB_MIDDLE_POINT, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));
                           }
                           indicator = 1;
                      }
                   column++;
                   tmp = v;
                   if(indicator == 1)
                      break;
                   
               }
          }

          DIN_RAB_BISHOP_AND_ROCK_RAB_VARS_RAB_INITIALIZER(&row, &column, &i, &j, &indicator, &tmp, piece); 

          while((row+1) < rows) {
                if(CHESS_RAB_BOARD[row+1][column].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[row+1][column].piece_rab_name) == 0 || strlen(CHESS_RAB_BOARD[row+1][column].piece_rab_name) != 0) {
                   Vector2 v = {tmp.x, tmp.y+SQUARE_HEIGHT_AND_WIDTH};
                   Vector2 v2 = {v.x + SQUARE_HEIGHT_AND_WIDTH, v.y + SQUARE_HEIGHT_AND_WIDTH};
                   if(
                       (CHESS_RAB_BOARD[row+1][column].piece_rab_name == NULL || 
                          ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column].piece_rab_name, "b_", 2) == 0))  || 
                          ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column].piece_rab_name, "w_", 2) == 0)) || 
                          (strlen(CHESS_RAB_BOARD[row+1][column].piece_rab_name) == 0)
                       )
                     ) {
                      CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[CHESS_RAB_BOARD[i][j].table_index] = v;
                      piece->table_index++;


                   }else if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column].piece_rab_name, "w_", 2) == 0)) || (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column].piece_rab_name, "b_", 2) == 0))   
                      indicator = 1;

                   if(indicator == 1) break;
                   Vector2 RAB_MIDDLE_POINT = {(v.x + v2.x) /2, (v.y + v2.y) / 2};
                   if(CHESS_RAB_BOARD[row+1][column].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[row+1][column].piece_rab_name) == 0)  {
                      if(mode == 0) {
                        DrawCircle(RAB_MIDDLE_POINT.x, RAB_MIDDLE_POINT.y, 9.2, RED);
                      }
                   }
                   else if(strlen(CHESS_RAB_BOARD[row+1][column].piece_rab_name)  != 0) 
                      if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column].piece_rab_name, "w_", 2) == 0)) || ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row+1][column].piece_rab_name, "b_", 2) == 0))) {

                           if(mode == 0) 
                              DrawRing(RAB_MIDDLE_POINT, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));
                           indicator = 1;
                      }
                   row++;
                   tmp = v;
                   if(indicator == 1){
                      break;
                   }
               }
          }

          DIN_RAB_BISHOP_AND_ROCK_RAB_VARS_RAB_INITIALIZER(&row, &column, &i, &j, &indicator, &tmp, piece); 

          while((row-1) >= 0) {
                if(CHESS_RAB_BOARD[row-1][column].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[row-1][column].piece_rab_name) == 0 || strlen(CHESS_RAB_BOARD[row-1][column].piece_rab_name) != 0) {
                   Vector2 v = {tmp.x, tmp.y-SQUARE_HEIGHT_AND_WIDTH};
                   Vector2 v2 = {v.x + SQUARE_HEIGHT_AND_WIDTH, v.y + SQUARE_HEIGHT_AND_WIDTH};
                   if(
                       (CHESS_RAB_BOARD[row-1][column].piece_rab_name == NULL || 
                          ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column].piece_rab_name, "b_", 2) == 0))  || 
                          ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column].piece_rab_name, "w_", 2) == 0)) || 
                          (strlen(CHESS_RAB_BOARD[row-1][column].piece_rab_name) == 0)
                       )
                     ) {
                      CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[CHESS_RAB_BOARD[i][j].table_index] = v;
                      piece->table_index++;


                   }else if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column].piece_rab_name, "w_", 2) == 0)) || (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column].piece_rab_name, "b_", 2) == 0))   
                      indicator = 1;

                   if(indicator == 1) break;
                   Vector2 RAB_MIDDLE_POINT = {(v.x + v2.x) /2, (v.y + v2.y) / 2};
                   if(CHESS_RAB_BOARD[row-1][column].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[row-1][column].piece_rab_name) == 0) {
                      if(mode == 0) {
                          DrawCircle(RAB_MIDDLE_POINT.x, RAB_MIDDLE_POINT.y, 9.2, RED);
                      }
                   }
                   else if(strlen(CHESS_RAB_BOARD[row-1][column].piece_rab_name)  != 0) 
                      if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column].piece_rab_name, "w_", 2) == 0)) || ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row-1][column].piece_rab_name, "b_", 2) == 0))) {

                           if(mode == 0) 
                              DrawRing(RAB_MIDDLE_POINT, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));

                           indicator = 1;
                      }
                   row--;
                   tmp = v;
                   if(indicator == 1){
                      break;
                   }
               }
          }

          DIN_RAB_BISHOP_AND_ROCK_RAB_VARS_RAB_INITIALIZER(&row, &column, &i, &j, &indicator, &tmp, piece); 

         while((column-1) >= 0) {
                if(CHESS_RAB_BOARD[row][column-1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[row][column-1].piece_rab_name) == 0 || strlen(CHESS_RAB_BOARD[row][column-1].piece_rab_name) != 0) {
                   Vector2 v = {tmp.x - SQUARE_HEIGHT_AND_WIDTH, tmp.y};
                   Vector2 v2 = {v.x + SQUARE_HEIGHT_AND_WIDTH, v.y + SQUARE_HEIGHT_AND_WIDTH};
                   if(
                       (CHESS_RAB_BOARD[row][column-1].piece_rab_name == NULL || 
                          ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row][column-1].piece_rab_name, "b_", 2) == 0))  || 
                          ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row][column-1].piece_rab_name, "w_", 2) == 0)) || 
                          (strlen(CHESS_RAB_BOARD[row][column-1].piece_rab_name) == 0)
                       )
                     ) {
                      CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[CHESS_RAB_BOARD[i][j].table_index] = v;
                      piece->table_index++;


                   }else if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row][column-1].piece_rab_name, "w_", 2) == 0)) || (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row][column-1].piece_rab_name, "b_", 2) == 0))   
                      indicator = 1;

                   if(indicator == 1) break;
                   Vector2 RAB_MIDDLE_POINT = {(v.x + v2.x) /2, (v.y + v2.y) / 2};
                   if(CHESS_RAB_BOARD[row][column-1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[row][column-1].piece_rab_name) == 0) {
                      if(mode == 0) {
                          DrawCircle(RAB_MIDDLE_POINT.x, RAB_MIDDLE_POINT.y, 9.2, RED);
                      }
                   }
                   else if(strlen(CHESS_RAB_BOARD[row][column-1].piece_rab_name)  != 0) 
                      if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row][column-1].piece_rab_name, "w_", 2) == 0)) || ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) && (strncmp(CHESS_RAB_BOARD[row][column-1].piece_rab_name, "b_", 2) == 0))) {

                           if(mode == 0)
                              DrawRing(RAB_MIDDLE_POINT, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));
                           indicator = 1;
                      }

                   column--;
                   tmp = v;
                   if(indicator == 1){
                      break;
                   }
               }
          }

}

void DIN_RAB_KING_INITIALIZER(int *row, int *column, int *i, int *j) {
    *row = *i;
    *column = *j;
}

bool CHECK_DIN_RAB_SQUARE_SAFETY(piece CHESS_RAB_BOARD[rows][rows], int i, int j, char DIN_RAB_SIDE, int mode) {
    // LENA LAZEMNI NCHOUFF DIN RABBB 4 HAJETTT : 
    // L KNIGHT 
    // L ROCK 
    // L QUEEN 
    // L BISHOP
    
    // HOW THE FUCK AM I DOING IT ? 
    // NCHOUF ROCK AND BISHOP RANGE FOR THE FUTURE FUCKING SQUARE 
    // AMA FAMA EDGE CASE 
    // LOUL KI THALI FAMA PAWN YNAJEM YEKLEKK RETURN FALSE WALA KEN JEE B3IDD BARCHAA MATA3MIL CHAYY IT IS OKK
    // THE SAME THING NA3IMLOUHH M3AA L KINGG 
    // * BICH YKOUN SYMBOL FOR THOSE EDGE CASE FI RAB L FOLLOWING BLOCK 
    // AND THE OTHER EDGE CASE WA9ET MATKOUN NULL LITERALLY EMPTY RAB BLOCK MATA3MILL HATA 3ASBAAA

    int row = i, column = j;

    if(DIN_RAB_SIDE == 'W' || DIN_RAB_SIDE == 'B'){

      // TAWW DIN RABB KNIGHTTTT 
      if(((row+2) < rows) && ((column+1) < rows)) {
          if(CHESS_RAB_BOARD[row+2][column+1].piece_rab_name == NULL) {};
          if(CHESS_RAB_BOARD[row+2][column+1].piece_rab_name != NULL) {
                if(strncmp(CHESS_RAB_BOARD[row+2][column+1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_k_") : ("w_k_"), 4) == 0) return false;
          }
      }

      if(((row+2) < rows) && ((column-1) >= 0)) {
          if(CHESS_RAB_BOARD[row+2][column-1].piece_rab_name == NULL) {};
          if(CHESS_RAB_BOARD[row+2][column-1].piece_rab_name != NULL) {
              if(strncmp(CHESS_RAB_BOARD[row+2][column-1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_k_") : ("w_k_"), 4) == 0) return false;
          }
      }

      if(((row-2) >= 0) && ((column+1) < rows)) {
          if(CHESS_RAB_BOARD[row-2][column+1].piece_rab_name == NULL) {};
          if(CHESS_RAB_BOARD[row-2][column+1].piece_rab_name != NULL) {
              if(strncmp(CHESS_RAB_BOARD[row-2][column+1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_k_") : ("w_k_"), 4) == 0) return false;
          }
      }

      if(((row-2) >= 0) && ((column-1) >= 0)) {
          if(CHESS_RAB_BOARD[row-2][column-1].piece_rab_name == NULL) {};
          if(CHESS_RAB_BOARD[row-2][column-1].piece_rab_name != NULL) {
              if(strncmp(CHESS_RAB_BOARD[row-2][column-1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_k_") : ("w_k_"), 4) == 0) return false;
          }
      }

      if(((column+2) < rows) && ((row+1) < rows)) {
          if(CHESS_RAB_BOARD[row+1][column+2].piece_rab_name == NULL){};
          if(CHESS_RAB_BOARD[row+1][column+2].piece_rab_name != NULL) {
              if(strncmp(CHESS_RAB_BOARD[row+1][column+2].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_k_") : ("w_k_"), 4) == 0) return false;
          }
      }

      if(((column+2) < rows) && ((row-1) >= 0)) {
          if(CHESS_RAB_BOARD[row-1][column+2].piece_rab_name == NULL) {};
          if(CHESS_RAB_BOARD[row-1][column+2].piece_rab_name != NULL) {
              if(strncmp(CHESS_RAB_BOARD[row-1][column+2].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_k_") : ("w_k_"), 4) == 0) return false;
          }
      }

      if(((column-2) >= 0) && ((row+1) < rows)) {
          if(CHESS_RAB_BOARD[row+1][column-2].piece_rab_name == NULL) {};
          if(CHESS_RAB_BOARD[row+1][column-2].piece_rab_name != NULL) {
              if(strncmp(CHESS_RAB_BOARD[row+1][column-2].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_k_") : ("w_k_"), 4) == 0) return false;
          }
      }

      if(((column-2) >= 0) && ((row-1) >= 0)) {
          if(CHESS_RAB_BOARD[row-1][column-2].piece_rab_name == NULL) {};
          if(CHESS_RAB_BOARD[row-1][column-2].piece_rab_name != NULL) {
              if(strncmp(CHESS_RAB_BOARD[row-1][column-2].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_k_") : ("w_k_"), 4) == 0) return false;
          }
      }

      DIN_RAB_KING_INITIALIZER(&row, &column, &i, &j);

      // DIN RAB ZOKOMMM L BISHOPP CHECK AND THE QUEEN FOR SUREEE

      while(((row+1) < rows) && (column+1) < rows) {
          if(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name == NULL) {}

          if(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name != NULL) {
            if(strncmp(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_r") : ("w_r"), 3) == 0) break;

            // * : HERE
            if(strncmp(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_p") : ("w_p"), 3) == 0 && (mode == 0) || strncmp(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_k") : ("w_k"), 3) == 0 && (mode == 0)) {

                 if(DIN_RAB_SIDE == 'W') {

                    if((((row+1) - i) == 1) && (((column+1) - j) == 1)) return false;

                 }else if(DIN_RAB_SIDE == 'B') {

                    if(strncmp(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name, "w_k", 3) == 0) {
                        if(((row+1) - i) == 1 && ((column+1) - j) == 1) return false;
                    }

                 }

                 break;
            }

            if(strncmp(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("w_") : ("b_") ,2) == 0) break;
              if(strncmp(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_") : ("w_"), 2) == 0) {
                    printf("HERE IS THE FAULT IN %s[%d][%d]\n" , CHESS_RAB_BOARD[row+1][column+1].piece_rab_name,row+1, column+1);
                    return false;
              }

          }
          row++;
          column++;
      }

      DIN_RAB_KING_INITIALIZER(&row, &column, &i, &j);

      while(((row+1) < rows) && (column-1) >= 0) {


          if(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name == NULL) {};
          if(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name != NULL) {

              if(strncmp(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_r") : ("w_r"), 3) == 0) break;
              if(strncmp(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_p") : ("w_p"), 3) == 0 && (mode == 0) || strncmp(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_k") : ("w_k"), 3) == 0 && (mode == 0) && strlen(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name) == 3) {

                 if(DIN_RAB_SIDE == 'W') {

                    if(((row+1) - i) == 1 && (j-(column-1)) == 1) return false;

                 }else if(DIN_RAB_SIDE == 'B') {

                    if(strncmp(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name, "w_k", 3) == 0) {
                        if(((row+1) - i) == 1 && (j-(column-1)) == 1) return false;
                    }

                 }

                  break;
              }

              if(strncmp(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("w_") : ("b_") ,2) == 0) break;

              if(strncmp(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_") : ("w_"), 2) == 0) {
                  printf("HERE IS THE FAULT IN %s[%d][%d]\n" , CHESS_RAB_BOARD[row+1][column-1].piece_rab_name,row+1, column-1);
                  return false;
              }
          } 
          row++;
          column--;
      }

      DIN_RAB_KING_INITIALIZER(&row, &column, &i, &j);

      while(((row-1) >= 0) && (column+1) < rows) {

          if(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name == NULL) {};

          if(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name != NULL) {

              if(strncmp(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_r") : ("w_r"), 3) == 0) break;

              if(strncmp(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_p") : ("w_p"), 3) == 0 && (mode == 0) || strncmp(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_k") : ("w_k"), 3) == 0 && (mode == 0)) {


                 if(DIN_RAB_SIDE == 'B') {

                    if((i - (row-1)) == 1 && ((column+1) - j) == 1) return false;

                 }else if(DIN_RAB_SIDE == 'W') {

                    if(strncmp(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name, "b_k", 3) == 0) {
                        if((i - (row-1)) == 1 && ((column+1) - j) == 1) return false;
                    }

                 }


                  break;
              }

              if(strncmp(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("w_") : ("b_") ,2) == 0) break;
              if(strncmp(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_") : ("w_"), 2) == 0) {
                  printf("HERE IS THE FAULT IN %s[%d][%d]\n" , CHESS_RAB_BOARD[row-1][column+1].piece_rab_name,row-1, column+1);
                  return false;
              }
          }
          row--;
          column++;
      }

      DIN_RAB_KING_INITIALIZER(&row, &column, &i, &j);

      while((((row-1) >= 0)) && ((column-1) >= 0)) {
          if(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name == NULL) {};
          if(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name != NULL) {
              if(strncmp(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_r") : ("w_r"), 3) == 0) break;

              if(strncmp(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_p") : ("w_p"), 3) == 0 && (mode == 0) || strncmp(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_k") : ("w_k"), 3) == 0 && (mode == 0)) {

                 if(DIN_RAB_SIDE == 'B') {

                       if(((i - (row-1)) == 1) && ((j - (column-1)) == 1)) return false;

                 }else if(DIN_RAB_SIDE == 'W') {

                    if(strncmp(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name, "b_k", 3) == 0) {
                       if(((i - (row-1)) == 1) && ((j - (column-1)) == 1)) return false;
                    }

                 }

                  break;
              }

              if(strncmp(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("w_") : ("b_") ,2) == 0) break;
              if(strncmp(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_") : ("w_"), 2) == 0) {
                  printf("HERE IS THE FAULT IN %s[%d][%d]\n" , CHESS_RAB_BOARD[row-1][column-1].piece_rab_name,row-1, column-1);
                  return false;
              }
          }
          row--;
          column--;
      }

      DIN_RAB_KING_INITIALIZER(&row, &column, &i, &j);

      // NOW THE FUCKING ROCKKK 

      while(((row-1) >= 0)) {
          if(CHESS_RAB_BOARD[row-1][column].piece_rab_name == NULL) {};
          if(CHESS_RAB_BOARD[row-1][column].piece_rab_name != NULL) {

              // LENA JRA CHANGE FIL RAB L CONDITION TO DISTINCT THE KNIGHT FROM THE KING BY CHECKING THE PIECE NAME RAB LENGTH
              if(strncmp(CHESS_RAB_BOARD[row-1][column].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_p") : ("w_p"), 3) == 0 || strncmp(CHESS_RAB_BOARD[row-1][column].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_k") : ("w_k"), 3) == 0  || strncmp(CHESS_RAB_BOARD[row-1][column].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_b") : ("w_b"), 3) == 0) {

                  if( strncmp(CHESS_RAB_BOARD[row-1][column].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_k") : ("w_k"), 3) == 0 && (mode == 0)) {
                    if((i - (row-1)) == 1) return false;
                  }

                  break;
              }

              if(strncmp(CHESS_RAB_BOARD[row-1][column].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("w_") : ("b_") ,2) == 0) break;

              if(strncmp(CHESS_RAB_BOARD[row-1][column].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_") : ("w_"), 2) == 0) {
                  printf("HERE IS THE FAULT IN %s[%d][%d]\n" , CHESS_RAB_BOARD[row-1][column-1].piece_rab_name,row-1, column);
                  return false;
              }
          }
          row--;
      }

      DIN_RAB_KING_INITIALIZER(&row, &column, &i, &j);

      while((row+1) < rows) {
          if(CHESS_RAB_BOARD[row+1][column].piece_rab_name == NULL) {};
          if(CHESS_RAB_BOARD[row+1][column].piece_rab_name != NULL) {
              if(strncmp(CHESS_RAB_BOARD[row+1][column].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_p") : ("w_p"), 3) == 0 || strncmp(CHESS_RAB_BOARD[row+1][column].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_k") : ("w_k"), 3) == 0 || strncmp(CHESS_RAB_BOARD[row+1][column].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_b") : ("w_b"), 3) == 0) {

                  if(strncmp(CHESS_RAB_BOARD[row+1][column].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_k") : ("w_k"), 3) == 0 && (mode == 0))  {

                      if(((row+1) - i) == 1) return false;

                  }

                  break;
              }

              if(strncmp(CHESS_RAB_BOARD[row+1][column].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("w_") : ("b_") ,2) == 0) break;

              if(strncmp(CHESS_RAB_BOARD[row+1][column].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_") : ("w_"), 2) == 0) {
                  return false;
              }
          }
          row++;
      }

      DIN_RAB_KING_INITIALIZER(&row, &column, &i, &j);

      while((column+1) < rows) {
          if(CHESS_RAB_BOARD[row][column+1].piece_rab_name == NULL) {};
          if(CHESS_RAB_BOARD[row][column+1].piece_rab_name != NULL) {

              if(strncmp(CHESS_RAB_BOARD[row][column+1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_p") : ("w_p"), 3) == 0 || strncmp(CHESS_RAB_BOARD[row][column+1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_k") : ("w_k"), 3) == 0 ||  strncmp(CHESS_RAB_BOARD[row][column+1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_b") : ("w_b"), 3) == 0) {

                  if(strncmp(CHESS_RAB_BOARD[row][column+1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_k") : ("w_k"), 3) == 0 && (mode == 0)) {
                    if(((column+1)-j) == 1) return false;
                  }


                  break;
              }

              if(strncmp(CHESS_RAB_BOARD[row][column+1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("w_") : ("b_") ,2) == 0) break;
              if(strncmp(CHESS_RAB_BOARD[row][column+1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_") : ("w_"), 2) == 0) {
                  printf("HERE IS THE FAULT IN %s[%d][%d]\n" , CHESS_RAB_BOARD[row][column+1].piece_rab_name,row, column+1);
                  return false;
              }
          }
          column++;
      }

      DIN_RAB_KING_INITIALIZER(&row, &column, &i, &j);

      while((column-1) >= 0) {
          if(CHESS_RAB_BOARD[row][column-1].piece_rab_name == NULL) {};
          if(CHESS_RAB_BOARD[row][column-1].piece_rab_name != NULL) {

              if(strncmp(CHESS_RAB_BOARD[row][column-1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_p") : ("w_p"), 3) == 0 || strncmp(CHESS_RAB_BOARD[row][column-1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_k") : ("w_k"), 3) == 0   ||  strncmp(CHESS_RAB_BOARD[row][column-1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_b") : ("w_b"), 3) == 0) {

                  if(strncmp(CHESS_RAB_BOARD[row][column-1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_k") : ("w_k"), 3) == 0 && (mode == 0)) {
                      if((j - (column-1)) == 1) return false;
                  }

                  break;
              }

              if(strncmp(CHESS_RAB_BOARD[row][column-1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("w_") : ("b_") ,2) == 0) break;
              if(strncmp(CHESS_RAB_BOARD[row][column-1].piece_rab_name, (DIN_RAB_SIDE == 'W') ? ("b_") : ("w_"), 2) == 0) {
                  printf("HERE IS THE FAULT IN %s[%d][%d]\n" , CHESS_RAB_BOARD[row][column-1].piece_rab_name,row, column-1);
                  return false;
              }
          }
          column--;
      }

    }
    return true;

}


int DRAW_DIN_RAB_KING_MOVES(piece CHESS_RAB_BOARD[rows][rows], piece *piece, int i, int j, int mode){
    int row = i;
    int column = j;
    int row_index_moves = 0;
    int column_index_moves = 0;
    piece->table_index = 0;

    // LEHNAAA CHECKMATE TEST WMA5IDMITCHH WBE5EL BICH NFASA5 RAB L VARIABLE MIN DIN RAB L FUNCTION LKOL SO FUCK ITTT
    int possible_rab_moves = 0;

    if((row+1) < rows && (column+1) < rows){
      if(CHECK_DIN_RAB_SQUARE_SAFETY(CHESS_RAB_BOARD, row+1, column+1, (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) ? ('W') : ('B'), 0) == true){


          Vector2 v = {CHESS_RAB_BOARD[i][j].pos.x + SQUARE_HEIGHT_AND_WIDTH, CHESS_RAB_BOARD[i][j].pos.y + SQUARE_HEIGHT_AND_WIDTH};
          Vector2 v2 = {CHESS_RAB_BOARD[i][j].pos.x + (2*SQUARE_HEIGHT_AND_WIDTH), CHESS_RAB_BOARD[i][j].pos.y + (2*SQUARE_HEIGHT_AND_WIDTH)};
          Vector2 RAB_MIDDLE_POINT = {(v.x + v2.x) / 2, (v.y + v2.y)/2};

                    
          // LENAAA NA3EMLOUU RAB CHECK KEN L PIECE ELI BAHTHEKK BITHABETT MIN NAFESS SIDE MTE3IKKK WITHH THAT JUST PASS ITT
          if (
              (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0 && ((CHESS_RAB_BOARD[row+1][column+1].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name, "w_", 2) == 0) : (false)))
              || (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && ((CHESS_RAB_BOARD[row+1][column+1].piece_rab_name != NULL) ? ((strncmp(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name, "b_", 2) == 0)) : (false))) {
              

          }
          else if((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0 && ((CHESS_RAB_BOARD[row+1][column+1].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name, "b_", 2) == 0) : (false)))
              || (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && (CHESS_RAB_BOARD[row+1][column+1].piece_rab_name != NULL) ? ((strncmp(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name, "w_", 2) == 0)) : (false)) {
              piece->POSSIBLE_RAB_MOVES[piece->table_index] = v;
              piece->table_index++;

              if(mode == 0)
                DrawRing(RAB_MIDDLE_POINT, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));

              possible_rab_moves++;
          }
          else {
              piece->POSSIBLE_RAB_MOVES[piece->table_index] = v;
              piece->table_index++;

              if (mode == 0)
                DrawCircle(RAB_MIDDLE_POINT.x, RAB_MIDDLE_POINT.y, 9.2, RED);

              possible_rab_moves++;
          }

      } 
    }



    if((row+1) < rows){

      if(CHECK_DIN_RAB_SQUARE_SAFETY(CHESS_RAB_BOARD, row+1, column, (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) ? ('W') : ('B'), 0) == true){
          Vector2 v = {CHESS_RAB_BOARD[i][j].pos.x, CHESS_RAB_BOARD[i][j].pos.y + SQUARE_HEIGHT_AND_WIDTH};
          Vector2 v2 = {CHESS_RAB_BOARD[i][j].pos.x + SQUARE_HEIGHT_AND_WIDTH, CHESS_RAB_BOARD[i][j].pos.y + (2*SQUARE_HEIGHT_AND_WIDTH)};
          Vector2 RAB_MIDDLE_POINT = {(v.x + v2.x) / 2, (v.y + v2.y)/2};

          

          if((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0 && ((CHESS_RAB_BOARD[row+1][column].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row+1][column].piece_rab_name, "w_", 2) == 0) : (false)))
              || (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && ((CHESS_RAB_BOARD[row+1][column].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row+1][column].piece_rab_name, "b_", 2) == 0) : (false))) {

          }

          else if(
              (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0 && ((CHESS_RAB_BOARD[row+1][column].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row+1][column].piece_rab_name, "b_", 2) == 0) : (false)))
              ||((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && ((CHESS_RAB_BOARD[row+1][column].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row+1][column].piece_rab_name, "w_", 2) == 0) : (false)))
              ) {

              if(mode == 0)
                DrawRing(RAB_MIDDLE_POINT, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));

              piece->POSSIBLE_RAB_MOVES[piece->table_index] = v;
              piece->table_index++;

              possible_rab_moves++;
          }
          
          else {
              if(mode == 0)
                DrawCircle(RAB_MIDDLE_POINT.x, RAB_MIDDLE_POINT.y, 9.2, RED);

              piece->POSSIBLE_RAB_MOVES[piece->table_index] = v;
              piece->table_index++;

              possible_rab_moves++;
          }

      }else {
          row_index_moves = 1;
      }  
    }


    if((row+1) < rows && (column-1) >= 0){

      if(CHECK_DIN_RAB_SQUARE_SAFETY(CHESS_RAB_BOARD, row+1, column-1, (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) ? ('W') : ('B'), 0) == true){
          Vector2 v = {CHESS_RAB_BOARD[i][j].pos.x - SQUARE_HEIGHT_AND_WIDTH, CHESS_RAB_BOARD[i][j].pos.y + SQUARE_HEIGHT_AND_WIDTH};
          Vector2 v2 = {CHESS_RAB_BOARD[i][j].pos.x, CHESS_RAB_BOARD[i][j].pos.y + (2*SQUARE_HEIGHT_AND_WIDTH)};
          Vector2 RAB_MIDDLE_POINT = {(v.x + v2.x) / 2, (v.y + v2.y)/2};

          if((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0 && ((CHESS_RAB_BOARD[row+1][column-1].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name, "w_", 2) == 0) : (false)))
              || (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && ((CHESS_RAB_BOARD[row+1][column-1].piece_rab_name != NULL) ? ((strncmp(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name, "b_", 2) == 0)) : (false))) {

          }
          else if((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0 && ((CHESS_RAB_BOARD[row+1][column-1].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name, "b_", 2) == 0) : (false)))
              || ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && ((CHESS_RAB_BOARD[row+1][column-1].piece_rab_name != NULL) ? ((strncmp(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name, "w_", 2) == 0)) : (false)))) {

              if(mode == 0)
                DrawRing(RAB_MIDDLE_POINT, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));

              piece->POSSIBLE_RAB_MOVES[piece->table_index] = v;
              piece->table_index++;

              possible_rab_moves++;
          }
          
          else {
              if(mode == 0)
                DrawCircle(RAB_MIDDLE_POINT.x, RAB_MIDDLE_POINT.y, 9.2, RED);

              piece->POSSIBLE_RAB_MOVES[piece->table_index] = v;
              piece->table_index++;

              possible_rab_moves++;
          }

      }  
    }


    if((column+1) < rows){

      if(CHECK_DIN_RAB_SQUARE_SAFETY(CHESS_RAB_BOARD, row, column+1, (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) ? ('W') : ('B'), 0) == true){
          Vector2 v = {CHESS_RAB_BOARD[i][j].pos.x + SQUARE_HEIGHT_AND_WIDTH, CHESS_RAB_BOARD[i][j].pos.y};
          Vector2 v2 = {CHESS_RAB_BOARD[i][j].pos.x + (2*SQUARE_HEIGHT_AND_WIDTH), CHESS_RAB_BOARD[i][j].pos.y + SQUARE_HEIGHT_AND_WIDTH};
          Vector2 RAB_MIDDLE_POINT = {(v.x + v2.x) / 2, (v.y + v2.y)/2};

          

          if((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0 && ((CHESS_RAB_BOARD[row][column+1].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row][column+1].piece_rab_name, "w_", 2) == 0) : (false)) || 
              (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && ((CHESS_RAB_BOARD[row][column+1].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row][column+1].piece_rab_name, "b_", 2) == 0) : (false)))){

          }
          else if((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0 && ((CHESS_RAB_BOARD[row][column+1].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row][column+1].piece_rab_name, "b_", 2) == 0) : (false)))
              || (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && ((CHESS_RAB_BOARD[row][column+1].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row][column+1].piece_rab_name, "w_", 2) == 0) : (false))) {

              if(mode == 0)
                DrawRing(RAB_MIDDLE_POINT, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));

              piece->POSSIBLE_RAB_MOVES[piece->table_index] = v;
              piece->table_index++;
              possible_rab_moves++;

          }
          
          else {

              if(mode == 0)
                DrawCircle(RAB_MIDDLE_POINT.x, RAB_MIDDLE_POINT.y, 9.2, RED);

              piece->POSSIBLE_RAB_MOVES[piece->table_index] = v;
              piece->table_index++;
 
              possible_rab_moves++;
          }

      }else {
         column_index_moves = 1;       
      }  
    }


    if((column-1) >= 0 && column_index_moves == 0){

      if(CHECK_DIN_RAB_SQUARE_SAFETY(CHESS_RAB_BOARD, row, column-1, (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) ? ('W') : ('B'), 0) == true){
          Vector2 v = {CHESS_RAB_BOARD[i][j].pos.x - SQUARE_HEIGHT_AND_WIDTH, CHESS_RAB_BOARD[i][j].pos.y};
          Vector2 v2 = {CHESS_RAB_BOARD[i][j].pos.x, CHESS_RAB_BOARD[i][j].pos.y + SQUARE_HEIGHT_AND_WIDTH};
          Vector2 RAB_MIDDLE_POINT = {(v.x + v2.x) / 2, (v.y + v2.y)/2};


          if((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0 && ((CHESS_RAB_BOARD[row][column-1].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row][column-1].piece_rab_name, "w_", 2) == 0) : (false))) ||
              (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && ((CHESS_RAB_BOARD[row][column-1].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row][column-1].piece_rab_name, "b_", 2) == 0) : (false))){

          }

          else if((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0 && ((CHESS_RAB_BOARD[row][column-1].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row][column-1].piece_rab_name, "b_", 2) == 0) : (false))) ||
              (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && ((CHESS_RAB_BOARD[row][column-1].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row][column-1].piece_rab_name, "w_", 2) == 0) : (false))) {
              if(mode == 0)
                DrawRing(RAB_MIDDLE_POINT, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));

              piece->POSSIBLE_RAB_MOVES[piece->table_index] = v;
              piece->table_index++;

              possible_rab_moves++;
          }

          
          else {

              piece->POSSIBLE_RAB_MOVES[piece->table_index] = v;
              piece->table_index++;

              if(mode == 0)
                DrawCircle(RAB_MIDDLE_POINT.x, RAB_MIDDLE_POINT.y, 9.2, RED);
              possible_rab_moves++;
          }

      }  
    }


    if((row-1) >= 0 && (column+1) < rows){

      if(CHECK_DIN_RAB_SQUARE_SAFETY(CHESS_RAB_BOARD, row-1, column+1, (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) ? ('W') : ('B'), 0) == true){
          Vector2 v = {CHESS_RAB_BOARD[i][j].pos.x + SQUARE_HEIGHT_AND_WIDTH, CHESS_RAB_BOARD[i][j].pos.y - SQUARE_HEIGHT_AND_WIDTH};
          Vector2 v2 = {CHESS_RAB_BOARD[i][j].pos.x + (2*SQUARE_HEIGHT_AND_WIDTH), CHESS_RAB_BOARD[i][j].pos.y};
          Vector2 RAB_MIDDLE_POINT = {(v.x + v2.x) / 2, (v.y + v2.y)/2};



          if((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0 && ((CHESS_RAB_BOARD[row-1][column+1].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name, "w_", 2) == 0) : (false))) 
              || (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && ((CHESS_RAB_BOARD[row-1][column+1].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name, "b_", 2) == 0) : (false))){

          }

          else if((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0 && ((CHESS_RAB_BOARD[row-1][column+1].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name, "b_", 2) == 0) : (false))) 
              || (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && ((CHESS_RAB_BOARD[row-1][column+1].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name, "w_", 2) == 0) : (false))) {

              if (mode == 0)
                DrawRing(RAB_MIDDLE_POINT, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));

              possible_rab_moves++;

              piece->POSSIBLE_RAB_MOVES[piece->table_index] = v;
              piece->table_index++;

          }
          
          else {
              if(mode == 0)
                DrawCircle(RAB_MIDDLE_POINT.x, RAB_MIDDLE_POINT.y, 9.2, RED);

              piece->POSSIBLE_RAB_MOVES[piece->table_index] = v;
              piece->table_index++;

              possible_rab_moves++;
          }

      }  
    }


    if((row-1)  >= 0 && row_index_moves == 0){

      if(CHECK_DIN_RAB_SQUARE_SAFETY(CHESS_RAB_BOARD, row-1, column, (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) ? ('W') : ('B'), 0) == true){

          Vector2 v = {CHESS_RAB_BOARD[i][j].pos.x, CHESS_RAB_BOARD[i][j].pos.y - SQUARE_HEIGHT_AND_WIDTH};
          Vector2 v2 = {CHESS_RAB_BOARD[i][j].pos.x + SQUARE_HEIGHT_AND_WIDTH, CHESS_RAB_BOARD[i][j].pos.y};
          Vector2 RAB_MIDDLE_POINT = {(v.x + v2.x) / 2, (v.y + v2.y)/2};


          if((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0 && ((CHESS_RAB_BOARD[row-1][column].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row-1][column].piece_rab_name, "w_", 2) == 0) : (false)))
             || (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && ((CHESS_RAB_BOARD[row-1][column].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row-1][column].piece_rab_name, "b_", 2) == 0) : (false))) {


          }

          else if((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0 && ((CHESS_RAB_BOARD[row-1][column].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row-1][column].piece_rab_name, "b_", 2) == 0) : (false))) 
              || (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && ((CHESS_RAB_BOARD[row-1][column].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row-1][column].piece_rab_name, "w_", 2) == 0) : (false))) {
              if(mode == 0)
                DrawRing(RAB_MIDDLE_POINT, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));
              possible_rab_moves++;

              piece->POSSIBLE_RAB_MOVES[piece->table_index] = v;
              piece->table_index++;


          }
          
          else {

              if(mode == 0)
                DrawCircle(RAB_MIDDLE_POINT.x, RAB_MIDDLE_POINT.y, 9.2, RED);

              piece->POSSIBLE_RAB_MOVES[piece->table_index] = v;
              piece->table_index++;
              possible_rab_moves++;
          }

      }  
    }


    if((row-1) >= 0 && (column-1) >= 0){

      if(CHECK_DIN_RAB_SQUARE_SAFETY(CHESS_RAB_BOARD, row-1, column-1, (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) ? ('W') : ('B'), 0) == true){

          Vector2 v = {CHESS_RAB_BOARD[i][j].pos.x - SQUARE_HEIGHT_AND_WIDTH, CHESS_RAB_BOARD[i][j].pos.y - SQUARE_HEIGHT_AND_WIDTH};
          Vector2 v2 = {CHESS_RAB_BOARD[i][j].pos.x, CHESS_RAB_BOARD[i][j].pos.y};
          Vector2 RAB_MIDDLE_POINT = {(v.x + v2.x) / 2, (v.y + v2.y)/2};

          if((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0 && ((CHESS_RAB_BOARD[row-1][column-1].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name, "w_", 2) == 0) : (false))) 
              || (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && ((CHESS_RAB_BOARD[row-1][column-1].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name, "b_", 2) == 0) : (false))) {

          }


          else if((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0 && ((CHESS_RAB_BOARD[row-1][column-1].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name, "b_", 2) == 0) : (false))) ||
              (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && ((CHESS_RAB_BOARD[row-1][column-1].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name, "w_", 2) == 0) : (false))) {

              if(mode == 0)
                DrawRing(RAB_MIDDLE_POINT, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));

              piece->POSSIBLE_RAB_MOVES[piece->table_index] = v;
              piece->table_index++;

              possible_rab_moves++;

          }
          
          else {
              if(mode == 0)
                DrawCircle(RAB_MIDDLE_POINT.x, RAB_MIDDLE_POINT.y, 9.2, RED);

              piece->POSSIBLE_RAB_MOVES[piece->table_index] = v;
              piece->table_index++;

              possible_rab_moves++;
          }

      }  
    }

    if((CHESS_RAB_BOARD[i][j+1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i][j+1].piece_rab_name) == 0) && (CHESS_RAB_BOARD[i][j+2].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i][j+2].piece_rab_name) == 0)) {

          char SIDE = (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w", 1) == 0) ? ('W') : ('B');

          if(CHECK_DIN_RAB_SQUARE_SAFETY(CHESS_RAB_BOARD, i, j, SIDE, 0) == true){
              if(CHECK_DIN_RAB_SQUARE_SAFETY(CHESS_RAB_BOARD, i, j+1, SIDE, 0) == true && CHECK_DIN_RAB_SQUARE_SAFETY(CHESS_RAB_BOARD, i, j+2, SIDE, 0) == true && CHESS_RAB_BOARD[i][j].moved == 0 && CHESS_RAB_BOARD[i][j+3].moved == 0){
                  Vector2 v = {CHESS_RAB_BOARD[i][j].pos.x + (2*SQUARE_HEIGHT_AND_WIDTH), CHESS_RAB_BOARD[i][j].pos.y};
                  Vector2 v2 = {v.x + SQUARE_HEIGHT_AND_WIDTH, CHESS_RAB_BOARD[i][j].pos.y + SQUARE_HEIGHT_AND_WIDTH};
                  Vector2 RAB_MIDDLE_POINT = {(v.x + v2.x) / 2, (v.y + v2.y) / 2};

                  if(mode == 0)
                    DrawCircle(RAB_MIDDLE_POINT.x, RAB_MIDDLE_POINT.y, 9.2, RED);

                  piece->POSSIBLE_RAB_MOVES[piece->table_index] = v;
                  piece->table_index++;
                  possible_rab_moves++;
              }
          }

    }

    if((CHESS_RAB_BOARD[i][j-1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i][j-1].piece_rab_name) == 0) && (CHESS_RAB_BOARD[i][j-2].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i][j-2].piece_rab_name) == 0)) {

          char SIDE = (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w", 1) == 0) ? ('W') : ('B');
          if(CHECK_DIN_RAB_SQUARE_SAFETY(CHESS_RAB_BOARD, i, j, SIDE, 0) == true){
              if(CHECK_DIN_RAB_SQUARE_SAFETY(CHESS_RAB_BOARD, i, j-1, SIDE, 0) == true && CHECK_DIN_RAB_SQUARE_SAFETY(CHESS_RAB_BOARD, i, j-2, SIDE, 0) == true && CHESS_RAB_BOARD[i][j].moved == 0 && CHESS_RAB_BOARD[i][j-3].moved == 0){

                  Vector2 v = {CHESS_RAB_BOARD[i][j].pos.x - (2*SQUARE_HEIGHT_AND_WIDTH), CHESS_RAB_BOARD[i][j].pos.y};
                  Vector2 v2 = {v.x + SQUARE_HEIGHT_AND_WIDTH, CHESS_RAB_BOARD[i][j].pos.y + SQUARE_HEIGHT_AND_WIDTH};
                  Vector2 RAB_MIDDLE_POINT = {(v.x + v2.x) / 2, (v.y + v2.y) / 2};

                  if(mode == 0)
                    DrawCircle(RAB_MIDDLE_POINT.x, RAB_MIDDLE_POINT.y, 9.2, RED);

                  piece->POSSIBLE_RAB_MOVES[piece->table_index] = v;
                  piece->table_index++;
                  possible_rab_moves++;
              }
          }
    }
    //
    // if((CHESS_RAB_BOARD[i][j+1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i][j+1].piece_rab_name) == 0) && (CHESS_RAB_BOARD[i][j+2].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i][j+2].piece_rab_name) == 0)) {
    //
    //       char SIDE = (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w", 1) == 0) ? ('W') : ('B');
    //       if(CHECK_DIN_RAB_SQUARE_SAFETY(CHESS_RAB_BOARD, i, j, SIDE, 0) == true){
    //           if(CHECK_DIN_RAB_SQUARE_SAFETY(CHESS_RAB_BOARD, i, j-1, SIDE, 0) == true && CHECK_DIN_RAB_SQUARE_SAFETY(CHESS_RAB_BOARD, i, j-2, SIDE, 0) == true && CHESS_RAB_BOARD[i][j].moved == 0 && CHESS_RAB_BOARD[i][j-3].moved == 0){
    //
    //               Vector2 v = {CHESS_RAB_BOARD[i][j].pos.x - (2*SQUARE_HEIGHT_AND_WIDTH), CHESS_RAB_BOARD[i][j].pos.y};
    //               Vector2 v2 = {v.x + SQUARE_HEIGHT_AND_WIDTH, CHESS_RAB_BOARD[i][j].pos.y + SQUARE_HEIGHT_AND_WIDTH};
    //               Vector2 RAB_MIDDLE_POINT = {(v.x + v2.x) / 2, (v.y + v2.y) / 2};
    //
    //               if(mode == 0)
    //                 DrawCircle(RAB_MIDDLE_POINT.x, RAB_MIDDLE_POINT.y, 9.2, RED);
    //
    //               piece->POSSIBLE_RAB_MOVES[piece->table_index] = v;
    //               piece->table_index++;
    //               possible_rab_moves++;
    //           }
    //       }
    // }



    

    if(mode == 1) return possible_rab_moves;


} 



void DRAW_RAB_BLACK_PAWN_MOVES(piece CHESS_RAB_BOARD[rows][rows], piece *piece, int i, int j, int mode) {

      if (
          piece->pos.y == 798 && 
          (CHESS_RAB_BOARD[i-1][j].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i-1][j].piece_rab_name) == 0) &&
          (CHESS_RAB_BOARD[i-2][j].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i-2][j].piece_rab_name) == 0) &&

          // (
          //   (j != 7) ? (CHESS_RAB_BOARD[i-1][j+1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i-1][j+1].piece_rab_name) == 0) : (true)
          // ) && 
          // (
          //   (j != 0) ? (CHESS_RAB_BOARD[i-1][j-1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i-1][j-1].piece_rab_name) == 0) : (true)
          // )




          // LENA NOTE ARJA3 LIL WA7DA ELI FI WHITE_PAWN_MOVES FIL FIRST MOVE TAW TAL9A : 
          // 3MALNA CHECK 3ALA PIECE LENGTH BUT HERE NO, AND I THINK CAUSE WE ALREADY DID IT IN THE FIRST ? ()
          // BUT KEN MA5EDMETCH LENA FIL FUTURE CHOUF KIFECH TZID LENGTH CONDITION KIMA L WHITE_PAWN 
          // AND IF U ARE ASKING 3LECH L 8ADI != NULL WLENA != 0 I REALLY DON'T KNOW 
          // JUST B9IT NJAREB LENA HATA 5ATFET FOLLOWING THE LOGS WIL ERRORS IDKKK 
          // I CAN MAKE IT MORE PROFESSIONAL BUT TAW MANHIBICHHH
          (
              ((j > 0) ? (strlen(CHESS_RAB_BOARD[i-1][j-1].piece_rab_name) != 0) : (false)) ? (strncmp(CHESS_RAB_BOARD[i-1][j-1].piece_rab_name, "b_", 2) == 0) : (true)
          ) && 
          (
              ((j < 7) ? (strlen(CHESS_RAB_BOARD[i-1][j+1].piece_rab_name) != 0) : (false)) ? (strncmp(CHESS_RAB_BOARD[i-1][j+1].piece_rab_name, "b_", 2) == 0) : (true)
          ) 
          ) {

          piece->table_index = 0;
          Vector2 p1 = {piece->pos.x, piece->pos.y - SQUARE_HEIGHT_AND_WIDTH};
          Vector2 p2 = {piece->pos.x + SQUARE_HEIGHT_AND_WIDTH, piece->pos.y};
          Vector2 RAB_MIDDLE_POINT_1 = {(p1.x + p2.x) / 2, (p1.y + p2.y)/2};

          Vector2 p3 = {p1.x, p1.y - SQUARE_HEIGHT_AND_WIDTH};
          Vector2 p4 = {p2.x, p2.y - SQUARE_HEIGHT_AND_WIDTH};
          Vector2 RAB_MIDDLE_POINT_2 = {(p3.x + p4.x)/2, (p3.y + p4.y)/2};

          if(mode == 0) {
            DrawCircle(RAB_MIDDLE_POINT_1.x, RAB_MIDDLE_POINT_1.y, 9.2, RED);
            DrawCircle(RAB_MIDDLE_POINT_2.x, RAB_MIDDLE_POINT_2.y, 9.2, RED);
          }

          piece->POSSIBLE_RAB_MOVES[0] = p1;
          piece->POSSIBLE_RAB_MOVES[1] = p3;
          piece->table_index = 2;

      }



      else if( 
          (CHESS_RAB_BOARD[i-1][j].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i-1][j].piece_rab_name) == 0 || i == 3) && 

          (
           (j > 0) ?
            (CHESS_RAB_BOARD[i-1][j-1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i-1][j-1].piece_rab_name) == 0 || strncmp(CHESS_RAB_BOARD[i-1][j-1].piece_rab_name, "b_", 2) == 0) : (true)
          ) && 

          (
          (j < 7) ? 
           (CHESS_RAB_BOARD[i-1][j+1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i-1][j+1].piece_rab_name) == 0 || strncmp(CHESS_RAB_BOARD[i-1][j+1].piece_rab_name, "b_", 2) == 0 ) : (true)
          ) 
      ){
        Vector2 p3;
        Vector2 p4;

        piece->table_index = 0;
        if(CHESS_RAB_BOARD[i-1][j].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i-1][j].piece_rab_name) == 0) {
              Vector2 p1 = {piece->pos.x, piece->pos.y - SQUARE_HEIGHT_AND_WIDTH };
              Vector2 p2 = {piece->pos.x + SQUARE_HEIGHT_AND_WIDTH, piece->pos.y};
              Vector2 RAB_MIDDLE_POINT_1 = {(p1.x + p2.x) / 2, (p1.y + p2.y)/2};

              if(mode == 0)
                DrawCircle(RAB_MIDDLE_POINT_1.x, RAB_MIDDLE_POINT_1.y, 9.2, RED);

              piece->POSSIBLE_RAB_MOVES[piece->table_index] = p1;
              piece->table_index++;
        }
        


        if(i == 3) {
                       
            if((CHESS_RAB_BOARD[i-1][j+1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i-1][j+1].piece_rab_name) == 0) && (CHESS_RAB_BOARD[i-1][j+1].din_rab_en_passant_rab_counter == 2) && (strncmp(CHESS_RAB_BOARD[i][j+1].piece_rab_name, "w_p", 3) == 0) ){

                p3.x = piece->pos.x + SQUARE_HEIGHT_AND_WIDTH;
                p3.y = piece->pos.y - SQUARE_HEIGHT_AND_WIDTH;
                p4.x = piece->pos.x + (SQUARE_HEIGHT_AND_WIDTH*2) ;
                p4.y = piece->pos.y;
                Vector2 RAB_MIDDLE_POINT_2 = {(p3.x + p4.x)/2, (p3.y + p4.y)/2};
                if(mode == 0)
                  DrawCircle(RAB_MIDDLE_POINT_2.x, RAB_MIDDLE_POINT_2.y, 9.2, RED);
                piece->POSSIBLE_RAB_MOVES[piece->table_index] = p3;
                if(CHESS_RAB_BOARD[i][j].table_index < 27) CHESS_RAB_BOARD[i][j].table_index++;

            }else if((CHESS_RAB_BOARD[i-1][j-1].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i-1][j-1].piece_rab_name) == 0) && (CHESS_RAB_BOARD[i-1][j-1].din_rab_en_passant_rab_counter == 2) && (strncmp(CHESS_RAB_BOARD[i][j-1].piece_rab_name, "w_p", 3) == 0)) {
                p3.x = piece->pos.x - SQUARE_HEIGHT_AND_WIDTH;
                p3.y = piece->pos.y - SQUARE_HEIGHT_AND_WIDTH;
                p4.x = piece->pos.x;
                p4.y = piece->pos.y;
                Vector2 RAB_MIDDLE_POINT_2 = {(p3.x + p4.x)/2, (p3.y + p4.y)/2};

                if(mode == 0)
                  DrawCircle(RAB_MIDDLE_POINT_2.x, RAB_MIDDLE_POINT_2.y, 9.2, RED);

                piece->POSSIBLE_RAB_MOVES[piece->table_index] = p3;
                if(CHESS_RAB_BOARD[i][j].table_index < 27) CHESS_RAB_BOARD[i][j].table_index++;
            }
        }






      }



      // LEHNEEE DIN RAB L MOVE WA9ET MAYTHALI 3ANDOU DIN RAB TWO WHITE PIECES IN THE BOTH SIDES .
      else if(
            (j < 7) && (j > 0) &&
            (
             (CHESS_RAB_BOARD[i-1][j+1].piece_rab_name != NULL && strlen(CHESS_RAB_BOARD[i-1][j+1].piece_rab_name) != 0) ? 
              (strncmp(CHESS_RAB_BOARD[i-1][j+1].piece_rab_name, "w_", 2) == 0) : (false)
            )
            &&
            (CHESS_RAB_BOARD[i-1][j-1].piece_rab_name != NULL && strlen(CHESS_RAB_BOARD[i-1][j-1].piece_rab_name) != 0) ? 
              (strncmp(CHESS_RAB_BOARD[i-1][j-1].piece_rab_name, "w_", 2) == 0) : (false)
            ) 
          {
          
          
          piece->table_index = 0;

          if(CHESS_RAB_BOARD[i-1][j].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i-1][j].piece_rab_name) == 0) {
              Vector2 p1 = {piece->pos.x, piece->pos.y - SQUARE_HEIGHT_AND_WIDTH};
              Vector2 p2 = {piece->pos.x + SQUARE_HEIGHT_AND_WIDTH, piece->pos.y};
              Vector2 RAB_MIDDLE_POINT_1 = {(p1.x + p2.x) / 2, (p1.y + p2.y)/2};

              if(mode == 0)
                DrawCircle(RAB_MIDDLE_POINT_1.x, RAB_MIDDLE_POINT_1.y, 9.2, RED);

              piece->POSSIBLE_RAB_MOVES[0] = p1;
              piece->table_index ++;
          }

          
          

          if(strncmp(CHESS_RAB_BOARD[i-1][j+1].piece_rab_name, "w_", 2) == 0 && strncmp(CHESS_RAB_BOARD[i-1][j-1].piece_rab_name, "w_", 2) == 0) {
              // LENAA DIN RAB L MIDDLE POINT LOULA ELI FI J+1
              Vector2 p4 = {piece->pos.x + SQUARE_HEIGHT_AND_WIDTH, piece->pos.y - SQUARE_HEIGHT_AND_WIDTH};
              Vector2 p5 = {piece->pos.x + (SQUARE_HEIGHT_AND_WIDTH * 2), piece->pos.y};
              Vector2 RAB_MIDDLE_POINT_2 = {(p4.x + p5.x)/2, (p4.y + p5.y)/2};

              if(mode == 0)
                DrawRing(RAB_MIDDLE_POINT_2, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));



              // LENAA DIN RABB L MIDDLE POINT THENIYAA ELI FI J-1
              Vector2 p6 = {piece->pos.x - SQUARE_HEIGHT_AND_WIDTH, piece->pos.y - SQUARE_HEIGHT_AND_WIDTH};
              Vector2 p7 = {piece->pos.x , piece->pos.y};
              Vector2 RAB_MIDDLE_POINT_3 = {(p6.x + p7.x)/2, (p6.y + p7.y)/2};

              if(mode == 0)
                DrawRing(RAB_MIDDLE_POINT_3, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));

              if(piece->table_index != 0) {

                piece->POSSIBLE_RAB_MOVES[1] = p4;
                piece->POSSIBLE_RAB_MOVES[2] = p6;

              }else if(piece->table_index == 0) {
                piece->POSSIBLE_RAB_MOVES[0] = p4;
                piece->POSSIBLE_RAB_MOVES[1] = p6;
              }

              piece->table_index++;
              piece->table_index++;
          }

          if(CHESS_RAB_BOARD[i][j].pos.y == 798) {
              if(CHESS_RAB_BOARD[i-2][j].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i-2][j].piece_rab_name) == 0) {
                  Vector2 p6 = {piece->pos.x, piece->pos.y - (SQUARE_HEIGHT_AND_WIDTH * 2)};
                  Vector2 p7 = {piece->pos.x + SQUARE_HEIGHT_AND_WIDTH, piece->pos.y - SQUARE_HEIGHT_AND_WIDTH};

                  Vector2 RAB_MIDDLE_POINT_4 = {(p6.x + p7.x) / 2, (p6.y + p7.y)/2};
                  if(mode == 0)
                    DrawCircle(RAB_MIDDLE_POINT_4.x, RAB_MIDDLE_POINT_4.y, 9.2, RED);


                  Vector2 RAB_MIDDLE_POINT_2 = {(p6.x + p7.x)/2, (p6.y + p7.y)/2};

                  if(mode == 0)
                    DrawCircle(RAB_MIDDLE_POINT_2.x, RAB_MIDDLE_POINT_2.y, 9.2, RED);

                  if(piece->table_index >= 2) {
                      if(piece->table_index == 2) {
                          piece->POSSIBLE_RAB_MOVES[2] = p6;
                      }else {
                          piece->POSSIBLE_RAB_MOVES[3] = p6;
                      }
                  }
                  piece->table_index++;
              } }
      }


      // HEREEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEE ISSSSSSSSSSSSS THE NEXTTTTTTTT STEPPPPPPPPPP : 
      // RAB L EATING LOGIC 
      // LEHNEEE WA9ETTT MAYTHALI 9ODEMHAA HATA 9ET3AAA BUT BIJNABHA J+1 FAMAA 9ET3AAA
      else if(
          (
            (j < 7) ? (
              (CHESS_RAB_BOARD[i-1][j+1].piece_rab_name != NULL && strlen(CHESS_RAB_BOARD[i-1][j+1].piece_rab_name) != 0) ?
                (strncmp(CHESS_RAB_BOARD[i-1][j+1].piece_rab_name, "w_", 2) == 0) : (false)
            ) : (false)
          ) 
      ) {

          piece->table_index = 0;

          if(CHESS_RAB_BOARD[i-1][j].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i-1][j].piece_rab_name) == 0) {
              Vector2 p1 = {piece->pos.x, piece->pos.y - SQUARE_HEIGHT_AND_WIDTH};
              Vector2 p2 = {piece->pos.x + SQUARE_HEIGHT_AND_WIDTH, piece->pos.y};
              Vector2 RAB_MIDDLE_POINT_1 = {(p1.x + p2.x) / 2, (p1.y + p2.y)/2};

              if(mode == 0)
                 DrawCircle(RAB_MIDDLE_POINT_1.x, RAB_MIDDLE_POINT_1.y, 9.2, RED);
              
              piece->POSSIBLE_RAB_MOVES[0] = p1;
              piece->table_index++;
          }
          


          Vector2 p4 = {piece->pos.x + SQUARE_HEIGHT_AND_WIDTH, piece->pos.y - SQUARE_HEIGHT_AND_WIDTH};
          Vector2 p5 = {piece->pos.x + (2*SQUARE_HEIGHT_AND_WIDTH) , piece->pos.y};
          Vector2 RAB_MIDDLE_POINT_2 = {(p4.x + p5.x)/2, (p4.y + p5.y)/2};

          if(mode == 0)
            DrawRing(RAB_MIDDLE_POINT_2, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));

          if(piece->table_index != 0) {
            piece->POSSIBLE_RAB_MOVES[1] = p4;
          }else if(piece->table_index == 0) {
              piece->POSSIBLE_RAB_MOVES[0] = p4;
          }

          piece->table_index++;

          if(piece->pos.y == 798) {
                 Vector2 p6 = {piece->pos.x, piece->pos.y - (2*SQUARE_HEIGHT_AND_WIDTH)};
                 Vector2 p7 = {piece->pos.x + SQUARE_HEIGHT_AND_WIDTH , piece->pos.y - SQUARE_HEIGHT_AND_WIDTH};

                 Vector2 RAB_MIDDLE_POINT_3 = {(p6.x + p7.x) / 2, (p6.y + p7.y)/2};

                 if(mode == 0)
                  DrawCircle(RAB_MIDDLE_POINT_3.x, RAB_MIDDLE_POINT_3.y, 9.2, RED);

                 if(piece->table_index == 2) {
                    piece->POSSIBLE_RAB_MOVES[2] = p6;
                 }else if(piece->table_index == 1) {
                    piece->POSSIBLE_RAB_MOVES[1] = p6;
                 }
                 piece->table_index++;
          }
           
            

 
          
      }


      // RAB L EATING LOGICCC
      // LEHNEEEE KI THALI 9ODEMHAA HATA 9ET3AA BUT BIJNABHA J-1 FAMA WAHDA TNAJEM TEKELHAAA
      else if(
            (
              (j>0) ?  (
                (
                 (CHESS_RAB_BOARD[i-1][j-1].piece_rab_name != NULL && strlen(CHESS_RAB_BOARD[i-1][j-1].piece_rab_name) != 0) ? 
                    (strncmp(CHESS_RAB_BOARD[i-1][j-1].piece_rab_name, "w_", 2) == 0) : (false)
                )
                ) : (false)
            )
          ) {

             piece->table_index = 0;

             if(CHESS_RAB_BOARD[i-1][j].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[i-1][j].piece_rab_name) == 0) {
                 Vector2 p1 = {piece->pos.x, piece->pos.y - SQUARE_HEIGHT_AND_WIDTH};
                 Vector2 p2 = {piece->pos.x + SQUARE_HEIGHT_AND_WIDTH, piece->pos.y};
                 Vector2 RAB_MIDDLE_POINT_1 = {(p1.x + p2.x) / 2, (p1.y + p2.y)/2};

                 if(mode == 0)
                   DrawCircle(RAB_MIDDLE_POINT_1.x, RAB_MIDDLE_POINT_1.y, 9.2, RED);

                 piece->POSSIBLE_RAB_MOVES[0] = p1;
                 piece->table_index++;
             }
                     


            Vector2 p4 = {piece->pos.x - SQUARE_HEIGHT_AND_WIDTH, piece->pos.y - SQUARE_HEIGHT_AND_WIDTH};
            Vector2 p5 = {piece->pos.x , piece->pos.y};
            Vector2 RAB_MIDDLE_POINT_2 = {(p4.x + p5.x)/2, (p4.y + p5.y)/2};

            if(mode == 0)
              DrawRing(RAB_MIDDLE_POINT_2, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));

            if(piece->table_index != 0)
              piece->POSSIBLE_RAB_MOVES[1] = p4;
            else if(piece->table_index == 0) 
              piece->POSSIBLE_RAB_MOVES[0] = p4;

            piece->table_index++;

            if(piece->pos.y == 798) {
                 Vector2 p6 = {piece->pos.x, piece->pos.y - (2*SQUARE_HEIGHT_AND_WIDTH)};
                 Vector2 p7 = {piece->pos.x + SQUARE_HEIGHT_AND_WIDTH , piece->pos.y - SQUARE_HEIGHT_AND_WIDTH};

                 Vector2 RAB_MIDDLE_POINT_3 = {(p6.x + p7.x) / 2, (p6.y + p7.y)/2};

                 if(mode == 0)
                   DrawCircle(RAB_MIDDLE_POINT_3.x, RAB_MIDDLE_POINT_3.y, 9.2, RED);

                 if(piece->table_index == 2) {
                    piece->POSSIBLE_RAB_MOVES[2] = p6;
                 }else if(piece->table_index == 1) {
                    piece->POSSIBLE_RAB_MOVES[1] = p6;
                 }
                 piece->table_index++;
            }
            
          }





      else {
        return;
      } 
        // printf("----------------------------------------------------------\n");
        // printf("THIS IS THE PIECE NAME : %s\n", CHESS_RAB_BOARD[i][j].piece_rab_name);
        // printf("THIS IS THE FUCKING X POS : %.2f\n", CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[0].x);
        // printf("THIS IS THE FUCKING Y POS : %.2f\n", CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[0].y);
        // printf("THIS IS THE FUCKING X POS : %.2f\n", CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[1].x);
        // printf("THIS IS THE FUCKING X POS : %.2f\n", CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[1].y);
        // printf("----------------------------------------------------------\n");
        //


}   





void CHECK_RAB_COLLISION(Sound piece_sound, piece CHESS_RAB_BOARD[rows][columns]) {
           for(int i = 0; i < rows; i++) {
                for(int j = 0; j < rows; j++) {
                        Rectangle p = {(float)CHESS_RAB_BOARD[i][j].pos.x, (float)CHESS_RAB_BOARD[i][j].pos.y, SQUARE_HEIGHT_AND_WIDTH, SQUARE_HEIGHT_AND_WIDTH};
                        // LENAA 9BAL NA3MLOU CHECK COLLISION NA3MEL VERIFICATION KAWNOU L PIECE MAHICH NULL OR JUST EMPTY SQUARE .
                    if(((CHESS_RAB_BOARD[i][j].piece_rab_name != NULL) ? (strlen(CHESS_RAB_BOARD[i][j].piece_rab_name) != 0 && (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0 || strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0)) : (false) ) ? (CheckCollisionPointRec(GetMousePosition(), p)) : (false)) {

                       SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
                       CHESS_RAB_BOARD[i][j].stat = true;
                        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                           
                           if(CHESS_RAB_BOARD[i][j].piece_rab_name != NULL){
                              if(strlen(CHESS_RAB_BOARD[i][j].piece_rab_name) != 0){
                                if(strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0 || strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0)  {
                                  DRAWING_RAB_ZOKOM_STAT(i, j, CHESS_RAB_BOARD, &CHESS_RAB_BOARD[i][j]);
                                  PlaySound(piece_sound);  
                                }
                              }
                           }
                       }

                    }else if(((CHESS_RAB_BOARD[i][j].piece_rab_name != NULL) ? (strlen(CHESS_RAB_BOARD[i][j].piece_rab_name) != 0 && (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0 || strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0)) : (false)) ? (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) : (false)) {
                        for(int i = 0; i < rows; i++) {
                            for(int j = 0; j < rows; j++) {
                                if(CHESS_RAB_BOARD[i][j].CLICKED_RAB_STAT_2 && CHESS_RAB_BOARD[i][j].CLICKED_RAB_STAT_1) {

                                  if(strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0 || strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name ,"b_", 2) == 0) {
                                  Rectangle r3;
                                  r3.x = -1;
                                  r3.y = -1;
                                  Rectangle r4;
                                  r4.x = -1;
                                  r4.y = -1;


                                Rectangle r = {(CHESS_RAB_BOARD[i][j].table_index > 0) ? ((float)CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[CHESS_RAB_BOARD[i][j].table_index-1].x) : (-1),
               (CHESS_RAB_BOARD[i][j].table_index > 0) ? ((float)CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[CHESS_RAB_BOARD[i][j].table_index-1].y) : (-1),
               SQUARE_HEIGHT_AND_WIDTH, SQUARE_HEIGHT_AND_WIDTH};

                                Rectangle r2 = {(CHESS_RAB_BOARD[i][j].table_index >= 2) ? ((float)CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[CHESS_RAB_BOARD[i][j].table_index-2].x) : (-1),
                (CHESS_RAB_BOARD[i][j].table_index >= 2) ? ((float)CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[CHESS_RAB_BOARD[i][j].table_index-2].y) : (-1),
                SQUARE_HEIGHT_AND_WIDTH, SQUARE_HEIGHT_AND_WIDTH};


                                  if(CHESS_RAB_BOARD[i][j].table_index >= 3) {
                                    r3.x = (float)CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[CHESS_RAB_BOARD[i][j].table_index-3].x;
                                    r3.y = (float)CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[CHESS_RAB_BOARD[i][j].table_index-3].y;
                                    r3.height = r3.width = SQUARE_HEIGHT_AND_WIDTH;
                                  }

                                  if(CHESS_RAB_BOARD[i][j].table_index >= 4) {
                                    r4.x = (float)CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[CHESS_RAB_BOARD[i][j].table_index-4].x;
                                    r4.y = (float)CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[CHESS_RAB_BOARD[i][j].table_index-4].y;
                                    r4.height = r4.width = SQUARE_HEIGHT_AND_WIDTH;
                                  }


                                  if(r.x != -1 && CheckCollisionPointRec(GetMousePosition(), r) ) {
                                      int x = r.y / SQUARE_HEIGHT_AND_WIDTH;
                                      int y = r.x / SQUARE_HEIGHT_AND_WIDTH;

                                      
                                      if((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_p",3) == 0 && (role == 0)) || (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_p", 3) == 0 && role == 1)) { 

                                        CHESS_RAB_BOARD[x][y].piece_rab_name = CHESS_RAB_BOARD[i][j].piece_rab_name;
                                        CHESS_RAB_BOARD[x][y].pos.x = y*SQUARE_HEIGHT_AND_WIDTH;
                                        CHESS_RAB_BOARD[x][y].pos.y = x*SQUARE_HEIGHT_AND_WIDTH;
                                        (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_p", 3) == 0) ? (role = 1) : (role = 0);
                                        CHESS_RAB_BOARD[i][j].piece_rab_name = "";

                                      }


                                  }else if(r2.x != -1 && CheckCollisionPointRec(GetMousePosition(), r2)) {

                                      int x = r2.y / SQUARE_HEIGHT_AND_WIDTH;
                                      int y = r2.x /SQUARE_HEIGHT_AND_WIDTH;

                                      if((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_p",3) == 0 && role == 0) || (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_p", 3) == 0 && role == 1)) { 
                                        int DIN_RAB_EAT_OR_NO = 0;
                                        if(CHESS_RAB_BOARD[x][y].din_rab_en_passant_rab_counter == 2)
                                          DIN_RAB_EAT_OR_NO = 1;
                                        
                                        CHESS_RAB_BOARD[x][y].din_rab_en_passant = 0;
                                        CHESS_RAB_BOARD[x][y].piece_rab_name = CHESS_RAB_BOARD[i][j].piece_rab_name;
                                        CHESS_RAB_BOARD[x][y].pos.x = y*SQUARE_HEIGHT_AND_WIDTH;
                                        CHESS_RAB_BOARD[x][y].pos.y = x*SQUARE_HEIGHT_AND_WIDTH;
                                        (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_p", 3) == 0) ? (role = 1) : (role = 0);
                                        CHESS_RAB_BOARD[i][j].piece_rab_name = "";
                                        if(DIN_RAB_EAT_OR_NO) {
                                          if (strncmp(CHESS_RAB_BOARD[x][y].piece_rab_name, "w_p", 3) == 0) 
                                             CHESS_RAB_BOARD[x-1][y].piece_rab_name = "";
                                          else if(strncmp(CHESS_RAB_BOARD[x][y].piece_rab_name, "b_p", 3) == 0) 
                                              CHESS_RAB_BOARD[x+1][y].piece_rab_name = "";
                                        }
                                        
                                      }

                                  }else if(r3.x != -1 && r3.y != -1) {
                                      if(CheckCollisionPointRec(GetMousePosition(), r3)) {
                                          int x = r3.y / SQUARE_HEIGHT_AND_WIDTH;
                                          int y = r3.x / SQUARE_HEIGHT_AND_WIDTH;

                                          if((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_p", 3) == 0 && role == 0) || (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_p", 3) == 0 && role == 1)) {
                                              
                                            CHESS_RAB_BOARD[x][y].piece_rab_name = CHESS_RAB_BOARD[i][j].piece_rab_name;
                                            CHESS_RAB_BOARD[x][y].pos.x = y*SQUARE_HEIGHT_AND_WIDTH;
                                            CHESS_RAB_BOARD[x][y].pos.y = x*SQUARE_HEIGHT_AND_WIDTH;
                                            (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_p", 3) == 0) ? (role = 1) : (role = 0);
                                            CHESS_RAB_BOARD[i][j].piece_rab_name = "";
                                          }
                                      }
                                  }
                                  if(r4.x != -1 && r4.y != -1) {
                                      if(CheckCollisionPointRec(GetMousePosition(), r4)) {
                                          int x = r4.y / SQUARE_HEIGHT_AND_WIDTH;
                                          int y = r4.x / SQUARE_HEIGHT_AND_WIDTH;
                                          if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_p", 3) == 0) && role == 0) || (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_p", 3) == 0 && role == 1)) {
                                              CHESS_RAB_BOARD[x][y].piece_rab_name = CHESS_RAB_BOARD[i][j].piece_rab_name;
                                              CHESS_RAB_BOARD[x][y].pos.x = y*SQUARE_HEIGHT_AND_WIDTH;
                                              CHESS_RAB_BOARD[x][y].pos.y = x*SQUARE_HEIGHT_AND_WIDTH;
                                              (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_p", 3) == 0) ? (role = 1) : (role = 0);
                                              CHESS_RAB_BOARD[i][j].piece_rab_name = "";
                                          } 
                                      }
                                  }
                                }

                                if(strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_k_", 4) == 0 || strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_k_", 4) == 0) {
                                    for(int d = 1 ;d <= CHESS_RAB_BOARD[i][j].table_index; d++) {
                                        Rectangle rec = {(float)CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[CHESS_RAB_BOARD[i][j].table_index-d].x, (float)CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[CHESS_RAB_BOARD[i][j].table_index-d].y, SQUARE_HEIGHT_AND_WIDTH, SQUARE_HEIGHT_AND_WIDTH};

                                        if(CheckCollisionPointRec(GetMousePosition(), rec) ) {
                                          int x = rec.y / SQUARE_HEIGHT_AND_WIDTH;
                                          int y = rec.x / SQUARE_HEIGHT_AND_WIDTH;
                                          if(((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_k_", 4) == 0 && strlen(CHESS_RAB_BOARD[i][j].piece_rab_name) == 5) && role == 0) || (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_k_", 4) == 0 && strlen(CHESS_RAB_BOARD[i][j].piece_rab_name) == 5 && role == 1) ) {
                                              CHESS_RAB_BOARD[x][y].piece_rab_name = CHESS_RAB_BOARD[i][j].piece_rab_name;
                                              CHESS_RAB_BOARD[x][y].pos.x = y*SQUARE_HEIGHT_AND_WIDTH;
                                              CHESS_RAB_BOARD[x][y].pos.y = x*SQUARE_HEIGHT_AND_WIDTH;
                                              (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_k_", 4) == 0) ? (role = 1) : (role = 0);
                                              CHESS_RAB_BOARD[i][j].piece_rab_name = "";
                                          }
                                      }
                                    }
                                }

                                if(
                                    strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_b_", 4) == 0 ||
                                    strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_b_", 4) == 0 ||
                                    strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_r_", 4) == 0 ||
                                    strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_r_", 4) == 0 ||
                                    strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_q", 3) == 0  ||
                                    strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_q", 3) == 0  ||
                                    strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_k", 3) == 0  ||
                                    strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_k", 3) == 0 
                                ) {

                                    for(int d = 1; d <= CHESS_RAB_BOARD[i][j].table_index; d++) {
                                        Rectangle rec = {(float) CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[CHESS_RAB_BOARD[i][j].table_index-d].x, (float)CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[CHESS_RAB_BOARD[i][j].table_index-d].y, SQUARE_HEIGHT_AND_WIDTH, SQUARE_HEIGHT_AND_WIDTH};

                                        if(CheckCollisionPointRec(GetMousePosition(), rec) ) {
                                          int x = rec.y / SQUARE_HEIGHT_AND_WIDTH;
                                          int y = rec.x / SQUARE_HEIGHT_AND_WIDTH;

                                          if(
                                              ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_b_", 4) == 0 || strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_r_", 4) == 0 || strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_q", 3) == 0  || strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_k", 3) == 0) && role == 0) ||
                                              ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_b_", 4) == 0 || strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_r_", 4) == 0 || strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_q", 3) == 0 || strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_k", 3) == 0)  && role == 1)) {

                                              
                                              if((((y-j) == 2) || (j-y) == 2) && ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_k", 3) == 0 && strlen(CHESS_RAB_BOARD[i][j].piece_rab_name) == 3) || ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_k", 3) == 0) && strlen(CHESS_RAB_BOARD[i][j].piece_rab_name) == 3))) {
                                                  int x1 = x;
                                                  int y2 = y;
                                                  CHESS_RAB_BOARD[x][y].piece_rab_name = CHESS_RAB_BOARD[i][j].piece_rab_name;
                                                  CHESS_RAB_BOARD[x][y].pos.x = y2*SQUARE_HEIGHT_AND_WIDTH;
                                                  CHESS_RAB_BOARD[x][y].pos.y = x1*SQUARE_HEIGHT_AND_WIDTH;
                                                  CHESS_RAB_BOARD[x][y].moved = 1;

                                                  // THE ROCKKK LENAAA
                                                  if((y-j) == 2) {
                                                      CHESS_RAB_BOARD[x][y-1].piece_rab_name = CHESS_RAB_BOARD[x][y+2].piece_rab_name;
                                                      CHESS_RAB_BOARD[x][y-1].pos.x = (y-1)*SQUARE_HEIGHT_AND_WIDTH;
                                                      CHESS_RAB_BOARD[x][y-1].pos.y = x*SQUARE_HEIGHT_AND_WIDTH;
                                                      CHESS_RAB_BOARD[x][y-2].moved = 1;
                                                      CHESS_RAB_BOARD[x][y+2].piece_rab_name = "";

                                                  }else if((j-y) == 2){
                                                      // printf("THIS IS THE TARGET PIECE : %s\n", CHESS_RAB_BOARD[x][y-2].piece_rab_name);
                                                      // printf("THIS IS Y : %d and y-2 : %d and y+1 : %d\n", y, y-2, y+1);
                                                      CHESS_RAB_BOARD[x][y+1].piece_rab_name = CHESS_RAB_BOARD[x][y-1].piece_rab_name;
                                                      CHESS_RAB_BOARD[x][y+1].pos.x = (y+1)*SQUARE_HEIGHT_AND_WIDTH;
                                                      CHESS_RAB_BOARD[x][y+1].pos.y = x*SQUARE_HEIGHT_AND_WIDTH;
                                                      CHESS_RAB_BOARD[x][y+1].moved = 1;
                                                      CHESS_RAB_BOARD[x][y-1].piece_rab_name = "";
                                                  }

                                                  (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) ? (role = 1) : (role = 0);
                                                  CHESS_RAB_BOARD[i][j].piece_rab_name = "";

                                              }else {
                                                  CHESS_RAB_BOARD[x][y].piece_rab_name = CHESS_RAB_BOARD[i][j].piece_rab_name;
                                                  CHESS_RAB_BOARD[x][y].pos.x = y*SQUARE_HEIGHT_AND_WIDTH;
                                                  CHESS_RAB_BOARD[x][y].pos.y = x*SQUARE_HEIGHT_AND_WIDTH;
                                                  CHESS_RAB_BOARD[x][y].moved = 1;
                                                  (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) ? (role = 1) : (role = 0);
                                                  CHESS_RAB_BOARD[i][j].piece_rab_name = "";
                                              }
                                              
                                          }
                                        }

                                    }
                                }
                            }

                            
                           }
                        }
                    }
                    else {
                        CHESS_RAB_BOARD[i][j].stat = false;
                        bool cursor_stat = false;

                        for(int k = 0; k < 8; k++) {
                            for(int g = 0; g < 8; g++) {
                                if(CHESS_RAB_BOARD[k][g].stat) {
                                    cursor_stat = true;
                                    break;
                                }
                           }
                        }
                        if(cursor_stat == false){
                          SetMouseCursor(MOUSE_CURSOR_DEFAULT);
                        }
                    }
                }
            }
}


void RAB_DRAW_CHESS_BOARD_FROM_MATRIX(piece CHESS_RAB_BOARD[rows][rows]) {
      for(int i = 0; i < 8; i++) {
          for(int j = 0; j < 8; j++) {
              if (CHESS_RAB_BOARD[i][j].piece_rab_name == NULL || CHESS_RAB_BOARD[i][j].piece_rab_name[0] == '\0') {
                 continue; 
              }

              if(strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_p", 3) == 0) {
                      DrawTexture(WHITE_PAWN, (j*SQUARE_HEIGHT_AND_WIDTH), (i*SQUARE_HEIGHT_AND_WIDTH), WHITE);
              }else if(strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_r", 3) == 0) {
                      DrawTexture(WHITE_ROCK, (j*SQUARE_HEIGHT_AND_WIDTH), (i*SQUARE_HEIGHT_AND_WIDTH), WHITE);

              }else if(strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_b", 3) == 0) {
                      DrawTexture(WHITE_BISHOP, (j*SQUARE_HEIGHT_AND_WIDTH), (i*SQUARE_HEIGHT_AND_WIDTH), WHITE);

              }else if(strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_k_", 4) == 0) {
                      DrawTexture(WHITE_KNIGHT, (j*SQUARE_HEIGHT_AND_WIDTH), (i*SQUARE_HEIGHT_AND_WIDTH), WHITE);

              }else if(strcmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_k") == 0) {
                      DrawTexture(WHITE_KING, (j*SQUARE_HEIGHT_AND_WIDTH), (i*SQUARE_HEIGHT_AND_WIDTH), WHITE);

              }else if(strcmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_q") == 0)  {
                      DrawTexture(WHITE_QUEEN, (j*SQUARE_HEIGHT_AND_WIDTH), (i*SQUARE_HEIGHT_AND_WIDTH), WHITE);

              }else if(strcmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_k") == 0) {
                      DrawTexture(BLACK_KING, (j*SQUARE_HEIGHT_AND_WIDTH), (i*SQUARE_HEIGHT_AND_WIDTH), WHITE);

              }else if(strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_p", 3) == 0) {
                      DrawTexture(BLACK_PAWN, (j*SQUARE_HEIGHT_AND_WIDTH), (i*SQUARE_HEIGHT_AND_WIDTH), WHITE);

              }else if(strcmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_q") == 0) {
                      DrawTexture(BLACK_QUEEN, (j*SQUARE_HEIGHT_AND_WIDTH), (i*SQUARE_HEIGHT_AND_WIDTH), WHITE);

              }else if(strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_b", 3) == 0) {
                      DrawTexture(BLACK_BISHOP, (j*SQUARE_HEIGHT_AND_WIDTH), (i*SQUARE_HEIGHT_AND_WIDTH), WHITE);

              }else if(strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_r", 3) == 0) {
                      DrawTexture(BLACK_ROCK, (j*SQUARE_HEIGHT_AND_WIDTH), (i*SQUARE_HEIGHT_AND_WIDTH), WHITE);

              }else if(strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_k_", 4) == 0) {
                      DrawTexture(BLACK_KNIGHT, (j*SQUARE_HEIGHT_AND_WIDTH), (i*SQUARE_HEIGHT_AND_WIDTH), WHITE);

              }
          }
      }
}




int DIN_RAB_POSSIBLE_MOVES_CHECKER_FOR_DIN_RAB_ZOKOM_CHECKMATE(int i, int j, piece CHESS_RAB_BOARD[rows][rows]) {
    int row = i;
    int column = j;
    int counter = 0;
    
    if(CHESS_RAB_BOARD[i][j].piece_rab_name != NULL) {

      if(CHECK_DIN_RAB_SQUARE_SAFETY(CHESS_RAB_BOARD, i, j, ((strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2)) ? ('W') : ('B')), 0) == false) {
        printf("THERE IS A BIGGGGGGGGGGGGG FUCKING PROBLEMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMM\n");
        printf("HERE IS THE %s[%d][%d]\n", CHESS_RAB_BOARD[i][j].piece_rab_name, row, column);

        if((row+1) < rows && (column+1) < rows){
      
        if(CHECK_DIN_RAB_SQUARE_SAFETY(CHESS_RAB_BOARD, row+1, column+1, (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) ? ('W') : ('B'), 0) == true){
          if (
              (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0 && ((CHESS_RAB_BOARD[row+1][column+1].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name, "w_", 2) == 0) : (false)))
              || (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && ((CHESS_RAB_BOARD[row+1][column+1].piece_rab_name != NULL) ? ((strncmp(CHESS_RAB_BOARD[row+1][column+1].piece_rab_name, "b_", 2) == 0)) : (false))) {
                
              
              

          }else {
              counter++;
          }

        } 
      }



      if((row+1) < rows){

      if(CHECK_DIN_RAB_SQUARE_SAFETY(CHESS_RAB_BOARD, row+1, column, (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) ? ('W') : ('B'), 0) == true){
          if (
              (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0 && ((CHESS_RAB_BOARD[row+1][column].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row+1][column].piece_rab_name, "w_", 2) == 0) : (false)))
              || (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && ((CHESS_RAB_BOARD[row+1][column].piece_rab_name != NULL) ? ((strncmp(CHESS_RAB_BOARD[row+1][column].piece_rab_name, "b_", 2) == 0)) : (false))) {
                
              

          }else {
              counter++;
          }
      }  
    }


    if((row+1) < rows && (column-1) >= 0){

      if(CHECK_DIN_RAB_SQUARE_SAFETY(CHESS_RAB_BOARD, row+1, column-1, (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) ? ('W') : ('B'), 0) == true){
          if (
              (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0 && ((CHESS_RAB_BOARD[row+1][column-1].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name, "w_", 2) == 0) : (false)))
              || (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && ((CHESS_RAB_BOARD[row+1][column-1].piece_rab_name != NULL) ? ((strncmp(CHESS_RAB_BOARD[row+1][column-1].piece_rab_name, "b_", 2) == 0)) : (false))) {
                

          }else {
              counter++;
          }
      }  
    }


    if((column+1) < rows){

      if(CHECK_DIN_RAB_SQUARE_SAFETY(CHESS_RAB_BOARD, row, column+1, (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) ? ('W') : ('B'), 0) == true){
          if (
              (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0 && ((CHESS_RAB_BOARD[row][column+1].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row][column+1].piece_rab_name, "w_", 2) == 0) : (false)))
              || (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && ((CHESS_RAB_BOARD[row][column+1].piece_rab_name != NULL) ? ((strncmp(CHESS_RAB_BOARD[row][column+1].piece_rab_name, "b_", 2) == 0)) : (false))) {
                

          }else {
              counter++;
          }
 
      }  
    }


    if((column-1) >= 0){

      if(CHECK_DIN_RAB_SQUARE_SAFETY(CHESS_RAB_BOARD, row, column-1, (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) ? ('W') : ('B'), 0) == true){
          if (
              (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0 && ((CHESS_RAB_BOARD[row][column-1].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row][column-1].piece_rab_name, "w_", 2) == 0) : (false)))
              || (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && ((CHESS_RAB_BOARD[row][column-1].piece_rab_name != NULL) ? ((strncmp(CHESS_RAB_BOARD[row][column-1].piece_rab_name, "b_", 2) == 0)) : (false))) {
                

          }else {
              counter++;
          }
      }  
    }


    if((row-1) >= 0 && (column+1) < rows){

      if(CHECK_DIN_RAB_SQUARE_SAFETY(CHESS_RAB_BOARD, row-1, column+1, (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) ? ('W') : ('B'), 0) == true){
          if (
              (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0 && ((CHESS_RAB_BOARD[row-1][column+1].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name, "w_", 2) == 0) : (false)))
              || (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && ((CHESS_RAB_BOARD[row-1][column+1].piece_rab_name != NULL) ? ((strncmp(CHESS_RAB_BOARD[row-1][column+1].piece_rab_name, "b_", 2) == 0)) : (false))) {
                

          }else {
              counter++;
          }

      }  
    }


    if((row-1)  >= 0){

      if(CHECK_DIN_RAB_SQUARE_SAFETY(CHESS_RAB_BOARD, row-1, column, (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) ? ('W') : ('B'), 0) == true){
          if (
              (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0 && ((CHESS_RAB_BOARD[row-1][column].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row-1][column].piece_rab_name, "w_", 2) == 0) : (false)))
              || (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && ((CHESS_RAB_BOARD[row-1][column].piece_rab_name != NULL) ? ((strncmp(CHESS_RAB_BOARD[row-1][column].piece_rab_name, "b_", 2) == 0)) : (false))) {
                

          }else {
              counter++;
          }
      }  

    }


    if((row-1) >= 0 && (column-1) >= 0){

      if(CHECK_DIN_RAB_SQUARE_SAFETY(CHESS_RAB_BOARD, row-1, column-1, (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) ? ('W') : ('B'), 0) == true){
          if (
              (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0 && ((CHESS_RAB_BOARD[row-1][column-1].piece_rab_name != NULL) ? (strncmp(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name, "w_", 2) == 0) : (false)))
              || (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_", 2) == 0) && ((CHESS_RAB_BOARD[row-1][column-1].piece_rab_name != NULL) ? ((strncmp(CHESS_RAB_BOARD[row-1][column-1].piece_rab_name, "b_", 2) == 0)) : (false))) {
                

          }else {
              counter++;
          }
      }  

      }


      }

    }

    return counter;


}



bool KEEP_DIN_RAB_MOVE_OR_NO(piece CHESS_RAB_BOARD[rows][rows], int i, int j, int x, int y) {

    piece CHESS_RAB_BOARD_COPY[8][8] = {
     {},
     {},
     {},
     {},
     {},
     {},
     {},
     {},
    };

    char DIN_RAB_SIDE = (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) ? 'W' : 'B';
    memcpy(&CHESS_RAB_BOARD_COPY, CHESS_RAB_BOARD, sizeof(piece) * rows * rows);
    CHESS_RAB_BOARD_COPY[x][y].piece_rab_name = CHESS_RAB_BOARD_COPY[i][j].piece_rab_name;
    CHESS_RAB_BOARD_COPY[x][y].pos.x = y*SQUARE_HEIGHT_AND_WIDTH;
    CHESS_RAB_BOARD_COPY[x][y].pos.y = x*SQUARE_HEIGHT_AND_WIDTH;
    CHESS_RAB_BOARD_COPY[i][j].piece_rab_name = "";

    for(int line = 0; line < rows; line++) {
        for(int column = 0; column < rows; column++) {
            if(DIN_RAB_SIDE == 'W') {
                if(CHESS_RAB_BOARD_COPY[line][column].piece_rab_name == NULL) continue;
                if(strcmp(CHESS_RAB_BOARD_COPY[line][column].piece_rab_name, "w_k") == 0) {
                    if(CHECK_DIN_RAB_SQUARE_SAFETY(CHESS_RAB_BOARD_COPY, line, column, DIN_RAB_SIDE, 0) == true) {
                        return true;
                    }else {
                        return false;
                    }
                }
            }else if(DIN_RAB_SIDE == 'B') {
                if(CHESS_RAB_BOARD_COPY[line][column].piece_rab_name == NULL) continue;
                if(strcmp(CHESS_RAB_BOARD_COPY[line][column].piece_rab_name, "b_k") == 0) {
                    if(CHECK_DIN_RAB_SQUARE_SAFETY(CHESS_RAB_BOARD_COPY, line, column, DIN_RAB_SIDE, 0) == true) {
                        return true;
                    }else {
                        return false;
                    }
                }
            }

        }
    }

    return false;
}

int FILTER_ONLY_THE_LEGAL_MOVES(piece CHESS_RAB_BOARD[rows][rows], int i, int j, int mode) {
    int kept = 0;
    for(int g = 0; g < CHESS_RAB_BOARD[i][j].table_index; g++) {
        Vector2 r = CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[g];
        //
        // printf("----------------------------------------------------------\n");
        // printf("THIS IS THE PIECE NAME : %s\n", CHESS_RAB_BOARD[i][j].piece_rab_name);
        // printf("THIS IS THE FUCKING X POS : %.2f\n", CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[g].x);
        // printf("THIS IS THE FUCKING Y POS : %.2f\n", CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[g].y);
        // printf("----------------------------------------------------------\n");
        //
       
        int x = r.y / SQUARE_HEIGHT_AND_WIDTH;
        int y = r.x /SQUARE_HEIGHT_AND_WIDTH;

        // bool ok = KEEP_DIN_RAB_MOVE_OR_NO(CHESS_RAB_BOARD, i, j, x, y);
        // printf("mode=%d (%d,%d) -> (%d,%d) target=%s ok=%d\n", mode, i, j, x, y,
        // CHESS_RAB_BOARD[x][y].piece_rab_name, ok);
        //

        if(KEEP_DIN_RAB_MOVE_OR_NO(CHESS_RAB_BOARD, i, j, x, y) == true) {

                if(mode == 0)
              CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[kept] = r;


            kept++;
        }

    }

    if(mode == 0)
      CHESS_RAB_BOARD[i][j].table_index = kept;

    if(mode == 0) {
        for(int col = 0; col < CHESS_RAB_BOARD[i][j].table_index; col++) {
            Vector2 p = {CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[col].x + SQUARE_HEIGHT_AND_WIDTH, CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[col].y + SQUARE_HEIGHT_AND_WIDTH};
            Vector2 RAB_MIDDLE_POINT = {(CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[col].x + p.x) / 2, (CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[col].y + p.y)/2};
            Vector2 r = CHESS_RAB_BOARD[i][j].POSSIBLE_RAB_MOVES[col];
            int x = r.y / SQUARE_HEIGHT_AND_WIDTH;
            int y = r.x /SQUARE_HEIGHT_AND_WIDTH;

            if(CHESS_RAB_BOARD[x][y].piece_rab_name == NULL || strlen(CHESS_RAB_BOARD[x][y].piece_rab_name) == 0) {
                DrawCircle(RAB_MIDDLE_POINT.x, RAB_MIDDLE_POINT.y, 9.2, RED);
            }else {
                char RAB_SIDE = (strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_", 2) == 0) ? ('W') : ('B');
                if(((RAB_SIDE == 'W') ? (strncmp(CHESS_RAB_BOARD[x][y].piece_rab_name, "b_", 2) == 0) : (strncmp(CHESS_RAB_BOARD[x][y].piece_rab_name, "w_", 2) == 0))) {
                  DrawRing(RAB_MIDDLE_POINT, SQUARE_HEIGHT_AND_WIDTH*0.45f, SQUARE_HEIGHT_AND_WIDTH*0.50f, 0.0f, 360.0f, 134, Fade(RED, 0.29f));
                }
            }
            
        }
    }

    if(mode == 1) return kept;

}


void DIN_RAB_ZOKOM_CHECKMATE_MENU(char S) {

    while(!WindowShouldClose()) {

        Rectangle btn2 = {360, 450, 382, 86};
        Rectangle btn3 = { btn2.x + (btn2.width - 200) / 2, 700, 200, 77 };


        Vector2 mouse = GetMousePosition();
        bool RAB_CLICKED = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

        if(CheckCollisionPointRec(mouse, btn3) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            CloseWindow();
        }

        if(CheckCollisionPointRec(mouse, btn3)) {
            SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
        }else {
            SetMouseCursor(MOUSE_CURSOR_DEFAULT);
        }
        


        BeginDrawing();
            ClearBackground(BLACK);

            DrawRectangleRec(btn2, RED);

            if(S == 'W')
              DrawText("BLACK WON", 399, 450, 50, WHITE);
            else if(S == 'B')
              DrawText("WHITE WON", 399, 450, 50, WHITE);

            DrawRectangleRec(btn3, RED);
            DrawText("EXIT", btn3.x+15, btn3.y+15, 50, WHITE);
            
            // DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), BLACK);
        EndDrawing();

}


}

void DIN_RAB_CHECKMATE(piece CHESS_RAB_BOARD[rows][rows]) {

    int check_mate_index = 0;
    char SIDE;
    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < rows; j++) {
            if(CHESS_RAB_BOARD[i][j].piece_rab_name != NULL) {

                if(strlen(CHESS_RAB_BOARD[i][j].piece_rab_name) == 3 && strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_k",3) == 0) {
                    if(role == 0 && CHECK_DIN_RAB_SQUARE_SAFETY(CHESS_RAB_BOARD, i, j, 'W', 0) == 0){
                        if(DRAW_DIN_RAB_KING_MOVES(CHESS_RAB_BOARD, &CHESS_RAB_BOARD[i][j], i, j, 1) == 0){
                                for(int line = 0; line < rows; line++) {
                                    for(int column = 0; column < rows; column++) {

                                      if(FILTER_ONLY_THE_LEGAL_MOVES(CHESS_RAB_BOARD, line, column, 1) != 0) {
                                          check_mate_index = 1;
                                      }
                                    }
                                }

                                if(check_mate_index == 0) {
                                  DIN_RAB_ZOKOM_CHECKMATE_MENU('W');
                                }
                        }
                        
                    }

                }

                if(strlen(CHESS_RAB_BOARD[i][j].piece_rab_name) == 3 && strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_k", 3) == 0){
                  
                    if(role == 1 && CHECK_DIN_RAB_SQUARE_SAFETY(CHESS_RAB_BOARD, i, j, 'B', 0) == 0) {
                        if(DRAW_DIN_RAB_KING_MOVES(CHESS_RAB_BOARD, &CHESS_RAB_BOARD[i][j], i, j, 1) == 0) {

                                for(int line = 0; line < rows; line++) {
                                    for(int column = 0; column < rows; column++) {

                                      if(FILTER_ONLY_THE_LEGAL_MOVES(CHESS_RAB_BOARD, line, column, 1) != 0) {
                                          check_mate_index = 1;
                                      }
                                    }
                                }

                                if(check_mate_index == 0) {
                                  DIN_RAB_ZOKOM_CHECKMATE_MENU('B');
                                }
                        }
                        
                    }

                }


            } 
        }
    }


}


void CHECK_DIN_RAB_PAWN_PROMOTION(piece CHESS_RAB_BOARD[rows][rows]) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < rows; j++) {
            char *name = CHESS_RAB_BOARD[i][j].piece_rab_name;

            if (name == NULL || name[0] == '\0') continue;

            bool is_white_pawn = (strncmp(name, "w_p", 3) == 0 && i == 7);
            bool is_black_pawn = (strncmp(name, "b_p", 3) == 0 && i == 0);

            if (is_white_pawn || is_black_pawn) {

                int choice = DIN_RAB_PROMOTION_MENU();

                if (choice == 1) {
                    CHESS_RAB_BOARD[i][j].piece_rab_name = is_white_pawn ? "w_q" : "b_q";
                } else if (choice == 2) {
                    CHESS_RAB_BOARD[i][j].piece_rab_name = is_white_pawn ? "w_r_3" : "b_r_3";
                } else if (choice == 3) {
                    CHESS_RAB_BOARD[i][j].piece_rab_name = is_white_pawn ? "w_b_3" : "b_b_3";
                } else if (choice == 4) {
                    CHESS_RAB_BOARD[i][j].piece_rab_name = is_white_pawn ? "w_k_3" : "b_k_3";
                }

                return;
            }
        }
    }
}


int THEME_SELECTOR(void) {

    while(!WindowShouldClose()) {

        Rectangle WELCOME = {360, 200, 382, 86};

        Rectangle btn1 = {360, 297, 382, 86};

        Rectangle btn2 = {360, 450, 382, 86};

        Rectangle btn3 = {360, 603, 382, 86};

        Rectangle btn4 = {360, 756, 382, 86};

        Vector2 mouse = GetMousePosition();
        bool RAB_CLICKED = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);



        if(CheckCollisionPointRec(mouse, btn1) || CheckCollisionPointRec(mouse, btn2) || CheckCollisionPointRec(mouse, btn3) || CheckCollisionPointRec(mouse, btn4)) {
            SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
        }else {
            
            SetMouseCursor(MOUSE_CURSOR_DEFAULT);
        }

        if (IsKeyPressed(KEY_ONE)   || (RAB_CLICKED && CheckCollisionPointRec(mouse, btn1)))  {
                
            WHITE_ROCK = LoadTexture("./DATA/GRAFFITI/wr.png");
            WHITE_KNIGHT = LoadTexture("./DATA/GRAFFITI/wn.png");
            WHITE_BISHOP = LoadTexture("./DATA/GRAFFITI/wb.png");
            WHITE_QUEEN = LoadTexture("./DATA/GRAFFITI/wq.png");
            WHITE_PAWN = LoadTexture("./DATA/GRAFFITI/wp.png");
            WHITE_KING = LoadTexture("./DATA/GRAFFITI/wk.png");
            BLACK_PAWN = LoadTexture("./DATA/GRAFFITI/bp.png");
            BLACK_ROCK = LoadTexture("./DATA/GRAFFITI/br.png");
            BLACK_KNIGHT = LoadTexture("./DATA/GRAFFITI/bn.png");
            BLACK_BISHOP = LoadTexture("./DATA/GRAFFITI/bb.png");
            BLACK_QUEEN = LoadTexture("./DATA/GRAFFITI/bq.png");
            BLACK_KING = LoadTexture("./DATA/GRAFFITI/bk.png");

 
        }                                                                                                   
        if (IsKeyPressed(KEY_TWO)   || (RAB_CLICKED && CheckCollisionPointRec(mouse, btn2)))                                                                                                     
        if (IsKeyPressed(KEY_THREE) || (RAB_CLICKED && CheckCollisionPointRec(mouse, btn3)))                                                                                                     
        if (IsKeyPressed(KEY_FOUR)  || (RAB_CLICKED && CheckCollisionPointRec(mouse, btn4)))  




        BeginDrawing();
            ClearBackground(BLACK);


            DrawRectangleRec(WELCOME, RED);
            DrawText("WELCOME TO JOSEPH'S CHESS GAME", 399, 222, 50, WHITE);

            DrawRectangleRec(btn1, RED);
            DrawText("RETRO THEME", 399, 299, 50, WHITE);

            DrawRectangleRec(btn2, RED);
            DrawText("2. ROCK", 399, 452, 50, WHITE);

            DrawRectangleRec(btn3, RED);
            DrawText("3. BISHOP", 399, 606, 50, WHITE);

            DrawRectangleRec(btn4, RED);
            DrawText("4. KNIGHT", 399, 758, 50, WHITE);

            
            // DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), BLACK);
        EndDrawing();

    }
}



void CASTLING_VALUES_INITIALIZER(piece CHESS_RAB_BOARD[rows][rows]) {
    if (castling_inializer == 1) return;
    else if(castling_inializer == 0) {
        CHESS_RAB_BOARD[0][0].moved = 0;
        CHESS_RAB_BOARD[0][7].moved = 0;
        CHESS_RAB_BOARD[7][0].moved = 0;
        CHESS_RAB_BOARD[7][7].moved = 0;
        CHESS_RAB_BOARD[0][3].moved = 0;
        CHESS_RAB_BOARD[7][3].moved = 0;     
        castling_inializer = 1;
    }
}

int main(int argc, char *argv[]) {
    InitWindow(HEIGHT_AND_WIDTH, HEIGHT_AND_WIDTH, "CHESS GAMEE");

    piece CHESS_RAB_BOARD[8][8] = {
     {},
     {},
     {},
     {},
     {},
     {},
     {},
     {},
   };

    
   // RAB SOUNDD
   InitAudioDevice();
   piece_moved = LoadSound("./SOUND_EFFECTS/freesound_community-ficha-de-ajedrez-34722.wav");

   SetTargetFPS(FPS);
    
   WHITE_ROCK = LoadTexture("./DATA/GRAFFITI/wr.png");
   WHITE_KNIGHT = LoadTexture("./DATA/GRAFFITI/wn.png");
   WHITE_BISHOP = LoadTexture("./DATA/GRAFFITI/wb.png");
   WHITE_QUEEN = LoadTexture("./DATA/GRAFFITI/wq.png");
   WHITE_PAWN = LoadTexture("./DATA/GRAFFITI/wp.png");
   WHITE_KING = LoadTexture("./DATA/GRAFFITI/wk.png");
   BLACK_PAWN = LoadTexture("./DATA/GRAFFITI/bp.png");
   BLACK_ROCK = LoadTexture("./DATA/GRAFFITI/br.png");
   BLACK_KNIGHT = LoadTexture("./DATA/GRAFFITI/bn.png");
   BLACK_BISHOP = LoadTexture("./DATA/GRAFFITI/bb.png");
   BLACK_QUEEN = LoadTexture("./DATA/GRAFFITI/bq.png");
   BLACK_KING = LoadTexture("./DATA/GRAFFITI/bk.png");

  
   
    

  while(!WindowShouldClose()) {
         BeginDrawing();

         for(int row = 0; row < 8; row++) {
              for(int column = 0; column < 8; column++) {
                        if(((row + column)%2)==0) {
                            DrawRectangle(row*133, column*133, SQUARE_HEIGHT_AND_WIDTH, SQUARE_HEIGHT_AND_WIDTH, GetColor(0xfcd8ddFF));
                        } else {
                            DrawRectangle(row*133, column*133, SQUARE_HEIGHT_AND_WIDTH, SQUARE_HEIGHT_AND_WIDTH, GetColor(0xc27489FF));
                        }
              }
         }


         if(chess_board_rab_drawing_stat == false) {
           for(int row = 1; row <= 8; row++) {
                for(int column = 1; column <= 8; column++) {
                    RAB_DRAW_PIECES(row, column, CHESS_RAB_BOARD);
                }
            }
         }else {
            RAB_DRAW_CHESS_BOARD_FROM_MATRIX(CHESS_RAB_BOARD);
         }


        CASTLING_VALUES_INITIALIZER(CHESS_RAB_BOARD);
        WHITE_PAWN_DIN_RAB_EN_PASSANT(CHESS_RAB_BOARD);
        BLACK_PAWN_DIN_RAB_EN_PASSANT(CHESS_RAB_BOARD);
        CHECK_RAB_COLLISION(piece_moved, CHESS_RAB_BOARD);
        CHECK_DIN_RAB_PAWN_PROMOTION(CHESS_RAB_BOARD);

         for(int i = 0; i < rows; i++) {
            for(int j = 0; j < rows; j++) {


                if(CHESS_RAB_BOARD[i][j].CLICKED_RAB_STAT_1 == true) {

                   if(strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_k_1", 5) == 0) {
                        DRAW_RAB_KNIGHT_MOVES(CHESS_RAB_BOARD, &CHESS_RAB_BOARD[i][j], i, j, 1);
                        FILTER_ONLY_THE_LEGAL_MOVES(CHESS_RAB_BOARD, i, j, 0);
                   }
                   else if(strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_p_", 4) == 0) {
                        DRAW_RAB_WHITE_PAWN_MOVES(CHESS_RAB_BOARD, &CHESS_RAB_BOARD[i][j], i, j, 1);
                        FILTER_ONLY_THE_LEGAL_MOVES(CHESS_RAB_BOARD, i, j, 0);
                   }
                   else if(strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_p", 3) == 0) {
                        DRAW_RAB_BLACK_PAWN_MOVES(CHESS_RAB_BOARD, &CHESS_RAB_BOARD[i][j], i, j, 1);
                        FILTER_ONLY_THE_LEGAL_MOVES(CHESS_RAB_BOARD, i, j, 0);
                   }
                   else if(strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_k_", 4) == 0 || strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_k_", 4) == 0 || strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_k_1", 5) == 0) {

                        DRAW_RAB_KNIGHT_MOVES(CHESS_RAB_BOARD, &CHESS_RAB_BOARD[i][j], i, j, 1);
                        FILTER_ONLY_THE_LEGAL_MOVES(CHESS_RAB_BOARD, i, j, 0);

                   }
                   else if(strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_b_", 4) == 0 || strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_b_", 4) == 0) {
                        DRAW_RAB_BISHOP_MOVES(CHESS_RAB_BOARD, &CHESS_RAB_BOARD[i][j], i, j, 1);
                        FILTER_ONLY_THE_LEGAL_MOVES(CHESS_RAB_BOARD, i, j, 0);

                   }else if(strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_r_", 4) == 0 || strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_r_", 4) == 0) {
                        DRAW_DIN_RAB_ROCK_MOVES(CHESS_RAB_BOARD, &CHESS_RAB_BOARD[i][j], i, j, 1);
                        FILTER_ONLY_THE_LEGAL_MOVES(CHESS_RAB_BOARD, i, j, 0);
                   }else if(strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_q", 3) == 0 || strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_q", 3) == 0) {
                        DRAW_DIN_RAB_QUEEN_MOVES(CHESS_RAB_BOARD, &CHESS_RAB_BOARD[i][j], i, j, 1);
                        FILTER_ONLY_THE_LEGAL_MOVES(CHESS_RAB_BOARD, i, j, 0);
                   }else if(strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "w_k", 3) == 0 || strncmp(CHESS_RAB_BOARD[i][j].piece_rab_name, "b_k", 3) == 0) {
                        DRAW_DIN_RAB_KING_MOVES(CHESS_RAB_BOARD, &CHESS_RAB_BOARD[i][j], i, j, 1);
                        FILTER_ONLY_THE_LEGAL_MOVES(CHESS_RAB_BOARD, i, j, 0);
                   }
                }
            }
         }

         // printf("VALUEEEEEEEEEEEEEEE : %d\n", CHECK_DIN_RAB_SQUARE_SAFETY(CHESS_RAB_BOARD, 0, 3, 'W'));

         DIN_RAB_CHECKMATE(CHESS_RAB_BOARD);

         EndDrawing();
  }

        
   CLEAN_RAB_TEXTURE();
   CLEAN_RAB_SOUND();
   CloseWindow();
   exit(0);
}
