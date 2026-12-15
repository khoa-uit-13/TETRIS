#include <iostream>
#include <conio.h>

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
        {{' ','I',' ',' '},
         {' ','I',' ',' '},
         {' ','I',' ',' '},
         {' ','I',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {'I','I','I','I'},
         {' ',' ',' ',' '},
         {' ',' ',' ',' '}},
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
bool canMove(int dx, int dy) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (blocks[b][i][j] != ' ') {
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
void rotateBlock() {
    char tmp[4][4];

    // Bước 1: Xoay khối 90 độ theo chiều kim đồng hồ
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            tmp[i][j] = blocks[b][3 - j][i];
        }
    }

    // Bước 2: Lưu trạng thái khối trước khi xoay
    char old[4][4];

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            old[i][j] = blocks[b][i][j];
        }
    }

    // Bước 3: Gán khối đã xoay
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            blocks[b][i][j] = tmp[i][j];
        }
    }

    // Bước 4: Kiểm tra va chạm
    if (!canMove(0, 0)) {
        // Nếu xoay không hợp lệ thì khôi phục khối cũ
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                blocks[b][i][j] = old[i][j];
            }
        }
    }
}
void block2Board(){
    for (int i = 0; i < 4; i++ )
        for (int j = 0; j < 4; j++ )
            if (blocks[b][i][j] != ' ')
                board[y+i][x+j] = blocks[b][i][j];
}
void boardDelBlock(){
    for (int i = 0; i < 4; i++ )
        for (int j = 0; j < 4; j++ )
            if (blocks[b][i][j] != ' ')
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
    x = 5; y = 0; b = rand()%7;
    initBoard();
    while (1) {
    boardDelBlock();

    if (kbhit()) {
        char c = getch();

        if (c == 'a' && canMove(-1, 0)) x--;
        if (c == 'd' && canMove(1, 0)) x++;
        if (c == 'x' && canMove(0, 1)) y++;

        // Nhấn W để xoay khối
        if (c == 'w' || c == 'W') {
            rotateBlock();
        }

        if (c == 'q') break;
    }

    if (canMove(0, 1)) {
        y++;
    }
    else {
        block2Board();
        increaseSpeed(removeLine());

        x = 5;
        y = 0;
        b = rand() % 7;
    }

    block2Board();
    draw();
    _sleep(speed);
    }
    return 0;
}
