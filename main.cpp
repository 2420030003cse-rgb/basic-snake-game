#include<iostream>
#include<conio.h>
#include<windows.h>
#include<deque>
using namespace std;

const int width=100;
const int height=10;

deque<pair<int,int>> snake; //deque to represent the snake's body


int dir=3;
int fh=5;
int fw=5;
int score=0;

bool gameover=false;

void drawboard(){
    system("cls"); //clear the console
    for(int i=0;i<height;i++){
        for(int j=0;j<width;j++){
            if(i==0 || i==height-1 || j==0 || j==width-1){
                cout<<"#";
            }
            else if(i==fh && j==fw){
            cout<<"*";  // food
            }
            else{
                bool isSnake=false;
                for(auto s:snake){
                    if(s.first==i && s.second==j){
                        cout<<"O";
                        isSnake=true;
                        break;
                    }
                }
                if(!isSnake){
                    cout<<" ";
                }
            }
        }
        cout<<endl;
    }
    cout << "Score: " << score << endl;
}
void input(){
    if(_kbhit()){
        char key=_getch();
        if(key=='w') dir=0;
        else if(key=='s') dir=1;
        else if(key=='a') dir=2;
        else if(key=='d') dir=3;
        if(key=='q') gameover=true; //quit the game
    }
}
void update(){
    pair<int,int> head=snake.front(); //get current head position


    if(dir==0) head.first--; //move up
    if(dir==1) head.first++; //move down
    if(dir==2) head.second--; //move left
    if(dir==3) head.second++; //move right

    snake.push_front(head); //add new head position
   

    if(head.first<=0 || head.first>=height-1 || head.second<=0 || head.second>=width-1){
        gameover=true; //game over if snake hits the wall
    }
    // if snake reaches food
    if(head.first==fh && head.second==fw){
    score++;
    fh = rand() % (height-2) + 1;
    fw = rand() % (width-2) + 1;
    }
    else{
        snake.pop_back(); //remove tail if not eating food
}
}
int main()
{
    snake.push_front({5,50}); //initial position of the snake
    while(!gameover){
        drawboard();
        input();
        update();
        Sleep(200); //delay for smoother gameplay
        
    }
    cout<<"Game Over!"<<endl;
    return 0;
}