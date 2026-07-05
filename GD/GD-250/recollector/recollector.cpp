#include<bits/stdc++.h>
using namespace std;
const int mod=998244353;
int inv[5005],C,n,mx[5005],f[5005][5005],g[5005][5005],g2[5005][5005],dep[5005],p[5005],nxt[5005],val[5005],dfn[5005],siz[5005];
vector<int> mp[5005],us,us_f[5005],us_g[5005],us_g2[5005];
bool bj_g2[5005][5005],bj[5005];
void mo(int &x){ x=(x<0?x+mod:(x>=mod?x-mod:x)); }
int Add(int x,int y){ return x+y>=mod?x+y-mod:x+y; }
int Del(int x,int y){ return x-y<0?x-y+mod:x-y; }
int ksm(int x,int y){
    int ret=1;
    for(;y;x=1ll*x*x%mod,y>>=1) if(y&1) ret=1ll*ret*x%mod;
    return ret;
}
void dp(int u,int fa){
    mx[u]=1,dep[u]=dep[fa]+1,dfn[u]=++dfn[0],siz[u]=1;
    for(int i=0;i<=n;i++) f[u][i]=g[u][i]=g2[u][i]=bj_g2[u][i]=0;
    if(fa&&mp[u].size()==1){
        f[u][1]=1,us_f[u].push_back(1);
        return;
    }
    for(auto v:mp[u]){
        if(v==fa) continue;
        dp(v,u),mx[u]=max(mx[u],mx[v]+1),siz[u]+=siz[v];
    }
    reverse(mp[u].begin(),mp[u].end());
    int last=0;
    g2[0][0]=1;
    for(auto v:mp[u]){
        if(v==fa) continue;
        nxt[v]=last;
        for(int i:us_g2[last])
            for(int j:us_f[v]){
                if(!bj_g2[v][i+j]) us_g2[v].push_back(i+j),bj_g2[v][i+j]=1;
                mo(g2[v][i+j]+=1ll*f[v][j]*g2[last][i]%mod);
            }
        last=v;
    }
    reverse(mp[u].begin(),mp[u].end());
    g[u][0]=1;
    us_g[u].push_back(0);
    for(auto v:mp[u]){
        if(v==fa) continue;
        us=mp[0];
        for(int i:us_g[u])
            for(int j:us_g2[nxt[v]]){
                if(!bj[i+j]) us.push_back(i+j),bj[i+j]=1;
                mo(p[i+j]+=1ll*g[u][i]*g2[nxt[v]][j]%mod);
            }
        for(int i:us_f[v]){
            for(int j:us){
                int P=1ll*i*inv[i+j]%mod*p[j]%mod*f[v][i]%mod;
                mo(val[dfn[v]]-=P),mo(val[dfn[v]+siz[v]]+=P);
                mo(f[u][i+1]+=P);
            }
        }
        for(int i:us) p[i]=0,bj[i]=0;
        us=mp[0];
        for(int i:us_g[u])
            for(int j:us_f[v]){
                if(!bj[i+j]) us.push_back(i+j),bj[i+j]=1;
                mo(p[i+j]+=1ll*g[u][i]*f[v][j]%mod);
            }
        us_g[u]=us;
        for(int i:us) g[u][i]=p[i],p[i]=bj[i]=0;
    }
    for(int i=1;i<=n;i++) if(f[u][i]) us_f[u].push_back(i);
}
void work(){
    dfn[0]=0;
    for(int i=1;i<=n+1;i++) mp[i]=us_f[i]=us_g[i]=us_g2[i]=mp[0],val[i]=0;
    scanf("%d",&n);
    if(n==1){
        printf("0\n");
        return;
    }
    for(int i=1,u,v;i<n;i++) scanf("%d%d",&u,&v),mp[u].push_back(v),mp[v].push_back(u);
    dp(1,0);
    for(int i=1;i<=n;i++) mo(val[i]+=val[i-1]);
    int sum=0;
    for(int i=1;i<=n;i++) mo(sum+=Add(dep[i]-1,val[i]));
    printf("%d\n",sum);
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    inv[0]=1;
    us_g2[0].push_back(0);
    for(int i=1;i<=5000;i++) inv[i]=ksm(i,mod-2);
    int _;
    scanf("%d%d",&C,&_);
    while(_--) work();
}