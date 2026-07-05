#include<bits/stdc++.h>
#define ull unsigned long long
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
#define FILE(s) freopen(s".in","r",stdin),freopen(s".out","w",stdout)
using namespace std;
const int N=1e5+7;
double Time(){
    return 1.*clock()/CLOCKS_PER_SEC;
}
void cmax(int&a,int b){
    if(a<b)a=b;
}
vector<int>G[N],hh[N],tmp,tpc,ph;
int n,c,sz[N],FA[N],d[N],oos;
ull hsh[N],w[N];
mt19937 rnd(time(0));
void getpath(int s,int t){
    ph.clear();
    if(d[s]<d[t])swap(s,t);
    while(d[s]>d[t])ph.pb(s),s=FA[s];
    while(s!=t)ph.pb(s),ph.pb(t),s=FA[s],t=FA[t];
    ph.pb(s);
}
namespace flower{
    int root;
    void solve(){
        root=1;
        rep(i,n)if(G[i].size()>1)root=i;
        int m;cin>>m;
        while(m--){
            int s,t,o_1,o_2,r;
            cin>>s>>t>>o_1>>o_2>>r;
            // cout<<"DW\n";
            if(o_1||o_2){
                getpath(s,t);
            }
            vector<int>gs{s},gt{t};
            if(o_1)gs=ph;
            if(o_2)gt=ph;
            int ans=0;
            for(int s:gs){
            for(int t:gt){
                    int k=1;
                    if(s!=t){
                        if(s==root)++k;
                        else if(t==root)k++;
                        else k+=2;
                    }
                    ans+=(k<=r);
                }
            }
            cout<<ans<<"\n";
        }
    }
}
bool cmp(int u,int v){
    reb(i,min(hh[u].size(),hh[v].size())){
        int x=hh[u][i],y=hh[v][i];
        if(hsh[x]==hsh[y])continue;
        return cmp(x,y);
    }
    return hh[u].size()>hh[v].size();
}
void DFS(int u,int fa){
    d[u]=d[fa]+1,FA[u]=fa;
    for(int v:G[u]){
        if(v==fa)continue;
        DFS(v,u);
    }
}
void dfs(int u,int fa){
    hh[u].clear();//hh[u].pb(u);
    sz[u]=1;hsh[u]=0;
    for(int v:G[u]){
        if(v==fa)continue;
        dfs(v,u);
        sz[u]+=sz[v];hsh[u]+=hsh[v];
        tmp.resize(hh[v].size()+hh[u].size()+1);
        tpc=hh[v];
        reverse(tpc.begin(),tpc.end());
        tpc.pb(v);
        reverse(tpc.begin(),tpc.end());
        merge(tpc.begin(),tpc.end(),hh[u].begin()
        ,hh[u].end(),tmp.begin(),cmp);
        hh[u]=tmp;
    }
    hsh[u]+=w[sz[u]];
}
int solve(){
    cin>>n;
    rep(i,n)w[i]=rnd();
    rep(i,n-1){
        int u,v;cin>>u>>v;
        G[u].pb(v);G[v].pb(u);
    }
    DFS(1,1);
    if(c==1)return flower::solve(),0;
    int m;cin>>m;
    while(m--){
        int s,t,o_1,o_2,r;
        cin>>s>>t>>o_1>>o_2>>r;
        // cout<<"DW\n";
        if(o_1||o_2){
            getpath(s,t);
        }
        int k=1;
        // cout<<"**\n";
        vector<int>gs{s},gt{t};
        if(o_1)gs=ph;
        if(o_2)gt=ph;
        int ans=0;
        for(int s:gs){
            dfs(s,s);
            // cout<<"&&\n";
            for(int t:gt){
                k=1;
                rep(i,n)if(i!=t&&cmp(i,t)){
                    // cout<<"% TF "<<i<<'\n';
                    ++k;
                }
                ans+=(k<=r);
                // if(s==1){
                //     cout<<t<<"\n";
                //     cout<<"WTF "<<k<<"\n";
                // }
            }
        }
        cout<<ans<<"\n";
    }
    return 0;
}
main(){
    FILE("industry");
    ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    int T=1;
    cin>>c;
    // cin>>T;
    while(T--)solve();
    // cerr << Time() << "\n";
    return 0;
}
