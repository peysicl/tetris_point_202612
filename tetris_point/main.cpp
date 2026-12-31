#include <stdio.h>
#include <windows.h> 
#include <conio.h>

#include "pointer.h"
#include "main.h"


void gotoxy(int x, int y) {
    COORD Pos;
    Pos.X = x;
    Pos.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), Pos);
}
void setcolor(int text_color, int bg_color)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), text_color + (bg_color << 4));
}
void calculate_score(int score)
{
    gotoxy(0, 25);
    printf("Total_score = %d", score);
}
// bit : 1 과 0 => 8 bit (1 1 1 1_0 0 0 0 ) -> 1 byte -> 헥사(0xf0) : 16 bit 
// 32bit 기준 (변수통 : 변수를 담는 공간) => char : 1 byte, short : 2 byte, int : 4 byte
char aaa = 3;
char bbb = 5;
char aaa_array[3] = { 1,2,3 }; // aaa_array[0] == 1, aaa_array[1] == 2, aaa_array[2] == 3
void func2(int a)
{
    // %d : 정수, %c : 문자, %s : 문자열, %x : 헥사, %p : 포인터
    // \n : 줄내리기, \r : 캐리지 리턴(줄의 맨 앞으로 이동), \b : back, \t : tab
    printf("aaa_array[0] = %d \n", aaa_array[0]);
    printf("\n");

    //for(a,b,c)
    //{
    //   d;
    //}
    // a : 초기값, b: 조건, c : 증감, d : 실행 => a -> b -> d, c -> b -> d, c -> b -> d .... 반복
    for (int i = 0; i < 3; i++)
    {
        if (i == 1) // ==, !=, >=, <=, >, <
        {
            printf("aaa_array[%d] = %d \n", i, aaa_array[i]);
        }
        else
        {
            printf("aaa_array[%d] = %d \n", i, aaa_array[i]);
        }
    }



    while (1);
}


void make_background()
{
    for (int j = 0; j < 22; j++) // j : background 가로 22줄을 실행하기 위한 for문
    {
        for (int i = 0; i < 12; i++) // i : background 세로 12줄을 실행하기 위한 for문
        {
            //if (background[j][i] != 0) // background 값이 0이 아니면 "*" 출력
            if (*(*(background + j) + i) != 0)
            {
                if (i == 0 || i == 11 || j == 0 || j == 21)
                {
                    gotoxy(i, j);
                    setcolor(7, 0);
                    printf("*");
                }

                else if (*(*(background + j) + i) != 0)
                {
                    gotoxy(i, j);
                    setcolor(*(*(background + j) + i), 0);
                    printf("*");
                }

                else
                {
                    gotoxy(i, j);
                    setcolor(7, 0);
                    printf("*");
                }

            }

            else //  background 값이 0 이면 "-" 출력
            {
                gotoxy(i, j);
                setcolor(7, 0);
                printf("-");
            }
        }
    }
}
void make_background_value()
{
    for (int j = 0;j < 22;j++)
    {
        for (int i = 0;i < 12;i++)
        {
            if (i == 0 || i == 11 || j == 0 || j == 21)
            {
                gotoxy(i + 15, j);
                setcolor(7, 0);
                printf("1");
            }

            else if (background[j][i] != 0)
            {
                gotoxy(i + 15, j);
                setcolor(background[j][i], 0);
                printf("%d", background[j][i]);
            }

            else
            {
                gotoxy(i + 15, j);
                setcolor(7, 0);
                printf("0");
            }
        }
    }
    setcolor(7, 0);
}


