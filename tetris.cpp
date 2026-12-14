#include <iostream>
#include <conio.h>
#include <cstdlib>
#include <ctime>

using namespace std;
#define H 20
#define W 15
char board[H][W] = {};

int x, y, b;
// Toc do roi: thoi gian nghi giua 2 lan khoi gach roi xuong (ms).
// Moi hang bi xoa se giam SPEED_STEP ms, khong nho hon MIN_SPEED.
#define START_SPEED 500
#define MIN_SPEED 100
#define SPEED_STEP 20
int speed = START_SPEED;
char blocks[][4][4] ={
        {{' ','I',' ',' '},
         {' ','I',' ',' '},
         {' ','I',' ',' '},
         {' ','I',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','T',' ',' '},
         {'T','T','T',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','S','S',' '},
         {'S','S',' ',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {'Z','Z',' ',' '},
         {' ','Z','Z',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {'J',' ',' ',' '},
         {'J','J','J',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ',' ','L',' '},
         {'L','L','L',' '},
         {' ',' ',' ',' '}}
};
const int NUM_BLOCKS = sizeof(blocks) / sizeof(blocks[0]);
// Khoi dang roi: ban sao cua blocks[b]. Xoay tren ban sao nen khong lam doi mau goc.
char cur[4][4];
bool canMove(int dx, int dy) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (cur[i][j] != ' ') {
                int xt = x + j + dx;
                int yt = y + i + dy;

                // Kiểm tra giới hạn bàn chơi
                if (xt < 1 || xt >= W - 1 ||
                    yt < 1 || yt >= H - 1) {
                    return false;
                }

                // Kiểm tra va chạm với khối khác
                if (board[yt][xt] != ' ') {
                    return false;
                }
            }
        }
    }

    return true;
}
void rotateBlock(){
    char old[4][4];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            old[i][j] = cur[i][j];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            cur[i][j] = old[3-j][i];
    // Wall kick: neu xoay bi vuong tuong/khoi khac thi thu day khoi sang ngang 1-2 o.
    const int kicks[] = {0, -1, 1, -2, 2};
    for (int k = 0; k < 5; k++)
        if (canMove(kicks[k], 0)) {
            x += kicks[k];
            return;
        }
    // Khong xoay duoc: tra ve hinh cu.
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            cur[i][j] = old[i][j];
}
// Tao khoi moi tai dau ban co. Dat y sao cho hang tren cung cua khoi nam o hang 1,
// khong de khoi de len hang vien (hang 0). Tra ve false neu khong con cho (game over).
bool spawnBlock(){
    b = rand() % NUM_BLOCKS;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            cur[i][j] = blocks[b][i][j];
    int top = 0;
    while (top < 3) {
        bool empty = true;
        for (int j = 0; j < 4; j++) if (cur[top][j] != ' ') empty = false;
        if (!empty) break;
        top++;
    }
    x = 5; y = 1 - top;
    return canMove(0,0);
}
void block2Board(){
    for (int i = 0; i < 4; i++ )
        for (int j = 0; j < 4; j++ )
            if (cur[i][j] != ' ')
                board[y+i][x+j] = cur[i][j];
}
void boardDelBlock(){
    for (int i = 0; i < 4; i++ )
        for (int j = 0; j < 4; j++ )
            if (cur[i][j] != ' ')
                board[y+i][x+j] = ' ';
}
void initBoard(){
    for (int i = 0 ; i < H ; i++)
        for (int j = 0 ; j < W ; j++)
            if (i == 0 || i == H-1 || j ==0 || j == W-1) board[i][j] = '#';
            else board[i][j] = ' ';
}
// Ky tu console cao gap ~2 lan rong, nen moi o duoc ve bang 2 ky tu
// de vien va khoi gach hien thi vuong vuc thay vi dang hinh chu nhat.
void drawCell(char c){
    if (c == '#') cout << "##";
    else if (c == ' ') cout << "  ";
    else cout << "[]";
}
void draw(){
    system("cls");

    for (int i = 0 ; i < H ; i++, cout<<endl)
        for (int j = 0 ; j < W ; j++) drawCell(board[i][j]);
}
// Tra ve so hang da xoa de tang toc do roi.
int removeLine() {
    int removed = 0;
    // Kiểm tra từ hàng gần đáy lên trên
    for (int i = H - 2; i >= 1; i--) {
        bool isFull = true;

        // Kiểm tra hàng i có đầy hay không
        for (int j = 1; j < W - 1; j++) {
            if (board[i][j] == ' ') {
                isFull = false;
                break;
            }
        }

        // Nếu hàng đã đầy
        if (isFull) {
            // Đưa các hàng phía trên xuống một hàng
            for (int row = i; row > 1; row--) {
                for (int col = 1; col < W - 1; col++) {
                    board[row][col] = board[row - 1][col];
                }
            }

            // Làm trống hàng trên cùng
            for (int col = 1; col < W - 1; col++) {
                board[1][col] = ' ';
            }

            removed++;

            // Kiểm tra lại hàng i vì có hàng mới vừa rơi xuống
            i++;
        }
    }
    return removed;
}

// Tang toc do roi sau khi xoa hang: moi hang xoa giam SPEED_STEP ms.
void increaseSpeed(int lines) {
    speed -= lines * SPEED_STEP;
    if (speed < MIN_SPEED) speed = MIN_SPEED;
}

int main()
{
    srand(time(0));
    initBoard();
    spawnBlock();
    while (1){
        boardDelBlock();
        if (kbhit()){
            char c = getch();
            if (c == 'a' && canMove(-1,0)) x--;
            if (c == 'd' && canMove( 1,0)) x++;
            if (c == 'x' && canMove( 0,1)) y++;
            if (c == 'w' || c == 'W') rotateBlock();
            if (c == 'q') break;
        }
        if (canMove(0,1)) y++;
        else{
            block2Board();
            increaseSpeed(removeLine());
            if (!spawnBlock()) {
                // Khong con cho de khoi moi: ket thuc game, khong ve de len chong gach.
                draw();
                cout << "GAME OVER" << endl;
                break;
            }
        }
        block2Board();
        draw();
        _sleep(speed);
    }
    return 0;
}
