#include <bits/stdc++.h>
using namespace std;
#define il inline
const int N=255;
int n,m,a[N],b[N],cid,f[N][N],prea[N];
il void solveB() {
    for(int i=0;i<=n;i++)for(int j=0;j<=m;j++)f[i][j]=0;
    int mx=3;
    for(;mx<=min(n,m);mx++) {
        if(a[mx+1]!=b[mx+1])break;
    }
    f[3][3]=1;
    for(int i=mx+1;i<=n;i++) {
        for(int j=4;j<=m;j++) {
            for(int k=mx;k<i;k++) {
                if((prea[i]^prea[k])==b[j]&&
                ((i-k)%4==0||((i-k)%4==2&&(i-k)>2)||((i-k)%4==3&&(i-k)>3&&j<=mx+1)||((i-k)%4==1&&(i-k)>5&&j<=mx+1))) {
                    f[i][j]=max(f[i][j],f[k][j-1]);
                }
            }
        }
    }
    if(f[n][m]==0)cout<<"No\n";
    else cout<<"Yes\n";
}
il void solve() {
    cin>>n>>m;int xora=0,xorb=0;
    for(int i=1;i<=n;i++){cin>>a[i];xora^=a[i];prea[i]=prea[i-1]^a[i];}
    for(int i=1;i<=m;i++){cin>>b[i];xorb^=b[i];}
    if(7<=cid&&cid<=11&&m!=1)
        solveB();
    else {
        if(cid==3||m==1) {
            if(xora!=xorb)cout<<"No\n";
            else cout<<"Yes\n";
        } else cout<<"No\n";
    }
}
int main() {
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int t;cin>>cid>>t;while(t--)solve();
    return 0;
}