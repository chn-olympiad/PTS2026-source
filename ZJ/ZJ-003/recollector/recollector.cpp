//Win@2026SX_Day1#AK!
#include <bits/stdc++.h>
using namespace std;
const int N=5010;
const int Mod=998244353;
typedef long long ll;

int qpow(int x,ll y) {
    int z=1;
    for(;y;y>>=1) {
        if(y&1) z=1ll*z*x%Mod;
        x=1ll*x*x%Mod;
    }
    return z;
}

int T;
int n;
int inv[N];
vector<int> g[N];
int siz[N];
int ans;

typedef vector<int> Val;

Val operator+(Val x,Val y) {
    Val z(x.size()+y.size()-1);
    for(int i=0;i<x.size();i++) if(x[i]) for(int j=0;j<y.size();j++) if(y[j]) z[i+j]=(z[i+j]+1ll*x[i]*y[j]%Mod)%Mod;
    return z;
}

Val operator-(Val x,Val y) {
    while(!y.empty() && !y.back()) y.pop_back();
    assert(!y.empty());
    int inv=qpow(y.back(),Mod-2);
    Val z(x.size()-y.size()+1);
    for(int i=x.size()-1;i>=0;i--) if(x[i]) {
        assert(i+1>=y.size());
        z[i+1-y.size()]=1ll*x[i]*inv%Mod;
        for(int j=0;j<y.size();j++) if(y[j]) x[i+1+j-y.size()]=(x[i+1+j-y.size()]+Mod-1ll*z[i+1-y.size()]*y[j]%Mod)%Mod;
    }
    return z;
}

Val f[N];

void dfs(int u,int fa) {
    f[u]={0};
    siz[u]=1;
    vector<pair<int,int> > arr;
    for(int v:g[u]) {
        if(v==fa) continue;
        dfs(v,u);
        siz[u]+=siz[v];
        if(f[v].size()+1>f[u].size()) f[u].resize(f[v].size()+1);
        arr.push_back({f[v].size(),v});
    }
    if(!arr.size()) {
        f[u]={0,1};
        return ;
    }
    Val val={1};
    sort(arr.begin(),arr.end());
    for(auto i:arr) {
        int v=i.second;
        if(i==arr.back()) {
            int sp=0;
            for(int j=0;j<f[v].size();j++) if(f[v][j]) {
                for(int s=0;s<val.size();s++) if(val[s]) {
                    int p=1ll*f[v][j]*val[s]%Mod*j%Mod*inv[j+s]%Mod;
                    f[u][j+1]=(f[u][j+1]+p)%Mod;
                    sp=(sp+p)%Mod;
                }
            }
            ans=(ans+1ll*siz[v]*(Mod+1-sp)%Mod)%Mod;
        }
        val=val+f[v];
    }
    for(auto i:arr) {
        int v=i.second;
        if(i!=arr.back()) {
            Val now=val-f[v];
            int sp=0;
            for(int j=0;j<f[v].size();j++) if(f[v][j]) {
                for(int s=0;s<now.size();s++) if(now[s]) {
                    int p=1ll*f[v][j]*now[s]%Mod*j%Mod*inv[j+s]%Mod;
                    f[u][j+1]=(f[u][j+1]+p)%Mod;
                    sp=(sp+p)%Mod;
                }
            }
            ans=(ans+1ll*siz[v]*(Mod+1-sp)%Mod)%Mod;
        }
    }
}

int main() {
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%*d%d",&T);
    for(int i=1;i<N;i++) inv[i]=qpow(i,Mod-2);
    while(T--) {
        scanf("%d",&n);
        for(int i=1;i<=n;i++) g[i].clear();
        for(int i=1;i<n;i++) {
            int u,v;
            scanf("%d%d",&u,&v);
            g[u].push_back(v),g[v].push_back(u);
        }
        ans=0;
        dfs(1,0);
        printf("%d\n",ans);
    }
    return 0;
}
//9:03