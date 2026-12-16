#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

const int Cell_number=401;

vector<int> Make_binary(int n){
    vector<int> binary_rule(8,0);
    for(int i=7;i>=0;i--){
       binary_rule[i]=n%2;
       n/=2;
    } 
    return binary_rule;
}

int Nextstate(int left,int center,int right,vector<int> &binary_rule){
    int k=left*4+center*2+right;
    return binary_rule[7-k];
}

int main(void){
    vector<int> Cell(Cell_number,0);
    Cell[Cell_number/2]=1;
    
    int n;
    cin>>n;

    vector<int> binary_rule=Make_binary(n);
    string filename = "rule" + to_string(n) + ".txt";
    ofstream fout(filename);

    if(!fout){
        cout<<"Cannot open file"<<endl;
        return 1;
    }

    int left,center,right;
    for(int t=0;t<200;t++){
        for(int i=0;i<Cell_number;i++) {
            if(Cell[i]==0) {
                fout<<' ';
            }
            else{
                fout<<'#';
            }
        }
        fout<<endl;

        vector<int> Next_Cell(Cell_number,0);

        for(int i=0;i<Cell_number;i++){
            if(i==0){
                left=Cell[Cell_number-1];
                center=Cell[i];
                right=Cell[i+1];
            }
            else if(i==Cell_number-1){
                left=Cell[i-1];
                center=Cell[i];
                right=Cell[0];
            }
            else{
                left=Cell[i-1];
                center=Cell[i];
                right=Cell[i+1];
            }
            Next_Cell[i]=Nextstate(left, center, right, binary_rule);
        }
        Cell=Next_Cell;
    }

    fout.close();
            
    return 0;
}