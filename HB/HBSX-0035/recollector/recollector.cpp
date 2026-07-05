#include <bits/stdc++.h>
#define int long long
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define uint unsigned int
#define ll long long
#define ull unsigned long long
#define vint vector<int>
#define umap unordered_map
#define il inline
#define all(x) (x).begin(),(x).end()
using namespace std;
il int read(){
    int w=0,f=1;
    char ch=getchar();
    while(ch<'0'||ch>'9'){
        if(ch=='-') f=-1;
        ch=getchar();
    }
    while(ch>='0'&&ch<='9'){
        w=w*10+ch-'0';
        ch=getchar();
    }
    return w*f;
}
const int N=5005,mod=998244353;
int c,T;
int n;
vint G[N],g[N];
int qpow(int a,int b){
    int res=1;
    while(b){
        if(b&1) res=res*a%mod;
        a=a*a%mod;
        b>>=1;
    }
    return res;
}
void dfs(int u,int fa){
    for(auto v:g[u]){
        if(v==fa) continue;
        G[u].push_back(v);
        dfs(v,u);
    }
}
namespace bf{
    int l[22],hson[22],suml[22],cnt[22],ans[22];
    int dfs2(int u){//calc probability
        int p=1;
        for(auto v:G[u]){
            if(v!=hson[u]) cnt[v]=cnt[u]+1;
            else cnt[v]=cnt[u];
            p*=dfs2(v),p%=mod;
            suml[u]+=l[v];
        }
        l[u]=l[hson[u]]+1;
        if(suml[u]==0) return 1;
        else return p*l[hson[u]]%mod*qpow(suml[u],mod-2)%mod;
    }
    void dfs1(int k){
        if(k==n+1){
            memset(l,0,sizeof(l)),memset(suml,0,sizeof(suml)),memset(cnt,0,sizeof(cnt));
            int p=dfs2(1);
            rep(i,1,n){
                ans[i]+=p*cnt[i],ans[i]%=mod;
            }
            return;
        }
        for(auto v:G[k]){
            hson[k]=v;
            dfs1(k+1);
        }
        if(G[k].empty()) dfs1(k+1);
    }
    void solve(){
        memset(ans,0,sizeof(ans)),memset(hson,0,sizeof(hson));
        dfs1(1);
        int res=0;
        rep(i,1,n) res+=ans[i],res%=mod;
        cout<<res<<"\n";
    }
}
namespace solve2{
    int f[N][N];//subtree of u,sum_length=l,cnt
    void dfs1(int u){
        if(G[u].empty()){
            f[u][1]=1;return;
        }
        for(auto v:G[u]){
            dfs1(v);
            
        }
    }
    void solve(){
        //💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯💯
        
    }
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>T;
    while(T--){
        cin>>n;
        rep(i,1,n){
            G[i].clear(),g[i].clear();
        }
        rep(i,1,n-1){
            int u=read(),v=read();
            g[u].push_back(v),g[v].push_back(u);
        }
        dfs(1,0);
        if(c<=5) bf::solve();
        else if(c>=6&&c<=7){
            cout<<0<<"\n";
        }
    }
    return 0;
}
//g++ recollector.cpp -o recollector -O2 -std=gnu++14 -g -Wall -Wextra -Wshadow -fsanitize=undefined,address
//🔞🔞🔞🔞🔞🔞🔞🔞🔞🔞🔞🔞🔞🔞🔞🔞🔞🔞🔞🔞🔞🔞🔞🔞🔞🔞🔞🔞🔞🔞🔞🔞🔞🔞🔞🔞🔞🔞🔞