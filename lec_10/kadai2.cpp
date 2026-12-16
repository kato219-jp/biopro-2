#include <iostream>
#include <vector>
#include <unistd.h>
using namespace std;

vector<vector<int>> Board(20,vector<int>(20,0));

int Nextstate(int x,int y,vector<vector<int>> &Board){
    int Count_1=0;
    for(int i=x-1;i<=x+1;i++){
        for(int j=y-1;j<=y+1;j++){
            if(i<0 || i>=20 || j<0 || j>=20){
                continue;
            }
            if(!(i==x && j==y) && Board[i][j]==1){
                Count_1++;
            }
        }
    }

    if(Board[x][y]==0 && Count_1==3){
        return 0;
    }
    else if(Board[x][y]==1 && (Count_1==2 || Count_1==3)){
        return 1;
    }
    else{
        return 0;
    }
}

int main(void){
Board[5][4]=1;
Board[5][5]=1;
Board[5][6]=1;
    for(int t=0;t<100;t++){
        for(int i=0;i<20;i++){
            for(int j=0;j<20;j++){
                Board[i][j]=Nextstate(i,j,Board);
                cout<<Board[i][j];
            }
        cout<<endl;
        }
    usleep(100000);
    system("clear");
    }

    
    return 0;
}//まだ途中の段階です