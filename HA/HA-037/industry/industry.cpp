#include<bits/stdc++.h>
using namespace std;
#define int long long
#define siz(s) ((int)s.size())
#define pb push_back
#define P pair<int,int>
#define fi first
#define se second
#define a(x) array<int,x>
inline void cn(int &x,int y){
    x=min(x,y);
}
inline void cm(int &x,int y){
    x=max(x,y);
}
bool stm;
const int N=1e5+10;
int n,fa[N],dep[N],c,m;
vector<int> e[N];
void dfs(int u,int fa){
    dep[u]=dep[fa]+1;
    ::fa[u]=fa;
    for(auto v:e[u]){
        if(v==fa)continue;
        dfs(v,u);
    }
}
namespace sub1{
    int vis[N];
    int num,rt;
    void solve(int x,int y,int a,int b,int r){
        int ans=0;
        vector<int> p,q;
        while(x!=y){
            if(dep[x]<dep[y])swap(x,y);
            p.pb(x);x=fa[x];
        }
        p.pb(x);
        x=a;y=b;
        while(x!=y){
            if(dep[x]<dep[y])swap(x,y);
            q.pb(x);
            x=fa[x];
        }
        q.pb(x);
        for(auto i:p){
            for(auto j:q){
                int rk=0;
                if(i==rt){
                    if(j==rt)rk=1;
                    else rk=2;
                }else{
                    if(j==rt)rk=2;
                    else if(j==i)rk=1;
                    else rk=3;
                }
                ans+=(rk<=r);
            }
        }
        cout<<ans<<'\n';
    }
    void solve(){
        //!!!!!!!!!!!@@@@@@@@@@@@@@@@@@@@@@N=2
        rt=1;
        for(int i=1;i<=n;i++)if(siz(e[i])>=2)rt=i;
        num=0;
        while(m--){
            int s,t,o1,o2,r;
            cin>>s>>t>>o1>>o2>>r;
            int lv1=s,lv2=t;
            int x=s,y=t;
            if(!o1)y=s;
            if(!o2)lv1=t;
            // if(lv2==lv1)lv2=0;
            solve(x,y,lv1,lv2,r);
        }
    }
}
namespace sub2{
    int vis[N];
    int num;
    void solve(int x,int y,int a,int b){
        ++num;
        int ans=0;
        while(x!=y){
            if(dep[x]<dep[y])swap(x,y);
            vis[x]=num;x=fa[x];
        }
        vis[x]=num;
        x=a;y=b;
        while(x!=y){
            if(dep[x]<dep[y])swap(x,y);
            ans+=vis[x]==num;
            x=fa[x];
        }
        ans+=vis[x]==num;
        cout<<ans<<'\n';
    }
    void solve(){
        num=0;
        while(m--){
            int s,t,o1,o2,r;
            cin>>s>>t>>o1>>o2>>r;
            int lv1=s,lv2=t;
            int x=s,y=t;
            if(!o1)y=s;
            if(!o2)lv1=t;
            // if(lv2==lv1)lv2=0;
            solve(x,y,lv1,lv2);
        }
    }
}
bool edm;
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cerr<<&edm-&stm<<'\n';
    if(abs(&edm-&stm)>200000000)cerr<<"MLE!!!\n";
    int stc=clock();
    cin>>c>>n;
    for(int i=1;i<n;i++){
        int u,v;cin>>u>>v;
        e[u].pb(v);e[v].pb(u);
    }
    dfs(1,0);
    cin>>m;
    if(c==2)sub2::solve();
    else if(c==1)sub1::solve();
    else {
        sub2::solve();
    }
    cerr<<'\n'<<(clock()-stc)*1e3/CLOCKS_PER_SEC<<'\n';
    return 0;
}