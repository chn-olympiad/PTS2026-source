//TeamA$2026SX_Day2*AC~
#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
void init(int c, int t){return;}
const int N=550;
int g[N][N];
void starmap(int n, int m, int k, int p,
std::vector<int> u,std::vector<int> v){
    for(int i=1;i<=n;i++)
        for(int j=i;j<=n;j++)
            g[i][j]=0;
    for(int i=0;i<m;i++)
        g[u[i]][v[i]]=1;
    if(k==2){
        report(n*(n-1)/2);
        for(int i=1;i<=n;i++)
            for(int j=i+1;j<=n;j++)
                if(!g[i][j])
                    invert(vector<int>{i,j});
        return;
    }
    k=k*(k-1)/2;
    report(n*(n-1)/2-(n*(n-1)/2-u.size())%k);
    return;
}
//g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static