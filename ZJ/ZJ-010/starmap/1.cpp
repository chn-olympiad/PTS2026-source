#include<bits/stdc++.h>
using namespace std;
bool vis[505];
mt19937 rd(random_device{}());
int main(){
    int ret=0,N=70,r=0;
    while(ret<N){
        int x=rd()%N+1;r++;
        if(!vis[x]) vis[x]=1,ret++;
    }
    cout<<r<<'\n';
}