#include<bits/stdc++.h>
#include "starmap.h"
#define eb emplace_back
#define rg(x) x.begin(),x.end()
#define pii pair<int,int>
#define per(i,a,b) for(int i=(a);i>=(b);i--)
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
using namespace std;

void init(int c, int t){

}
void inv(vector<int> vt){
    for(int &x:vt) x++;
    invert(vt);
}
const int N=510;
int g[N][N],gg[N][N],d[N];
int ff(int x){return x?-1:1;}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
    rep(i,0,n-1)rep(j,0,n-1) g[i][j]=0,d[i]=0;
    rep(i,0,m-1) g[u[i]-1][v[i]-1]=g[v[i]-1][u[i]-1]=1,d[u[i]-1]++,d[v[i]-1]++;
    int mx=m;
    vector<int> vt;
    vector<vector<int>> h;
    if(k==2){
        report(n*(n-1)/2);
        rep(i,0,n-1)rep(j,i+1,n-1)if(!g[i][j]) inv(vector<int>{i,j});
        return;
    }
    if(k==3){
        while(1){
            int fl=0;
            rep(i,0,n-1)rep(j,i+1,n-1)rep(k,j+1,n-1){
                int c=m+ff(g[i][j])+ff(g[i][k])+ff(g[j][k]);
                if(c>m) g[i][j]^=1,g[i][k]^=1,g[j][k]^=1,h.eb(vector<int>{i,j,k}),fl=1,m=c;
            }
            if(!fl) break;
        }
        report(m);
        for(auto v:h) inv(v);
        return;
    }
    
}
// signed main(){
//     ios::sync_with_stdio(0);cin.tie(0),cout.tie(0);
//     vector<int> v=perm(6);
//     for(int x:v) cerr<<x<<' ';
//     return 0;
// }
