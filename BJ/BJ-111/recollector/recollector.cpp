#include <iostream>
#include <cstdlib>
#include <vector>
#define MOD 998244353
using namespace std;

const int N=5005;
int rev[N];
int mpow(int a,int k){
    int ret=1,base=a;
    while(k){
        if(k&1) ret=1ll*ret*base%MOD;
        base=1ll*base*base%MOD;
        k>>=1;
    }return ret;
}

int n;
vector<int> g[N];

int ans;
int fa[N],chosen[N],sonsz[N];
void predfs(int u,int cfa){
    fa[u]=cfa;
    sonsz[u]=1;
    for(auto x:g[u]){
        if(x==cfa) continue;
        predfs(x,u);
        sonsz[u]+=sonsz[x];
    }
}
int pro,sum;
int l[N];
void calc(int u,int fa){
    l[u]=1;int lsum=0;
    for(auto x:g[u]){
        if(x==fa) continue;
        calc(x,u);
        if(x==chosen[u]){
            l[u]+=l[x];
            pro=1ll*pro*l[x]%MOD;
        }else
            (sum+=sonsz[x])%=MOD;
        lsum+=l[x];
    }if(lsum) pro=1ll*pro*rev[lsum]%MOD;
}
void dfs(int u){
    if(u>n){
        pro=1;sum=0;
        calc(1,0);
        //cout<<"-----> "<<pro<<' '<<sum<<'\n';
        //for(int i=1;i<=n;++i) cout<<chosen[i]<<' ';cout<<'\n';
        //for(int i=1;i<=n;++i) cout<<l[i]<<' ';cout<<'\n';
        (ans+=1ll*pro*sum%MOD)%=MOD;
        return ;
    }
    chosen[u]=-1;
    for(int i=0;i<g[u].size();++i){
        if(g[u][i]==fa[u]) continue;
        chosen[u]=g[u][i];
        dfs(u+1);
    }if(chosen[u]<0) dfs(u+1);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    for(int i=1;i<N;++i) rev[i]=mpow(i,MOD-2);
    //cout<<"pppp? "<<rev[1]<<' '<<rev[2]<<' '<<rev[3]<<'\n';

    int c,t;
    cin>>c>>t;
    while(t--){
        cin>>n;
        for(int i=1;i<=n;++i){
            g[i].clear();
        }ans=0;

        for(int i=1;i<n;++i){
            int u,v;
            cin>>u>>v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        predfs(1,0);
        dfs(1);
        cout<<ans<<'\n';
    }
    return 0;
}
