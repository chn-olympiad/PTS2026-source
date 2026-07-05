
#include "starmap.h"
#include<bits/stdc++.h>
#define rep(i,n) for(int i=1;i<=n;++i)
#define reb(i,n) for(int i=0;i<(n);++i)
#define lob(i,n) for(int i=n-1;~i;--i)
#define pii pair<int,int>
#define X first
#define Y second
#define hh(i,a,b) for(int i=a;i<=b;++i)
#define pb push_back
#define prq priority_queue
#define ppct __builtin_popcount
#define mem(a,b) memset(a,b,sizeof a)
using namespace std;
const int N=30007;
double Time(){
    return 1.*clock()/CLOCKS_PER_SEC;
}
void cmax(int&a,int b){
    if(a<b)a=b;
}
bool __st;
// int vis[1<<28];
map<int,int>vis;
map<int,pii>from;
int n=6,M,m;
int id[10][10],tot,brb[1<<20];
// set<int>sts;
pii br[30];
bool __ed;
void init(int c, int t){}
void gpt(int ste){
    vector<int>tmp;
    int tt=from[ste].Y;
    if(!tt)return;
    reb(i,n)if(tt>>i&1){
        tmp.pb(i+1);
    }
    invert(tmp);
    gpt(from[ste].X);
}
void starmap(int nn, int M, int m, int p, std::vector<int> uu,
std::vector<int> vv){
    tot=0;vis.clear();from.clear();
    // cin>>n>>M>>m;
    n=nn;
    rep(i,n)hh(j,i+1,n)br[tot]={i,j},
    id[i][j]=id[j][i]=tot++;
    int st=0;
    while(M--){
        int u=uu[M],v=vv[M];
        // cin>>u>>v;
        st|=(1<<(id[u][v]));
    }
    int all=n*(n-1)/2,mx=0;
    queue<int>q;q.push(st);
    // mem(vis,-1);
    vis[st]=0;int lol=0;
    vector<int>bro;
    reb(i,1<<n)if(ppct(i)==m){
        bro.pb(i);
        vector<int>vc;vc.clear();
        rep(j,n)if((1<<(j-1))&i)vc.pb(j);
        int stp=0;
        reb(i,m)
            hh(j,i+1,m-1)
            stp^=(1<<id[vc[i]][vc[j]]);
        brb[bro.size()]=stp;
    }
    int lst=0;
    while(q.size()){
        int st=q.front();q.pop();
        if(vis[st]==p)break;
        // mx=max(mx,ppct(st));
        if(ppct(st)>mx){
            mx=ppct(st);lst=st;
        }
        // cmax(lol,vis[st]);
        // if(ppct(st)==11){
            // sts.insert(ppct(st));
            // cout<<"OK\n";
            // reb(i,all)if((1<<i)&st)
            // cout<<br[i].X<<" "<<br[i].Y<<'\n';
        // }
        int tot=0;
        for(int i:bro){
            // if(ppct(i)!=m)continue;
            ++tot;
            int stp=brb[tot];
            int nww=st^stp;
            if(vis.find(nww)==vis.end()){
                from[nww]={st,i};
                vis[nww]=vis[st]+1;
                q.push(nww);
            }
        }
    }
    report(mx);
    gpt(lst);
    // for(int v:sts)cout<<v<<"\n";
    // cout<<mx<<"\n";
    // cout<<"& "<<lol<<'\n';
    return ;
}
/*
main(){
    // FILE("txt");
    ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    int T=1;
    // cin>>T;
    while(T--)solve();
    // cerr << Time() << "\n";
    return 0;
}
*/