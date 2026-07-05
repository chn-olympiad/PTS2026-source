#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll mod=998244353;
int c,t,n,fa[5005],l[5005],sz[5005],prec[5005],sufc[5005];
vector<int> v[5005];
ll f[5005][5005],pre[5005][5005],suf[5005][5005],p[5005],ans,inv[5005];
ll Pow(ll x,ll y){
    ll z=1;
    while(y){
        if(y&1) z=z*x%mod;
        x=x*x%mod,y>>=1;
    }
    return z;
}
void dfs(int x){
    int c=v[x].size();
    l[x]=1,sz[x]=1;
    for(int i=0;i<c;i++){
        int y=v[x][i];
        if(y==fa[x]){
            swap(v[x][i],v[x][0]);
            continue;
        }
        fa[y]=x;
        dfs(y);
        l[x]=max(l[x],l[y]+1);
        sz[x]+=sz[y];
    }
    c--;
    if(!c){
        f[x][1]=1;
        return;
    }
    pre[0][0]=1;
    for(int i=1;i<=c;i++){
        int y=v[x][i];
        for(int j=0;j<=prec[i-1];j++)
            for(int k=0;k<=l[y];k++)
                pre[i][j+k]=(pre[i][j+k]+pre[i-1][j]*f[y][k])%mod;
        prec[i]=prec[i-1]+l[y];
    }
    suf[c+1][0]=1;
    for(int i=c;i>=1;i--){
        int y=v[x][i];
        for(int j=0;j<=sufc[i+1];j++)
            for(int k=0;k<=l[y];k++)
                suf[i][j+k]=(suf[i][j+k]+suf[i+1][j]*f[y][k])%mod;
        sufc[i]=sufc[i+1]+l[y];
    }
    for(int i=1;i<=c;i++){
        int y=v[x][i];
        ll e=0;
        for(int j=0;j<=prec[i-1];j++)
            for(int k=0;k<=sufc[i+1];k++)
                p[j+k]=(p[j+k]+pre[i-1][j]*suf[i+1][k])%mod;
        for(int j=1;j<=l[y];j++){
            for(int k=0;k<=prec[i-1]+sufc[i+1];k++){
                ll d=f[y][j]*p[k]%mod*j%mod*inv[j+k]%mod;
                e=(e+d)%mod;
                f[x][j+1]=(f[x][j+1]+d)%mod;
            }
        }
        e=(1-e+mod)%mod;
        ans=(ans+e*sz[y])%mod;
        for(int j=0;j<=prec[i-1]+sufc[i+1];j++) p[j]=0;
    }
    for(int i=1;i<=c;i++){
        for(int j=0;j<=prec[i];j++) pre[i][j]=0;
        for(int j=0;j<=sufc[i];j++) suf[i][j]=0;
        prec[i]=sufc[i]=0;
    }
    pre[0][0]=suf[c+1][0]=0;
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    cin>>c>>t;
    while(t--){
        cin>>n;
        for(int i=1;i<n;i++){
            int x,y; cin>>x>>y;
            v[x].push_back(y),v[y].push_back(x);
        }
        v[1].push_back(0);
        ans=0;
        for(int i=1;i<=n;i++) inv[i]=Pow(i,mod-2);
        dfs(1);
        cout<<ans<<"\n";
        for(int i=1;i<=n;i++){
            v[i].clear();
            for(int j=1;j<=n;j++) f[i][j]=0;
        }
    }
    return 0;
}