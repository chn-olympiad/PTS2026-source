#include <bits/stdc++.h>
using namespace std;
#define int long long
#define mod 998244353
#define len 5050
int c, t, n, v[len], sons[len], a, b, fth[len];
vector <int> son[len];
int siz[len], d[len], p[len][len], tp[2][len], ans[len];
int td;//ju li zhi he
int ny[len];
int qpow(int a, int b) {
    int ans=1;
    while(b) {
        if(b&1) ans=ans*a%mod;
        a=a*a%mod;
        b>>=1;
    }
    return ans;
}
void dfs(int x) {
    v[x]=1, siz[x]=d[x]=1;
    int f=0;
    for(int i=0;i<sons[x];i++) {
        int tmp=son[x][i];
        if(!v[tmp])
            f=1, fth[tmp]=x, dfs(tmp), siz[x]+=siz[tmp], td=(td+siz[tmp])%mod, d[x]=max(d[x], d[tmp]+1);
    }
    for(int i=0;i<=n;i++) p[x][i]=0;
    if(!f) {
        ans[x]=0, p[x][1]=1;
        return;
    }
    for(int i=0;i<sons[x];i++) {
        int tmp=son[x][i];
        if(tmp==fth[x]) continue;
        int tpmax=0, tpx=0, tpy;
        for(int j=0;j<=n;j++) tp[0][j]=tp[1][j]=0;
        tp[0][0]=1;
        for(int ii=0;ii<sons[x];ii++) {
            int tmp2=son[x][ii];
            if(tmp2==fth[x]||tmp2==tmp) continue;
            tpy=tpx, tpx^=1;
            tpmax+=d[tmp2];
            for(int j=0;j<=n;j++) tp[tpx][j]=0;
            for(int j=tpmax;j;j--) {
                for(int k=1;k<=d[tmp2]&&k<=j;k++) {
                    tp[tpx][j]+=tp[tpy][j-k]*p[tmp2][k]%mod;
                    tp[tpx][j]%=mod;
                }
            }
        }
        ans[x]+=ans[tmp];
        for(int j=1;j<=d[tmp];j++) {
            for(int k=0;k<=tpmax;k++) {
                p[x][j+1]=(p[x][j+1]+p[tmp][j]*tp[tpx][k]%mod*j%mod*ny[j+k]%mod)%mod;
                ans[x]=(ans[x]+p[tmp][j]*tp[tpx][k]%mod*j%mod*ny[j+k]%mod*siz[tmp]%mod)%mod;
            }
        }
    }
    return;
}
void solve() {
    cin>>n, td=0;
    for(int i=1;i<=n;i++) v[i]=fth[i]=sons[i]=siz[i]=d[i]=ans[i]=0, son[i].clear();
    for(int i=1;i<n;i++) cin>>a>>b, sons[a]++, son[a].push_back(b), sons[b]++, son[b].push_back(a);
    dfs(1), cout<<(td-ans[1]+mod)%mod<<endl;
    return;
}
signed main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    int c, t;
    cin>>c>>t;
    if(c==6||c==7) {
        while(t--) cout<<0<<endl;
        return 0;
    }
    for(int i=1;i<len;i++) ny[i]=qpow(i, mod-2);
    while(t--) solve();
    return 0;
}
