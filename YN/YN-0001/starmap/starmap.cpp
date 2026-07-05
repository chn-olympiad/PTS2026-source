#include<bits/stdc++.h>
#include "starmap.h"
#define INF 0x3f3f3f3f
typedef long long ll;
using namespace std;
const int N=5e5+5;
const int M=505;
int C,T,res,cha[N],e[M][M];
void init(int c, int t) {
    C=c,T=t;
    return;
}
void NOI(){
	int RP=1;
	while(1) RP++;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    for(int i=0;i<m;i++) e[u[i]][v[i]]=e[v[i]][u[i]]=1;
    if(k==2) {
        report(n*(n-1)/2);
        for(int i=1;i<=n;i++) {
            for(int j=i+1;j<=n;j++) if(!e[i][j]) invert(vector<int>{i,j});
        }
        return ;
    }
    for(int i=0;i<(1<<m);i++) {
        int cnt=0;
        for(int j=1;j<=n;j++) if((i>>(j-1))&1) cnt++;
        if(cnt!=k) continue;
    }
    report(n*(n-1)/2);
}
