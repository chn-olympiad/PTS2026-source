#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
int id,d[510],cnt,to[153],bsc,mpp[20][20],lim;
bool mp[510][510],mp2[510][510],vis[153];
vector<int> ret;
vector<int> t,ind[48700];
bitset<153> bs[153],cp[153],x,y,tgt;
void init(int c,int t) {
    id=c;
}
void dfs(int n,int p,int r) {
    if (!r) {
        ind[++cnt]=t;
        return;
    }
    for (int i=p;i<=n;++i) {
        t.push_back(i);
        dfs(n,i+1,r-1);
        t.pop_back();
    }
}
inline int F(int x,int y) {
    if (x<y) return mpp[x][y];
    return mpp[y][x];
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v) {
    if (id<=4) {
        lim=n*(n-1)/2;
        memset(vis,0,lim);
        tgt.reset();
        for (int i=0;i<lim;++i) tgt.set(i);
        cnt=0;
        for (int i=1;i<n;++i) for (int j=i+1;j<=n;++j) mpp[i][j]=cnt++;
        if (k%4==0) {
            if ((n*(n-1)/2-m)%2) tgt.reset(0);
        }
        else if (k%2) {
            memset(d+1,0,n<<2);
            for (int i=0;i<m;++i) ++d[u[i]],++d[v[i]];
            ret.clear();
            for (int i=1;i<=n;++i) if ((n-1-d[i])%2) ret.push_back(i);
            cnt=ret.size();
            for (int i=0;i<cnt;i+=2) tgt.reset(mpp[ret[i]][ret[i+1]]);
            if (k%4==1&&(n*(n-1)/2-cnt/2-m)%2) {
                if (cnt) {
                    tgt.set(mpp[ret[0]][ret[1]]);
                    cnt=1;
                    while (cnt==ret[0]||cnt==ret[1]) ++cnt;
                    tgt.reset(F(cnt,ret[0]));
                    tgt.reset(F(cnt,ret[1]));
                }
                else {
                    tgt.reset(mpp[1][2]);
                    tgt.reset(mpp[1][3]);
                    tgt.reset(mpp[2][3]);
                }
            }
        }
        cnt=0;
        dfs(n,1,k);
        bsc=0;
        for (int i=1;i<=cnt;++i) {
            x.reset();
            for (int t1=0;t1<k-1;++t1) for (int t2=t1+1;t2<k;++t2) x.set(mpp[ind[i][t1]][ind[i][t2]]);
            y.reset();
            for (int j=lim-1;~j;--j) if (x.test(j)) if (vis[j]) x^=bs[j],y^=cp[j];
            else {
                vis[j]=1;
                bs[j]=x;
                cp[j]=y;
                to[bsc]=i;
                cp[j].set(bsc++);
                break;
            }
        }
        x.reset();
        for (int i=0;i<m;++i) x.set(mpp[u[i]][v[i]]);
        y.reset();
        for (int i=lim-1;~i;--i) if (x.test(i)!=tgt.test(i)) x^=bs[i],y^=cp[i];
        report(x.count());
        for (int i=0;i<lim;++i) if (y.test(i)) invert(ind[to[i]]);
        return;
    }
    if (k%4==0) report(n*(n-1)/2-((n*(n-1)/2-m)%2));
    else if (k%4==2) report(n*(n-1)/2);
    else {
        memset(d+1,0,n<<2);
        for (int i=0;i<m;++i) ++d[u[i]],++d[v[i]];
        cnt=0;
        for (int i=1;i<=n;++i) cnt+=(n-1-d[i])%2;
        if (k%4==3) report(n*(n-1)/2-cnt/2);
        else report(n*(n-1)/2-cnt/2-((n*(n-1)/2-cnt/2-m)%2)*(cnt?1:3));
    }
    if (id>=5&&id<=7) {
        ret.clear();
        for (int i=1;i<=n;++i) if ((n-1-d[i])%2) ret.push_back(i);
        cnt=ret.size();
        for (int i=1;i<n;++i) for (int j=i+1;j<=n;++j) mp[i][j]=0;
        for (int i=0;i<m;++i) mp[u[i]][v[i]]=1;
        for (int i=1;i<n;++i) for (int j=i+1;j<=n;++j) mp2[i][j]=1;
        for (int i=0;i<cnt;i+=2) mp2[ret[i]][ret[i+1]]=0;
        for (int i=2;i<n;++i) for (int j=i+1;j<=n;++j) if (mp[i][j]!=mp2[i][j]) invert({1,i,j});
    }
}