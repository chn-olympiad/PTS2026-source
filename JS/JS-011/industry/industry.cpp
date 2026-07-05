#include<bits/stdc++.h>
#define vi vector<int>
#define pii pair<int,int>
#define F first
#define S second
#define rept(i,a,b) for(int i=(a);i<(b);i++)
#define rep(i,n) rept(i,0,n)
#define pb push_back
#define sz(a) ((int)a.size())
#define all(a) a.begin(),a.end()
#define il inline
#define re return
#define db double
#define ld long db
#define de(x) cout<<#x<<"="<<x<<"\n"
#define int long long
using namespace std;
const int MOD=998244353,INF=10000000000000000;
template<typename T>void Mx(T&x,T y){if(x<y)x=y;}
template<typename T>void Mi(T&x,T y){if(x>y)x=y;}
void FIO(string s=""){
    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
}
int pid;
const int N=100005;
vi v[N];
int n,q;
array<int,5>qy[N];
int fa[N],dep[N];
void dfs(int u,int p,int d){
    fa[u]=p,dep[u]=d;
    for(int i:v[u])if(i!=p)dfs(i,u,d+1);
}
void dfs2(int u,int p){
    dep[u]=0;
    fa[u]=p;
    for(int i:v[u])if(i!=p){
        dfs2(i,u);Mx(dep[u],dep[i]+1);
    }
}
vi vv[N];
int tr[N];
void run(){
    cin>>n;
    rep(i,n-1){
        int x,y;cin>>x>>y;x--;y--;
        v[x].pb(y);
        v[y].pb(x);
    }
    cin>>q;
    rep(i,q){
        int x,y,o1,o2,r;
        cin>>x>>y>>o1>>o2>>r;
        x--;y--;r--;
        qy[i]={x,y,o1,o2,r};
    }
    if(pid==2){
        dfs(0,0,0);
        rep(i,q){
            if(qy[i][2]&&qy[i][3]){
                int x=qy[i][0],y=qy[i][1];
                int s=dep[x]+dep[y];
                if(dep[x]<dep[y])swap(x,y);
                while(dep[x]>dep[y])x=fa[x];
                while(x!=y)x=fa[x],y=fa[y];
                cout<<s-2*dep[x]+1<<"\n";
            }
            else if(qy[i][2]+qy[i][3]==0){
                cout<<(qy[i][0]==qy[i][1])<<"\n";
            }
            else{
                cout<<"1\n";
            }
        }
    }
    if(pid>=5&&pid<=8){
        rep(_,q){
            int x=qy[_][0],y=qy[_][1],r=qy[_][4];
            dfs2(x,x);
            rep(i,n)vv[i].clear();
            rep(i,n)vv[dep[i]].pb(i);
            int cx=n;
            rep(i,n){
                vector<pair<vi,int>>vp;
                for(int j:vv[i]){
                    vi tmp;
                    for(int k:v[j])if(k!=fa[j])tmp.pb(tr[k]);
                    sort(all(tmp));
                    vp.pb({tmp,j});
                }
                sort(all(vp));
                cx-=sz(vp);
                rep(i,sz(vp)){
                    tr[vp[i].S]=cx+i;
                    if(i&&vp[i].F==vp[i-1].F)tr[vp[i].S]=tr[vp[i-1].S];
                }
            }
            cout<<(tr[y]<=r)<<"\n";
        }
    }
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    FIO("industry");
    int T=1;
    cin>>pid;
    while(T--)run();
    re 0;
}