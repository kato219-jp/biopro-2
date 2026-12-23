#include <iostream>
#include <vector>
#include <random>
#include <cmath>
#include <fstream>

using namespace std;
enum State{
    S=0,I,R
};
vector<vector<int>> Board(50,vector<int>(50,S));
const double B=0.3;
const double C=0.05; 

int Nextstate(int x,int y,vector<vector<int>> &Board,
    mt19937& mt, uniform_real_distribution<>& dist){
   
    int Count_I=0;
    for(int i=x-1;i<=x+1;i++){
        for(int j=y-1;j<=y+1;j++){
            if(i<0 || i>=50 || j<0 || j>=50){
                continue;
            }
            if(!(i==x && j==y) && Board[i][j]==I){
                Count_I++;
            }
        }
    }

    double P=dist(mt);
    if(Board[x][y]==R){
        return R;
    }
    if(Board[x][y]==S){
        if(P<1-pow((1-B),Count_I)){
            return I;
        }else{
            return S;
        }
    }
    if(Board[x][y]==I){
        if(P<C){
            return R;
        }else{
            return I;
        }
    }
}

int main(void){
    vector<vector<int>> Next_Board(50, vector<int>(50, S));
    
    ofstream fout("SIR rate.csv");//fileの作成
    fout<<"Step,S(%),I(%),R(%)"<<endl;

    random_device rnd;
    mt19937 mt(rnd());
    uniform_int_distribution<>dist(0,49);
    uniform_real_distribution<>dist2(0.0,1.0);

    Board[dist(mt)][dist(mt)]=I;
    int Count_I=1;
    while(Count_I!=2){
        int x=dist(mt);
        int y=dist(mt);
        if(Board[y][x]!=I){
            Board[y][x]=I;
            Count_I++;
        }
    }//初期盤面にIが2個あれば次に進む
    int Count_S=2500-Count_I;
    int Count_R=0;

    int Step=0;
    cout<<"ステップ:"<<Step<<endl;
    for(int i=0;i<50;i++){
        for(int j=0;j<50;j++){
            if(Board[i][j]==S){  
                cout<<S;
            }
            else if(Board[i][j]==I){
                    cout<<I;
            }else{
                    cout<<R;
            }
        }
        cout<<endl;
    }//初期盤面の表示
    fout<<Step<<","
     <<static_cast<double>(Count_S)/2500*100<<","
     <<static_cast<double>(Count_I)/2500*100<<","
     <<static_cast<double>(Count_R)/2500*100
     <<endl;//初期盤面の割合をファイルに入力
    
    while(Count_I!=0){//Iが0個になったら終了
        for(int i=0;i<50;i++){
            for(int j=0;j<50;j++){
                Next_Board[i][j]=Nextstate(i,j,Board,mt,dist2);//各マスに次の状態をセット
            }
        }
        Board=Next_Board;

        Step++;
        cout<<"ステップ:"<<Step<<endl;
        Count_I=0;
        Count_S=0;
        Count_R=0;//それぞれの初期化
        for(int i=0;i<50;i++){
            for(int j=0;j<50;j++){
                if(Board[i][j]==I){
                    Count_I++;
                    cout<<I;
                }
                else if(Board[i][j]==S){
                    Count_S++;
                    cout<<S;
                }else{
                    Count_R++;
                    cout<<R;
                }
            }
            cout<<endl;
        }
        cout<<"割合"<<endl;
        cout<<"S:"<<static_cast<double>(Count_S)/2500*100<<endl;
        cout<<"I:"<<static_cast<double>(Count_I)/2500*100<<endl;
        cout<<"R:"<<static_cast<double>(Count_R)/2500*100<<endl;//各割合の表示
        
        fout<<Step<<","
        <<static_cast<double>(Count_S)/2500*100<<","
        <<static_cast<double>(Count_I)/2500*100<<","
        <<static_cast<double>(Count_R)/2500*100
        <<endl;//ファイルに出力
    }   
    fout.close();
    return 0;
}