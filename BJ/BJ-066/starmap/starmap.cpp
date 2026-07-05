#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
#define pb push_back
const int MAXN=510;
int ID,n,k,P,a[MAXN][MAXN],d[MAXN];
void add(vector<int>G){
    P--;
    if(!P)return;
    invert(G);
}
void init(int c, int t) {
    ID=c;
    return;
}
void slv2(){
    report(n*(n-1)/2);
    for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)if(!a[i][j])add({i,j}),a[i][j]^=1,a[j][i]^=1;
}
void slv3(){
    for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)a[i][j]^=1,a[j][i]^=1,d[i]+=a[i][j],d[j]+=a[i][j];
    int ans=0;
    for(int i=1;i<=n;i++)if(d[i]&1)ans++;
    ans=n*(n-1)/2-ans/2;
    report(ans);
    for(int i=1;i<=n;i++){
        for(int x=1;x<=n;x++)if(a[i][x])for(int y=x+1;y<=n;y++)if(a[i][y]){
            add({i,x,y});
            a[i][x]^=1,a[i][y]^=1,a[x][y]^=1,a[x][i]^=1,a[y][i]^=1,a[y][x]^=1;
            x=y;
            break;
        }
    }
}
int I[MAXN];
bool cmp(int x,int y){return d[x]>d[y];}
void slv0(){
    for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)a[i][j]^=1,a[j][i]^=1,d[i]+=a[i][j],d[j]+=a[i][j];
    int ans=0;
    for(int i=1;i<=n;i++)if(d[i]&1)ans++;
    ans=n*(n-1)/2-ans/2;
    if(k&1)report(ans);
    else report(n*(n-1)/2);
    return;
    for(int i=1;i<=n;i++){
        for(int x=1;x<=n;x++)if(a[i][x])for(int y=x+1;y<=n;y++)if(a[i][y]){
            add({i,x,y});
            a[i][x]^=1,a[i][y]^=1,a[x][y]^=1,a[x][i]^=1,a[y][i]^=1,a[y][x]^=1;
            x=y+1;
            break;
        }
    }
}
void starmap(int _n,int m,int _k,int _p,vector<int> u,vector<int> v) {P=_p;n=_n,k=_k;
    for(int i=0;i<m;i++)a[u[i]][v[i]]=a[v[i]][u[i]]=1;
    if(k==2)slv2();
    else if(k==3)slv3();
    else 
    slv0();
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)a[i][j]=0,d[i]=0;
}