void make_block(global_variable_t* global_var_p) // x, y : background에서 block 제일 왼쪽, 위를 가리키는 위치 값
{
    block_variable_t* block_var_p = global_var_p->block_var_p;
    for (int j = 0; j < 4; j++) // j : 가로줄 출력
    {
        for (int i = 0; i < 4; i++) // i : 세로줄 출력
        {
            if (block[block_var_p->which_block][block_var_p->rotate][j][i] == 1)
            {
                gotoxy(i + block_var_p->x, j + block_var_p->y);
                setcolor(color_array[block_var_p->which_block], 0);
                printf("*");
            }
        }
    }
}
void delete_block(global_variable_t* global_var_p)
{
    block_variable_t* block_var_p = global_var_p->block_var_p;
    ghost_variable_t* ghost_var_p = global_var_p->ghost_var_p;
    // 현재 x 값을 이전 x 값으로 사용하기 위해 저장해둔다.
    ghost_var_p->prev_x = block_var_p->x;
    ghost_var_p->prev_rotate = global_var_p->block_var_p->rotate;

    for (int j = 0; j < 4; j++)
    {
        for (int i = 0; i < 4; i++)
        {
            if (block[block_var_p->which_block][block_var_p->rotate][j][i] == 1)
            {
                gotoxy(i + block_var_p->x, j + block_var_p->y);
                setcolor(7, 0); // gray
                if (background[j + block_var_p->y][i + block_var_p->x] == 1)
                {
                    printf("*");
                }
                else
                {
                    printf("-");
                }
            }
        }
    }
}
void make_ghost_block(global_variable_t* global_var_p, int x, int y)
{
    block_variable_t* block_var_p = global_var_p->block_var_p;
    ghost_variable_t* ghost_var_p = global_var_p->ghost_var_p;

    ghost_var_p->prev_ghost_y = y;

    for (int j = 0; j < 4; j++) // j : 가로줄 출력
    {
        for (int i = 0; i < 4; i++) // i : 세로줄 출력
        {
            if (block[block_var_p->which_block][block_var_p->rotate][j][i] == 1)
            {
                gotoxy(i + x, j + y);
                setcolor(15, 0);
                printf("*");
            }
        }
    }
}
void delete_ghost_block(global_variable_t* global_var_p, int x, int y)
{
    block_variable_t* block_var_p = global_var_p->block_var_p;
    ghost_variable_t* ghost_var_p = global_var_p->ghost_var_p;

    for (int j = 0; j < 4; j++)
    {
        for (int i = 0; i < 4; i++)
        {
            if (block[block_var_p->which_block][ghost_var_p->prev_rotate][j][i] == 1)
            {
                if (background[j + y][i + x] == 0)
                {
                    gotoxy(i + x, j + y);
                    setcolor(15, 0);
                    printf("-");
                }
            }
        }
    }
}

int overlap_check(global_variable_t* global_var_p, int x, int y)
{
    block_variable_t* block_var_p = global_var_p->block_var_p;

    int overlap_count = 0;

    for (int j = 0; j < 4; j++)
    {
        for (int i = 0; i < 4; i++)
        {
            if (block[block_var_p->which_block][block_var_p->rotate][j][i] != 0 && background[j + y][i + x] != 0)
            {
                overlap_count++;
            }
        }
    }

    return overlap_count;
}
int overlap_check_rotate(global_variable_t* global_var_p, int x, int y, int rotate)
{
    block_variable_t* block_var_p = global_var_p->block_var_p;

    int overlap_count = 0;
    int rotate_temp = block_var_p->rotate;

    rotate_temp++;
    if (rotate_temp == 4)
    {
        rotate_temp = 0;
    }

    for (int j = 0; j < 4; j++)
    {
        for (int i = 0; i < 4; i++)
        {
            if (block[block_var_p->which_block][rotate_temp][j][i] == 1 && background[j + block_var_p->y][i + block_var_p->x] == 1)
            {
                overlap_count++;
            }
        }
    }

    return overlap_count;
}

