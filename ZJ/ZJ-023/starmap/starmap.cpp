#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
const int N=510;
int nn,lim,deg[N];
bool edge[N][N];
vector<vector<short> > ans;
void f(int x,int y)
{
    edge[x][y]^=1;
    edge[y][x]^=1;
    return ;
}
void solve(short a,short b,short c,short d)
{
    vector<short> now;
    for(int i=1;i<=nn&&now.size()<lim-2;i++) if(i!=a&&i!=b&&i!=c&&i!=d) now.push_back(i);
    now.push_back(a),now.push_back(b),ans.push_back(now),now.pop_back(),now.pop_back();
    now.push_back(c),now.push_back(b),ans.push_back(now),now.pop_back(),now.pop_back();
    now.push_back(a),now.push_back(d),ans.push_back(now),now.pop_back(),now.pop_back();
    now.push_back(c),now.push_back(d),ans.push_back(now),now.pop_back(),now.pop_back();
    f(a,b),f(b,c),f(c,d),f(d,a);
    return ;
}
void solve(short a,short b,short c)
{
    // cerr<<a<<" "<<b<<" "<<c<<endl;
    ans.push_back({a,b,c}),f(a,b),f(b,c),f(a,c);
    return ;
}
void solve(short a,short b)
{
    ans.push_back({a,b}),f(a,b);
    return ;
}
void solve(vector<short> now)
{
    for(int i=0;i<lim;i++) for(int j=i+1;j<lim;j++) f(now[i],now[j]);
    ans.push_back(now);
    return ;
}
void calc(int a,int b)
{
    vector<short> now;
    for(int i=1;i<=nn&&now.size()<lim-1;i++) if(i!=a&&i!=b) now.push_back(i);
    now.push_back(a),solve(now),now.pop_back();
    now.push_back(b),solve(now),now.pop_back();
    return ;
}
void calc(int a,int b,int c)
{
    vector<short> now;
    now.push_back(b);
    for(int i=1;i<=nn&&now.size()<lim;i++) if(i!=a&&i!=b&&i!=c) now.push_back(i);
    for(int i=1;i<now.size();i++)
    {
        vector<short> tmp;
        for(int j=0;j<now.size();j++) if(i!=j) tmp.push_back(now[j]);
        tmp.push_back(a),solve(tmp),tmp.pop_back();
        tmp.push_back(c),solve(tmp),tmp.pop_back();
    }
    return ;
}
int tot,node[N];
bool vis[N];
int to[N];
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v)
{
    lim=k,nn=n;
    {vector<vector<short> >().swap(ans);}
    for(int i=1;i<=n;i++) deg[i]=0,to[i]=0;
    for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) edge[i][j]=0;
    for(int i=0;i<m;i++) deg[u[i]]^=1,deg[v[i]]^=1,f(u[i],v[i]);
    if(k==2)
    {
        for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) if(!edge[i][j]) solve(i,j);
    }
    else if(k==3)
    {
        int lst=0;
        for(int i=1;i<=n;i++) if(deg[i]!=((n-1)&1))
        {
            if(!lst) lst=i;
            else to[i]=lst,to[lst]=i,lst=0;
        }
        for(int i=1;i<=n-2;i++)
        {
            int lst=0;
            for(int j=i+1;j<=n;j++) if(!(edge[i][j]^(to[i]==j)))
            {
                if(!lst) lst=j;
                else solve(i,lst,j),lst=0;
            }
        }
    }
    else
    {
        if(!(k&1))
        {
            tot=0;
            for(int i=1;i<=n;i++) if(deg[i]!=((n-1)&1)) node[++tot]=i;
            while(tot>=2) calc(node[tot],node[tot-1]),tot-=2;
        }
        else
        {
            int lst=0;
            for(int i=1;i<=n;i++) if(deg[i]!=((n-1)&1))
            {
                if(!lst) lst=i;
                else to[i]=lst,to[lst]=i,lst=0;
            }
        }
        // cerr<<"start:\n";
        for(int i=1;i<=n-3;i++)
        {
            int lst=0;
            for(int j=i+1;j<=n;j++) if(!(edge[i][j]^(to[i]==j)))
            {
                if(!lst) lst=j;
                else
                {
                    int now=i+1;
                    while(now==lst||now==j) now++;
                    solve(i,j,now,lst),lst=0;
                }
            }
        }
        // cerr<<"end\n";
        if(!edge[n-2][n-1]&&!edge[n-2][n]&&!edge[n-1][n])
        {
            if(k&1)
            {
                int a=n,b=n-1,c=n-2;
                if(to[b]) swap(a,b);
                else if(to[c]) swap(a,c);
                if(to[a])
                {
                    if(to[a]==b||to[a]==c) cerr<<"g"<<endl;
                    else solve(a,b,c,to[a]);
                }
                else
                {
                    int now=0;
                    for(int i=1;i<=n-3;i++) if(to[i]) now=i;
                    if(now)
                    {
                        solve(a,b,to[now],now);
                        solve(a,c,b,now);
                    }
                }
            }
            else calc(n-2,n-1,n);
        }
        if(!(k&1))
        {
            int a=n-2,b=n-1,c=n;
            if(!edge[b][a]&&!edge[b][c]) swap(a,b);
            else if(!edge[c][a]&&!edge[c][b]) swap(a,b);
            if(!edge[a][b]&&!edge[a][c]) calc(b,a,c);
        }
        else
        {
            // for(int i=1;i<=n;i++)
            // {
            //     for(int j=1;j<=n;j++) if(i!=j)
            //     {
            //         for(int k=1;k<=n;k++) if(i!=k&&j!=k&&!edge[i][j]&&!edge[i][k]) f(i,j);
            //     }
            // }
        }
    }
    int cnt=0;
    for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++)
    {
        cnt+=edge[i][j];
        // if(!edge[i][j]) cerr<<i<<" "<<j<<endl;
    }
    report(cnt);
    if(ans.size()<=p) for(int i=0;i<ans.size();i++)
    {
        vector<int> now;
        for(int j=0;j<ans[i].size();j++) now.push_back(ans[i][j]);
        invert(now);
    }
    return ;
}
