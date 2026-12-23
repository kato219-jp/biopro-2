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
        return 1;
    }
    else if(Board[x][y]==1 && (Count_1==2 || Count_1==3)){
        return 1;
    }
    else{
        return 0;
    }
}

int main(void){
    int n;
    cout<<"モードを選択してください"<<endl;
    cout<<"1：ブリンカー　2：グライダー"<<endl;
    cin>>n;
    bool x=false;
    
    while(!x){
        if(n==1){
            Board[5][4]=1;
            Board[5][5]=1;
            Board[5][6]=1;
            x=true;
        }else if(n==2){
            Board[0][1]=1;
            Board[1][2]=1;
            Board[2][0]=1;
            Board[2][1]=1;
            Board[2][2]=1;
            x=true;
        }else{
            cout<<"もう一度数字を選択してください"<<endl;
            cout<<"1：ブリンカー　2：グライダー"<<endl;
            cin>>n;
        }
    }
    

    vector<vector<int>> Next_Board(20, vector<int>(20, 0));
    for(int t=0;t<100;t++){
        system("clear");
        for(int i=0;i<20;i++){
            for(int j=0;j<20;j++){
                Next_Board[i][j]=Nextstate(i,j,Board);
            }
        }
        Board=Next_Board;

        for(int i=0;i<20;i++){
            for(int j=0;j<20;j++){
                if(Board[i][j]==1){
                    cout<<"#";
                }
                else{
                    cout<<" ";
                }
            }
            cout<<endl;
        }
        usleep(100000); 
    }   
    return 0;
}