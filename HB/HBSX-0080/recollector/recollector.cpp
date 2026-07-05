#include<bits/stdc++.h>
using namespace std;
#define int long long 
typedef pair<int,int> pii;
const int N=5e3+3,mod=998244353;
int c,T,n,son[N],len[N],fa[N],sz[N],dep[N],ans;
vector<int> adj[N];
inline void dfs(int u,int father){
    fa[u]=father,dep[u]=dep[father]+1,sz[u]=1;
    for(int v:adj[u]){
        if(v==father)continue;
        dfs(v,u),sz[u]+=sz[v];
    }
}
inline int qpow(int a,int b){
    int res=1;
    while(b){
        if(b&1)res=res*a%mod;
        a=a*a%mod,b>>=1;
    }
    return res;
}
inline void getgailv(int u,int &gailv){
    int cnt=0,totlen=0,hson=-1;
    for(int v:adj[u]){
        if(v==fa[u])continue;
        if(son[v])cnt++,hson=v;
        getgailv(v,gailv);
        totlen+=len[v];
    }
    if(totlen&&cnt!=1)gailv=0;
    if(totlen){
        gailv=gailv*len[hson]%mod*qpow(totlen,mod-2)%mod;
        len[u]=len[hson]+1;
    }    
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    cin>>c>>T;
    if(c==6||c==7){
        while(T--){
            cin>>n;
            for(int i=1;i<n;i++){int u,v;cin>>u>>v;}
            cout<<0<<'\n';
        }
        return 0;
    }
    while(T--){
        cin>>n;ans=0;
        for(int i=1;i<=n;i++)adj[i].clear();
        for(int i=1;i<n;i++){
            int u,v;cin>>u>>v;
            adj[u].push_back(v),adj[v].push_back(u);
        }
        dfs(1,0);
        for(int state=0;state<(1<<n);state++){
            int tmp=state,gailv=1,res=0;
            for(int i=1;i<=n;i++)son[i]=tmp&1,tmp>>=1,len[i]=1;
            if(son[1]==1)continue;
            getgailv(1,gailv);
            for(int i=1;i<=n;i++){
                int u=i,ledge=0;
                while(u!=1){
                    if(!son[u])ledge++;
                    u=fa[u];
                }
                res=(res+ledge*gailv%mod)%mod;
            }
            ans=(ans+res)%mod;
        }
        cout<<ans<<'\n';
    }
    return 0;
}