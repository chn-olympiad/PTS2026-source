#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
using ull = unsigned long long;
#define fir fist
#define sec second
#define pii pair<int,int>
#define chmin(a,b) a=min(a,b)
#define chmax(a,b) a=max(a,b)
#define pb push_back
const int inf=0x3f3f3f3f;
const int mod=998244353;
int tid;
mt19937 rnd(1145141);
void init(int c,int t)
{
    tid=c;

}
int n,k,p,g[510][510],deg[510],id[510][510],m;
void opt(int u,int v,int w)
{
    deg[u]+=(g[u][v]?-1:1)+(g[u][w]?-1:1);
    deg[v]+=(g[v][u]?-1:1)+(g[v][w]?-1:1);
    deg[w]+=(g[w][u]?-1:1)+(g[w][v]?-1:1);
    g[u][v]^=1,g[v][u]^=1;
    g[v][w]^=1,g[w][v]^=1;
    g[w][u]^=1,g[u][w]^=1;
}
struct Bitset
{
    ull a,b,c,d;
    void reset(){a=b=c=d=0;}
    int count(){return __builtin_popcountll(a)+__builtin_popcountll(b)+__builtin_popcountll(c)+__builtin_popcountll(d);}
    Bitset operator^(Bitset &B){return {a^B.a,b^B.b,c^B.c,d^B.d};}
    bool operator<(const Bitset &B)const{return a==B.a?(b==B.b?(c==B.c?d<B.d:c<B.c):b<B.b):a<B.a;}
    void set(int x)
    {
        
        if(x<64)a|=(1ull<<x);
        else if(x<128)b|=(1ull<<(x-64));
        else c|=(1ull<<(x-128));
    }
};
Bitset b;
Bitset base[210];
vector<vector<int>>ans;
int tc;
Bitset opts[100010];
vector<int>opid[100010];
map<Bitset,bool>vis;
vector<int>stk,asop;
int mx;
void dfs(Bitset st)
{
    // cout<<"dududu "<<st.a<<" "<<st.b<<" "<<st.c<<endl;
    if(vis[st])return;
    vis[st]=1;
    if(st.count()>mx)
    {
        mx=st.count();
        asop=stk;
    }
    for(int i=1;i<=tc;i++)
    {
        stk.pb(i);
        dfs(st^opts[i]);
        stk.pop_back();
    }
}
void starmap(int N,int m,int K,int P,vector<int>U,vector<int>V)
{
    n=N,k=K,p=P;
    for(int i=1;i<=n;i++)
    {
        deg[i]=0;
        for(int j=1;j<=n;j++)g[i][j]=0;
    }
    for(int i=0;i<m;i++)
    {
        int u=U[i],v=V[i];
        g[u][v]=g[v][u]=1;
        deg[u]++,deg[v]++;
    }
    if(k==2)
    {
        report(n*(n-1)/2);

        for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)if(!g[i][j])invert({i,j});
        return;
    }
    if(k==3)
    {
        vector<vector<int>>op;
        while(1)
        {
            int u=0;
            for(int i=1;i<=n;i++)
            {
                if(n-1-deg[i]>=2)
                {
                    u=i;
                    break;
                }
            }
            if(!u)break;
            int v=0,w=0;
            for(int i=1;i<=n;i++)if(i!=u&&!g[u][i])
            {
                if(!v)v=i;
                else{w=i;break;}
            }
            opt(u,v,w);
            op.pb({u,v,w});
        }
        int c=0;
        for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)if(g[i][j])c++;
        report(c);
        for(auto x:op)invert(x);
        return;
    }
    Bitset tg;
    tg.reset();
    m=0;
    for(int i=1;i<n;i++)for(int j=i+1;j<=n;j++)
    {
        if(g[i][j])tg.set(m);
        id[i][j]=id[j][i]=m++;
    }
    // cout<<"dududu "<<tg.a<<" "<<tg.b<<" "<<tg.c<<endl;
    ans.clear();
    tc=0;
    for(int i=0;i<192;i++)base[i].reset();
    for(int i=0;i<(1<<n);i++)if(__builtin_popcount(i)==k)
    {
        tc++;
        opid[tc].clear();
        opts[tc].reset();
        // cout<<"...."<<tc<<" "<<i<<endl;
        for(int j=0;j<n;j++)if(i&(1<<j))opid[tc].pb(j+1);
        // cout<<"shenren"<<endl;
        for(int j=0;j<n;j++)if(i&(1<<j))for(int k=j+1;k<n;k++)if(i&(1<<k))
        {
            // cout<<j<<" "<<k<<" "<<id[j+1][k+1]<<endl;
            opts[tc].set(id[j+1][k+1]);
        }
        bool flag=0;
        for(int i=63;~i;i--)if(opts[tc].a&(1ull<<i))
        {
            if(base[i].count())
            {
                opts[tc]=opts[tc]^base[i];
            }
            else {flag=1;base[i]=opts[tc];break;}
        }
        for(int i=63;~i&&!flag;i--)if(opts[tc].b&(1ull<<i))
        {
            if(base[i+64].count())
            {
                opts[tc]=opts[tc]^base[i+64];
            }
            else {flag=1;base[i+64]=opts[tc];break;}
        }
        for(int i=63;~i&&!flag;i--)if(opts[tc].c&(1ull<<i))
        {
            if(base[i+128].count())
            {
                opts[tc]=opts[tc]^base[i+128];
            }
            else {flag=1;base[i+128]=opts[tc];break;}
        }
        if(!flag)tc--;//,cout<<"daobi"<<endl;
        // cout<<"dududu "<<opts[tc].a<<" "<<opts[tc].b<<" "<<opts[tc].c<<endl;
    }
    mx=0;
    stk.clear();
    dfs(tg);
    report(mx);
    for(auto x:asop)invert(opid[x]);
}
