#include <bits/stdc++.h>
#define pb push_back
#include "starmap.h"
using namespace std;

void init(int c, int t) {
    return;
}

namespace qwqwq {
    const int N=505;
    bool ok[N][N]; bool cv[N];
    int ww[N],ps[N];
    bool cmp(const int x,const int y) { return ww[x]<ww[y]; }
    int f[71][1300][71];
    int F[N][N],G[N][N][4]; bool vis[N][N];
    typedef pair<int,int> pii;
    typedef pair<int,pii> pr;
    priority_queue<pr,vector<pr>,greater<pr> > qq;

    void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
        memset(ok,false,sizeof ok);
        for(int i=0;i<m;++i) ok[u[i]][v[i]]=ok[v[i]][u[i]]=true;
        if(k==2) {
            report(n*(n-1)/2);
            for(int i=1;i<=n;++i) for(int j=i+1;j<=n;++j) if(!ok[i][j]) invert((vector<int>){i,j});
            return ;
        }
        if(k==3) {
            int mx=0,p=0;
            for(int i=1;i<=n;++i) {
                memset(cv,false,sizeof cv);
                for(int j=1;j<=n;++j) cv[j]=ok[i][j];
                for(int j=1;j<=n;++j) {
                    for(int k=j+1;k<=n;++k) if(i!=j && i!=k && !ok[j][k]) cv[j]=!cv[j],cv[k]=!cv[k]; 
                }
                int ts=(n-1)*(n-2)/2;
                int aa=0,bb=0;
                for(int j=1;j<=n;++j) if(i!=j) {
                    if(cv[j]) ++aa; else ++bb;
                }
                mx=max(mx,ts+aa+bb/2);
                if(mx==ts+aa+bb/2) p=i;
            } 
            report(mx);
            memset(cv,false,sizeof cv);
            for(int j=1;j<=n;++j) cv[j]=ok[p][j];
            for(int j=1;j<=n;++j) {
                for(int k=j+1;k<=n;++k) if(p!=j && p!=k && !ok[j][k]) cv[j]=!cv[j],cv[k]=!cv[k],invert((vector<int>){p,j,k}); 
            }
            int o=-1;
            for(int i=1;i<=n;++i) {
                if(i!=p && !cv[i]) {
                    if(~o) invert((vector<int>){p,o,i}),o=-1;
                    else o=i;
                }
            }
            return ;
        }
        memset(G,-1,sizeof G);
        // memset(F,-1,sizeof F);
        // F[0][0][0]=F[0][0][1]=0;
        for(int i=0;i<=n;++i) for(int j=i;j<=n;++j) F[i][j]=i,qq.push((pr){i,(pii){i,j}});
        memset(vis,false,sizeof vis);
        for(;!qq.empty();) {
            int xx=qq.top().second.first,yy=qq.top().second.second;
            qq.pop(); if(vis[xx][yy]) continue;
            vis[xx][yy]=true;
            for(int i=0;i<=xx && i<=k-1;++i) {
                int j=k-1-i; if(j>yy) continue;
                int tx=xx-i+j,ty=yy-j+i;
                if(F[tx][ty]>F[xx][yy]) {
                    G[tx][ty][0]=xx,G[tx][ty][1]=yy;G[tx][ty][2]=i,G[tx][ty][3]=j;
                    F[tx][ty]=F[xx][yy]; qq.push((pr){F[xx][yy],(pii){tx,ty}});
                }
            }
        }
        vector<vector<int> > anss; anss.clear();
        for(int i=1;i<=n-k-1;++i) {
            int xx=0,yy=0;
            for(int j=i+1;j<=n;++j) if(ok[i][j]) ++yy; else ++xx;
            for(;~G[xx][yy][0];) {
                int a1=G[xx][yy][2],b1=G[xx][yy][3];
                vector<int> vv; vv.clear();
                vv.pb(i);
                for(int j=i+1;j<=n;++j) {
                    if(!ok[i][j]) { if(a1) --a1,vv.pb(j); }
                    else if(b1) --b1,vv.pb(j);
                }
                anss.pb(vv);
                for(int j=0;j<vv.size();++j) for(int kk=0;kk<vv.size();++kk) if(j!=kk) ok[vv[j]][vv[kk]]=!ok[vv[j]][vv[kk]];
                int tx=G[xx][yy][0],ty=G[xx][yy][1];
                xx=tx,yy=ty;
            }
        }
        int kqk=0;
        for(int i=n-k;i<=n;++i) for(int j=i+1;j<=n;++j) if(ok[i][j]) --kqk; else ++kqk;
        int sum=max(kqk,0);
        for(int i=1;i<=n;++i) for(int j=i+1;j<=n;++j) if(ok[i][j]) ++sum;
        report(sum);
        return ;
        int qwq=0,cc=0;
        for(int i=k;i<=n;++i) {
            for(int j=i+1;j<=n;++j) {
                if(!ok[i][j]) { 
                    ok[i][j]=true; ++cc;
                    qwq=!qwq;
                    for(int l=1;l<=k-1;++l) ok[i][l]=!ok[i][l],ok[l][i]=!ok[l][i];
                } else ++cc;
            }
        }
        if(qwq) {
            for(int l=1;l<=k-1;++l) for(int p=l+1;p<=k-1;++p) {
                ok[p][l]=!ok[p][l]; ok[l][p]=!ok[l][p];
            }
        }
        int cnt=0,mx=0;
        for(int i=1;i<=n;++i) for(int j=i+1;j<=n;++j) if(ok[i][j]) ++cnt;
        mx=cnt; int s=0; memset(ww,0,sizeof ww);
        for(int i=k;i<=n;++i) for(int j=1;j<=k-1;++j) if(!ok[i][j]) ++ww[i]; else --ww[i];
        memset(f,0xe0,sizeof f);
        f[k-1][0][0]=cc;
        for(int i=k,ss=0;i<=n;++i,ss+=n-k+1) {
            for(int j=0;j<=ss;++j) for(int l=0;l<=j && l<=n;++l) {
                for(int p=0;p<=n-k+1;++p) f[i][j+p][max(l,p)]=max(f[i][j+p][max(l,p)],f[i-1][j][l]+(p&1?ww[i]:0)-p);
            }
        }
        int ans=0;
        int kk=0;
        for(int i=1;i<k;++i) for(int j=i+1;j<k;++j) if(ok[i][j]) --kk; else ++kk;
        for(int i=0;i<=n*n;i+=2) for(int j=0;j<=n;++j) if(j*2<=i) ans=max(ans,f[n][i][j]+(i&2?kk:0));
        report(ans);
    }
};

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    qwqwq::starmap(n,m,k,p,u,v);
}
