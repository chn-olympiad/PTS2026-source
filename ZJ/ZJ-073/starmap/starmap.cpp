#include "starmap.h"
#include<bits/stdc++.h>
#define For(i,il,ir) for(int i=(il);i<=(ir);i++)
#define Rof(i,ir,il) for(int i=(ir);i>=(il);i--)
using namespace std;
const int maxm=2e5+10;

int cc;
void init(int c, int t) {
    cc=c;
    return;
}

int N,M,K,S,P;
int id[10][10];
int p[30],pos[30];

void insert(int x,int j){
    // Rof(i,S,0) assert(p[i]==0 || pos[i]>0);
    Rof(i,S,0) if((x>>i)&1){
        if(!p[i]) p[i]=x,pos[i]=j;
        else x^=p[i];
    }
    // Rof(i,S,0) assert(p[i]==0 || pos[i]>0);
}
vector<int> chkk;
bool chk(int x){
    chkk.clear();
    Rof(i,S,0){
        if((x>>i&1)){
            if(!p[i]) return false;
            else x^=p[i],chkk.push_back(pos[i]);//,assert(pos[i]);
        }
    }return true;
}
int ppc(int x){
    int cnt=0;
    while(x) cnt+=(x&1),x>>=1;
    return cnt;
}
int idtot;
vector<int> ve[maxm];

int b[8];
bool vis[10];
void dfs(int k,int mn)
{
    if(k==min(K,N-K)+1)
    {
        idtot++;
        int st=0;
        if(K<=N-K){
            For(i,1,N) if(vis[i]) ve[idtot].push_back(i);
            // assert(true && ve[idtot].size()==K);
        }else{
            For(i,1,N) if(!vis[i]) ve[idtot].push_back(i);
            // assert(ve[idtot].size()==K);
        }
        For(i,0,K-1) For(j,i+1,K-1) st|=(1<<id[ve[idtot][i]][ve[idtot][j]]);
        insert(st,idtot);
        return;
    }
    For(i,mn,N) if(!vis[i]) vis[i]=true,b[k]=i,dfs(k+1,i+1),vis[i]=false;
}

void solve1(std::vector<int> u,std::vector<int> v) 
{
    S=-1;
    For(i,1,N) For(j,i+1,N) id[i][j]=id[j][i]=++S;
    
    For(i,0,S) p[i]=0;
    idtot=0; dfs(1,1);

    // For(i,1,idtot) assert(ve[i].size()==K);

    int st=0;
    for(int i=0;i<=u.size();i++) st|=(1<<id[u[i]][v[i]]);
    int ans=ppc(st),ansi=st;
    Rof(i,(1<<S+1)-1,0){
        int tt=ppc(i);
        if(tt>ans && chk(st^i)) ans=tt,ansi=i;
    }
    report(ans);

    chk(ansi^st);
    for(int x:chkk) invert(ve[x]);
    For(i,1,idtot) ve[i].clear();
}

int deg[505];
vector<int> g[505];
bool mp[505][505];
void del(int u,int v){ 
    if(mp[u][v]) deg[u]--,mp[u][v]=0; 
    if(mp[v][u]) deg[v]--,mp[v][u]=0;
}
void add(int u,int v){
    mp[u][v]=mp[v][u]=1;
    deg[u]++,deg[v]++;
    g[u].push_back(v);
    g[v].push_back(u);
}
int get(int u){
    // assert(deg[u]);
    while(!g[u].empty()){
        int v=g[u].back(); g[u].pop_back();
        if(mp[u][v]){
            del(u,v);
            return v;
        }
    }
    // assert(false);
}
void sol(int u)
{
    // assert(false);
    // cout<<"s"<<u<<endl;
    if(deg[u]<=1) return;
    int v=get(u),w=get(u);
    if(mp[v][w]) del(v,w);
    else add(v,w);

    ++idtot; ve[idtot].push_back(u),ve[idtot].push_back(v),ve[idtot].push_back(w);
    sol(u),sol(v),sol(w);
}
void solve2(std::vector<int> u,std::vector<int> v) 
{
    // assert(false);
    idtot=0;
    For(i,1,N) g[i].clear(),deg[i]=0;
    For(i,1,N) For(j,i+1,N) mp[i][j]=mp[j][i]=1;

    for(int i=0;i<u.size();i++) mp[u[i]][v[i]]=mp[v[i]][u[i]]=0;
    For(i,1,N) For(j,1,N) if(mp[i][j]) g[i].push_back(j),deg[i]++;

    int res=0;
    For(i,1,N) sol(i);
    For(i,1,N) For(j,i+1,N) res+=(mp[i][j]==0);
    
    report(res);
    For(i,1,idtot) invert(ve[i]),ve[i].clear();
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) 
{
    // assert(false);
    N=n,M=m,K=k,P=p;
    if(cc<=2) solve1(u,v);
    else if(cc>=5 && cc<=7) solve2(u,v);
    return;
}
// signed main()
// {
//     vector<int> x; x.push_back(1);
//     vector<int> y; y.push_back(2);
//     starmap(6,1,3,20,x,y);
//     return 0;
// }
// signed main() {
//     freopen("a.in","r",stdin);
//     int c, t;
//     std::cin >> c >> t; 
//     init(c, t);
//     for (int i = 1; i <= t; i++) {
//         int n, m, k, p;
//         cin >> n >> m >> k >> p;
//         std::vector<int> u(m), v(m);
//         // grader::init();
//         for (int j = 0; j < m; j++)
//             std::cin >> u[j] >> v[j];
//         starmap(n, m, k, p, u, v);
//         // grader::output();
//     }
//     return 0;
// }
