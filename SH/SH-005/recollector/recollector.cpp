#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
int t,n,u,v,f[5010][5010],sz[5010],inv[5010],ivf,h[5010],g[5010],g2[5010],g3[5010],c,tt,ans;
const int p=998244353;
vector<int> vec[5010];
inline int qp(int a,int b,int c=1) {
    for (;b;b>>=1,a=(ull)a*a%p) if (b&1) c=(ull)a*c%p;
    return c;
}
void dfs(int u,int pre) {
    h[u]=1;
    sz[u]=1;
    for (int v:vec[u]) if (v!=pre) {
        dfs(v,u);
        h[u]=max(h[u],h[v]+1);
        sz[u]+=sz[v];
    }
    if (h[u]==1) {
        f[u][1]=1;
        return;
    }
    g[0]=1;
    c=0;
    for (int v:vec[u]) if (v!=pre) {
        for (int i=c;~i;--i) {
            tt=g[i];
            g[i]=0;
            for (int j=1;j<=h[v];++j) g[i+j]=(g[i+j]+(ull)tt*f[v][j])%p;
        }
        c+=h[v];
    }
    for (int v:vec[u]) if (v!=pre) {
        memcpy(g2,g,c+1<<2);
        ivf=qp(f[v][h[v]],p-2);
        for (int i=c;i>=h[v];--i) {
            tt=(ull)g2[i]*ivf%p;
            g3[i-h[v]]=tt;
            if (tt) tt=p-tt;
            for (int j=0;j<h[v];++j) g2[i-j]=(g2[i-j]+(ull)tt*f[v][h[v]-j])%p;
        }
        ans+=sz[v];
        if (ans>=p) ans-=p;
        for (int i=1;i<=h[v];++i) {
            tt=0;
            for (int j=0;j<=c-h[v];++j) tt=(tt+(ull)g3[j]*inv[i+j])%p;
            tt=(ull)tt*f[v][i]%p*i%p;
            f[u][i+1]=(f[u][i+1]+tt)%p;
            ans=(ans+(ull)(p-tt)*sz[v])%p;
        }
    }
    while (!f[u][h[u]]) --h[u];
    memset(g,0,c+1<<2);
}
int main() {
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    inv[1]=1;
    for (int i=2;i<=5000;++i) inv[i]=(ull)(p-p/i)*inv[p%i]%p;
    cin>>t>>t;
    for (int _=1;_<=t;++_) {
        cin>>n;
        for (int i=1;i<n;++i) {
            cin>>u>>v;
            vec[u].push_back(v);
            vec[v].push_back(u);
        }
        ans=0;
        dfs(1,0);
        cout<<ans<<'\n';
        for (int i=1;i<=n;++i) {
            vec[i].clear();
            memset(f[i]+1,0,h[i]<<2);
        }
    }
}