#include<bits/stdc++.h>
using namespace std;
mt19937 rnd(time(0));
int id[100100];
int main(){
    cout<<0<<" "<<10<<"\n";
    int T=10;
    while(T--){
        int n=rnd()%1+1;
        cout<<n<<"\n";
        for (int i=0;i<n;i++)
        id[i]=i;
        shuffle(id,id+n,rnd);
        for (int i=0;i<n;i++)
        cout<<id[i]<<" ";cout<<"\n";
    }
}