// insert_block : 블락값 1을 백그라운드 배열에 집어넣는다.
void insert_block(global_variable_t* global_var_p)
{
    block_variable_t* block_var_p = global_var_p->block_var_p;

    for (int j = 0; j < 4; j++)
    {
        for (int i = 0; i < 4; i++)
        {
            if (block[block_var_p->which_block][block_var_p->rotate][j][i] == 1) // 블락값이 1이면 
            {
                background[j + block_var_p->y][i + block_var_p->x] = color_array[global_var_p->block_var_p->which_block]; // x/y 를 기준으로 하는 i/j 위치(백그라운드)에 값을 넣는다.
            }
        }
    }
}
void line_check(global_variable_t* global_var_p, int line_num)
{
    block_variable_t* block_var_p = global_var_p->block_var_p;
    int block_num_inline = 0;

    for (int i = 0; i < 10; i++)
    {
        if (background[line_num][i + 1] != 0)
        {
            block_num_inline++;
        }
    }

    if (block_num_inline == 10)     // 만약에 한 줄에 별이 모두 차 있으면
    {
        // 그 줄(20번 줄) 위의 모든 줄을 copy 한다.
        for (int j = line_num; j > 1; j--)
        {

            // 위(19번)의 줄의 10개 값을 아래 줄(20번 줄)에 모두 복사한다.
            for (int i = 0; i < 10; i++)
            {
                background[j][i + 1] = background[j - 1][i + 1];
            }
        }
        // background와 background 값을 다시 업데이트한다.
        make_background();
        make_background_value();
        // --------------------------------------------------
        // 점수 : 한 줄 없앨 때 10점 가산점.
        block_var_p->total_score += 10;
        calculate_score(block_var_p->total_score);
    }
}
void preview_block(global_variable_t* global_var_p)
{
    block_variable_t* block_var_p = global_var_p->block_var_p;

    for (int j = 0; j < 4; j++) // j : 가로줄 출력
    {
        for (int i = 0; i < 4; i++) // i : 세로줄 출력
        {
            if (block[block_var_p->preview_block_num][block_var_p->rotate][j][i] == 1)
            {
                gotoxy(30 + i, 0 + j);
                setcolor(color_array[block_var_p->preview_block_num], 0);
                printf("*");
            }
            else if (block[block_var_p->preview_block_num][block_var_p->rotate][j][i] == 0)
            {
                gotoxy(30 + i, 0 + j);
                setcolor(7, 0);
                printf("-");
            }

        }
    }
}
int find_y_for_ghost_block(global_variable_t* global_var_p)
{
    block_variable_t* block_var_p = global_var_p->block_var_p;
    ghost_variable_t* ghost_var_p = global_var_p->ghost_var_p;

    int overlap_check_for_ghost = 1;

    while (1)
    {
        int overlap_count = overlap_check(global_var_p, block_var_p->x, block_var_p->y + overlap_check_for_ghost); // 임시로 아래쪽 overlap 이 있는지 체크한다.
        if (overlap_count == 0) // 아래쪽이 overlap 이 없을 때 블락을 지우고 그린다.
        {
            overlap_check_for_ghost++;
        }
        else
        {
            overlap_check_for_ghost--;

            break;
        }
    }

    return overlap_check_for_ghost;
}
// 제일 밑의 줄을 하나 추가하고 모든 줄을 위로 올리는 함수
char temp_background_line[10] = { 7,7,7,7,0,7,7,7,7,7 };
void insert_line()
{
    for (int j = 1;j < 20;j++)
    {
        for (int i = 0;i < 10;i++)
        {
            background[j][i + 1] = background[j + 1][i + 1];
        }
    }

    for (int i = 0; i < 10;i++)
    {
        background[20][i + 1] = temp_background_line[i];
    }

    make_background();
    make_background_value();
}
void ghost_block(global_variable_t* global_var_p)
{
    block_variable_t* block_var_p = global_var_p->block_var_p;
    ghost_variable_t* ghost_var_p = global_var_p->ghost_var_p;

    delete_ghost_block(global_var_p, ghost_var_p->prev_x, ghost_var_p->prev_ghost_y);
    int overlap_check_for_ghost_after = find_y_for_ghost_block(global_var_p);
    make_ghost_block(global_var_p, block_var_p->x, block_var_p->y + overlap_check_for_ghost_after);
}
void init_func(global_variable_t* global_var_p)
{
    block_variable_t* block_var_p = global_var_p->block_var_p;
    ghost_variable_t* ghost_var_p = global_var_p->ghost_var_p;
    //---------------------------
     ghost_var_p = &ghost_var;
     block_var_p = &block_var;
    //---------------------------

     block_var_p->x = 3;
     block_var_p->y = 1;

     block_var_p->count = 0;
     block_var_p->rotate = 0;
     block_var_p->which_block = 0;
     block_var_p->total_score = 0;
     block_var_p->preview_block_num = 1;
     block_var_p->overlap_check_for_ghost = 1;
}
void main()
{
    global_variable_t* global_var_p = &global_var;
    global_var_p->block_var_p = &block_var;
    global_var_p->ghost_var_p = &ghost_var;
    //
    block_variable_t* block_var_p = global_var_p->block_var_p;
    ghost_variable_t* ghost_var_p = global_var_p->ghost_var_p;
    // --------------------------------
    //point_func();
    //pointer_func_1();
    // --------------------------------
    init_func(global_var_p);
    // --------------------------------
    make_background();
    make_background_value();
    preview_block(global_var_p);
    calculate_score(0);
    // --------------------------------
    make_block(global_var_p);
    ghost_block(global_var_p);


    while (1)
    {
        //-------------------------------------------------
        if (_kbhit())
        {
            char key = _getch();

            if (key == 'a')
            {
                int overlap_count = overlap_check(global_var_p, block_var_p->x - 1, block_var_p->y);
                if (overlap_count == 0)
                {
                    delete_block(global_var_p);
                    global_var_p->block_var_p->x--;
                    ghost_block(global_var_p);
                    make_block(global_var_p);
                }
            }
            else if (key == 'd')
            {
                int overlap_count = overlap_check(global_var_p, block_var_p->x + 1, block_var_p->y);
                if (overlap_count == 0)
                {
                    delete_block(global_var_p);
                    global_var_p->block_var_p->x++;
                    ghost_block(global_var_p);
                    make_block(global_var_p);
                }
            }
            else if (key == 's')
            {
                int overlap_count = overlap_check(global_var_p, block_var_p->x, block_var_p->y + 1);
                if (overlap_count == 0)
                {
                    delete_block(global_var_p);
                    global_var_p->block_var_p->y++;
                    make_block(global_var_p);
                }
            }

            else if (key == 'r')
            {
                int overlap_count = overlap_check_rotate(global_var_p, block_var_p->x, block_var_p->y + 1, block_var_p->rotate);
                if (overlap_count == 0)
                {
                    delete_block(global_var_p);

                    global_var_p->block_var_p->rotate++;
                    if (global_var_p->block_var_p->rotate == 4)
                    {
                        global_var_p->block_var_p->rotate = 0;
                    }

                    ghost_block(global_var_p);
                    make_block(global_var_p);
                }
            }



            else if (key == ' ')
            {
                while (1)
                {
                    int overlap_count = overlap_check(global_var_p, block_var_p->x, block_var_p->y + 1);
                    if (overlap_count == 0)
                    {
                        delete_block(global_var_p);
                        global_var_p->block_var_p->y++;
                        make_block(global_var_p);
                    }
                    else
                    {
                        break;
                    }

                    Sleep(10);
                }
            }



            else if (key == 'i')
            {
                // 제일 밑에 있는 줄을 임의로 채운다.
                // 그리고 기존의 블락들은 한 줄씩 위로 올린다.

                insert_line();
            }
        }


        //------------------------------------------------
        if (global_var_p->block_var_p->count == 30) //10 ms * 100 = 1000 ms 
        {
            global_var_p->block_var_p->count = 0;
            //----------------------------------
            int overlap_count = overlap_check(global_var_p, block_var_p->x, block_var_p->y+1); // 임시로 아래쪽(y+1)을 overlap이 있는지 체크한다.
            if (overlap_count == 0) // 아래쪽이 overlap이 없을 때 블락을 지우고 그린다.
            {
                delete_block(global_var_p);
                global_var_p->block_var_p->y++;
                make_block(global_var_p);
            }

            else // 블락이 바닥에 닿았을 때 블락을 새로 내린다.
            {
                //-----------------------------
                insert_block(global_var_p);     // background 에 블락값을 넣는다.
                make_background_value();     // background 값을 출력한다.
                //-----------------------------
                // 각 라인에 체크하여 10개가 찼으면 그 줄을 지우고 내린다.
                for (int k = 1; k < 21; k++)
                {
                    line_check(global_var_p, k);     // k번 줄이 모두 찼는지 체크하고, 모두 찼으면 (k-1)줄을 k줄로 내린다.
                }
                //-----------------------------
                // 새로 내리기 위한 초기화 작업.
                global_var_p->block_var_p->x = 3;
                global_var_p->block_var_p->y = 1;
                global_var_p->block_var_p->rotate = 0;
                //----------------------------------------
                // preview block과 현재 block의 인덱스 값을 생성한다.
                global_var_p->block_var_p->which_block = global_var_p->block_var_p->preview_block_num;

                global_var_p->block_var_p->preview_block_num++;
                if (global_var_p->block_var_p->preview_block_num == block_num_counting)
                {
                    global_var_p->block_var_p->preview_block_num = 0;
                }
                preview_block(global_var_p);
                //--------------------------------
                // 바닥에 닿았을 때 바로 블락을 만든다.
                make_block(global_var_p);

                // 바닥에 닿았을 때 바로 ghost block을 만든다.
                int overlap_check_for_ghost_after = find_y_for_ghost_block(global_var_p);
                make_ghost_block(global_var_p, block_var_p->x, block_var_p->y + overlap_check_for_ghost_after);
            }
            //----------------------------------
        }
        //----------------------------------
        global_var_p->block_var_p->count++;
        Sleep(10);
        //----------------------------------
    }



}