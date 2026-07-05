#include <bits/stdc++.h>
#include "starmap.h"

using namespace std;

#define fileio(x,y) freopen(x,"r",stdin),freopen(y,"w",stdout)
#define tup tuple<int,int,int>
#define fir(x) (get<0>(x))
#define sec(x) (get<1>(x))
#define thr(x) (get<2>(x))
#define pii pair<int,int>
#define bit(x) bitset<x>
#define pb emplace_back
#define i12 __int128_t
#define mt make_tuple
#define mp make_pair
#define LL long long

const int   mod=998244353;
const int   maxn=500+10;

// void report(int c);
// void invert(std::vector<int> s);

void init(int c,int t)
{
    return (void)("Cellinia Texas.");
}

stack<int>  st;
bit(maxn)   vis;
int         e[maxn][maxn];

bool dfs(int root,int fa,int n)
{
    st.push(root); vis.set(root);
    for(int i=1; i<=n; i++)
    {
        if(i==fa||e[root][i]) continue;
        if(vis[i])
        {
            vector<int> oper;
            e[root][i]=e[i][root]=1;
            while(st.top()!=i)
            {
                int lst=st.top(); st.pop(); vis.reset(lst);
                e[lst][st.top()]=e[st.top()][lst]=1;
                oper.pb(lst);
            }
            reverse(oper.begin(),oper.end());
            for(int j=1; j<oper.size(); j++)
                invert(vector<int>{i,oper[j-1],oper[j]});
            st.pop(); vis.reset(i);
            return true;
        }
        else if(dfs(i,root,n)) return true;
    }
    return false;
}

void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
    // reset
    for(int i=1; i<=n; i++) for(int j=1; j<=n; j++) e[i][j]=0;
    // new
    int d[n+10],ss=0;
    for(int i=1; i<=n; i++) d[i]=n-1;
    for(int i=0; i<m; i++) d[u[i]]--,d[v[i]]--;
    for(int i=1; i<=n; i++) ss+=(d[i]&1);
    report(n*(n-1)/2-ss/2);
    int x=0,y=0;
    for(int i=1; i<=n; i++)
        if(d[i]&1)
        {
            if(!x) x=i; else y=i;
            if(x&&y) e[x][y]=e[y][x]=1,d[x]--,d[y]--,x=y=0;
        }
    for(int i=0; i<m; i++) e[u[i]][v[i]]=e[v[i]][u[i]]=1;
    for(int i=1; i<=n; i++) e[i][i]=1;
    for(int i=1; i<=n; i++)
        for(int j=1; j<=n; j++)
            if(!e[i][j])
            {
                vis.reset(); while(st.size()) st.pop();
                dfs(i,0,n);
            }
    return;
}