#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N=500+5;
bitset<N> e[N],tmp;
int id[N],cnt;
vector<int> V[N];
void init(int c, int t) {
    return;
}
mt19937 rng(time(0));
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    for(int i=1;i<=n;i++)e[i].reset();
    for(int i=0;i<m;i++)
    e[u[i]][v[i]]=e[v[i]][u[i]]=1;
    int T=5000000/n,ss=0;
    if(k==2){
        report(n*(n-1)/2);
        for(int i=1;i<=n;i++)
        for(int j=i+1;j<=n;j++)
        if(!e[i][j])invert({i,j});
        return;
    }
    for(int i=1;i<=n;i++)
    ss+=e[i].count();
    int now=ss;//cout<<ss/2<<" ";
    while(T--){
        for(int i=1;i<=n;i++)id[i]=i;
        shuffle(id+1,id+n+1,rng);tmp.reset();
        for(int i=1;i<=k;i++)tmp[id[i]]=1;
        for(int i=1;i<=k;i++){
            int u=id[i];
            now-=e[u].count();
            tmp[u]=0;e[u]^=tmp;tmp[u]=1;
            now+=e[u].count();
        }
        ss=max(ss,now);
    }
    for(int i=1;i<=n;i++)e[i].reset();
    //cout<<ss/2<<" sfsdfsd\n";
    report(ss/2);
}
//g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static