#include <bits/stdc++.h>
using namespace std;
ifstream fin1("industry.out");
ifstream fin2("industry12.ans");
int main(){
    int q=2000,x,y;
    for(int i=1;i<=q;i++){
        fin1>>x; fin2>>y;
        if(x!=-1 && x!=y){
            cout<<"NO!\n";
            return 0;
        }
    }
    cout<<"YES\n";
    
}