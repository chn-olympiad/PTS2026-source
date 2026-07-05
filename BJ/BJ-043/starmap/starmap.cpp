#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    srand(time(0));
}

const int maxn=505;
int g[maxn][maxn],org[maxn][maxn],chs[maxn];
void starmap(int n, int m, int k, int p,vector<int> u,vector<int> v) {
    int ans=m;
    vector<vector<int> > opt,curopt;
    opt.clear(),curopt.clear();

    for (int i=1;i<=n;i++) for (int j=1;j<=n;j++) org[i][j]=0;
    for (int i=0;i<m;i++){
        org[u[i]][v[i]]=org[v[i]][u[i]]=1;
    }
    for (int i=1;i<=n;i++) chs[i]=0;
    for (int i=1;i<=k;i++) chs[i]=1;

    int lim=max(100,(int)1e7/(k*k*p));
    for (int T=1;T<=lim && ans<(n-1)*n/2;T++){
        for (int i=1;i<=n;i++) for (int j=1;j<=n;j++) g[i][j]=org[i][j];
        int curm=m; curopt.clear();
        for (int i=1;i<=p;i++){
            vector<int> nw; nw.clear();
            random_shuffle(chs+1,chs+n+1);
            for (int j=1;j<=n;j++) if (chs[j]) nw.push_back(j);
            for (int j=0;j<k;j++){
                for (int l=j+1;l<k;l++){
                    int U=nw[j],V=nw[l];
                    if(g[U][V]){
                        curm--;
                        g[U][V]=g[V][U]=0;
                    }else{
                        curm++;
                        g[V][U]=g[U][V]=1;
                    }
                }
            }

            curopt.push_back(nw);
            if (curm>ans){
                ans=curm;
                opt=curopt;
            }
        }
    }

    report(ans);
    //printf("!%d\n",ans);
    for (int i=0;i<opt.size();i++) invert(opt[i]);
}
/*
int main(){
    freopen("data.in","r",stdin);
    int C,T;cin>>C>>T;
    init(C,T);vector<int> u,v;
    while (T--){
        int n,m,k,p;
        u.clear(),v.clear();
        cin>>n>>m>>k>>p;
        for (int i=1,x,y;i<=m;i++){
            cin>>x>>y;
            u.push_back(x),v.push_back(y);
        }
        starmap(n,m,k,p,u,v);
    }
}
*/
