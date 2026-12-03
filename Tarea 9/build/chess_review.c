#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../src/chess.h"
static ChessMove mv(int fx,int fy,int tx,int ty,int p){ChessMove m={(int8_t)fx,(int8_t)fy,(int8_t)tx,(int8_t)ty,(uint8_t)p,0};return m;}
static void blank(ChessGame*g){memset(g,0,sizeof(*g));g->side_to_move=CHESS_WHITE;g->en_passant_x=g->en_passant_y=-1;g->fullmove_number=1;g->outcome=CHESS_ONGOING;g->board[7][4]=(ChessPiece){CHESS_KING,CHESS_WHITE};g->board[0][0]=(ChessPiece){CHESS_KING,CHESS_BLACK};}
int main(void){ChessGame g;ChessMoveList l;int i,n;
chess_init(&g);chess_generate_legal_moves(&g,&l);assert(l.count==20);assert(chess_play_move(&g,mv(4,6,4,4,0)));assert(chess_play_move(&g,mv(4,1,4,3,0)));assert(chess_play_move(&g,mv(6,7,5,5,0)));assert(chess_play_move(&g,mv(1,0,2,2,0)));assert(chess_play_move(&g,mv(5,7,1,3,0)));
blank(&g);g.board[6][4]=(ChessPiece){CHESS_ROOK,CHESS_WHITE};g.board[0][4]=(ChessPiece){CHESS_ROOK,CHESS_BLACK};assert(!chess_play_move(&g,mv(4,6,3,6,0)));
chess_init(&g);assert(chess_play_move(&g,mv(5,6,5,5,0)));assert(chess_play_move(&g,mv(4,1,4,3,0)));assert(chess_play_move(&g,mv(6,6,6,4,0)));assert(chess_play_move(&g,mv(3,0,7,4,0)));assert(g.outcome==CHESS_CHECKMATE&&g.winner==CHESS_BLACK);
blank(&g);memset(g.board,0,sizeof(g.board));g.board[0][0]=(ChessPiece){CHESS_KING,CHESS_BLACK};g.board[2][2]=(ChessPiece){CHESS_KING,CHESS_WHITE};g.board[2][1]=(ChessPiece){CHESS_QUEEN,CHESS_WHITE};g.side_to_move=CHESS_BLACK;g.castling_rights=0;chess_update_outcome(&g);assert(g.outcome==CHESS_STALEMATE);
blank(&g);g.board[7][7]=(ChessPiece){CHESS_ROOK,CHESS_WHITE};g.castling_rights=CASTLE_WHITE_KING;chess_generate_legal_moves(&g,&l);n=0;for(i=0;i<l.count;i++)if(l.items[i].from_x==4&&l.items[i].from_y==7&&l.items[i].to_x==6)n++;assert(n==1);assert(chess_play_move(&g,mv(4,7,6,7,0)));assert(g.board[7][5].type==CHESS_ROOK);
chess_init(&g);assert(chess_play_move(&g,mv(4,6,4,4,0)));assert(chess_play_move(&g,mv(0,1,0,2,0)));assert(chess_play_move(&g,mv(4,4,4,3,0)));assert(chess_play_move(&g,mv(3,1,3,3,0)));chess_generate_moves_from(&g,4,3,&l);n=0;for(i=0;i<l.count;i++)if(l.items[i].flags&MOVE_EN_PASSANT)n++;assert(n==1);assert(chess_play_move(&g,mv(4,3,3,2,0)));assert(g.board[3][3].type==CHESS_EMPTY&&g.board[2][3].type==CHESS_PAWN);
blank(&g);g.board[0][0]=(ChessPiece){CHESS_EMPTY,0};g.board[0][7]=(ChessPiece){CHESS_KING,CHESS_BLACK};g.board[1][0]=(ChessPiece){CHESS_PAWN,CHESS_WHITE};chess_generate_moves_from(&g,0,1,&l);assert(l.count==4);assert(chess_play_move(&g,mv(0,1,0,0,CHESS_KNIGHT)));assert(g.board[0][0].type==CHESS_KNIGHT);
chess_init(&g);assert(chess_play_move(&g,mv(6,7,5,5,0)));assert(chess_play_move(&g,mv(6,0,5,2,0)));assert(chess_play_move(&g,mv(5,5,6,7,0)));assert(chess_play_move(&g,mv(5,2,6,0,0)));assert(chess_play_move(&g,mv(6,7,5,5,0)));assert(chess_play_move(&g,mv(6,0,5,2,0)));assert(chess_play_move(&g,mv(5,5,6,7,0)));assert(chess_play_move(&g,mv(5,2,6,0,0)));assert(chess_claim_draw(&g));assert(g.draw_reason==DRAW_REPETITION);
blank(&g);g.halfmove_clock=100;assert(chess_claim_draw(&g)&&g.draw_reason==DRAW_FIFTY_MOVE);
blank(&g);g.board[7][0]=(ChessPiece){CHESS_ROOK,CHESS_WHITE};g.halfmove_clock=149;assert(chess_play_move(&g,mv(0,7,0,6,0)));assert(g.outcome==CHESS_DRAW&&g.draw_reason==DRAW_SEVENTY_FIVE);
blank(&g);chess_update_outcome(&g);assert(g.outcome==CHESS_DRAW&&g.draw_reason==DRAW_INSUFFICIENT);
chess_init(&g);chess_agree_draw(&g);assert(g.outcome==CHESS_DRAW&&g.draw_reason==DRAW_AGREEMENT);chess_init(&g);chess_resign(&g,CHESS_WHITE);assert(g.outcome==CHESS_RESIGNED&&g.winner==CHESS_BLACK);
puts("Todas las revisiones del motor pasaron.");return 0;}
