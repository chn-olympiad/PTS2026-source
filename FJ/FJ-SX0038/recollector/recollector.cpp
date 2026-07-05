#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=5010;
const ll p=998244353;
inline ll read(){
    ll x=0,y=1;
    char c=getchar();
    while(c<'0'||c>'9'){
        if(c=='-') y=-y;
        c=getchar();
    }
    while('0'<=c&&c<='9'){
        x=(x<<1)+(x<<3)+(c^48);
        c=getchar();
    }
    return x*y;
}
void write(ll x){
    if(x<0) putchar('-'),x=-x;
    if(x>9) write(x/10);
    putchar('0'+x%10);
}
ll n;
ll e[N<<1],ne[N<<1],h[N],tot;
ll f[N][N],g[N];
ll F[N][N],G[N];
ll tmp[N],Tmp[N];
ll siz[N],len[N];

ll invn[N];
vector<ll> v;

// f: gailv g: qiwang

ll power(ll x,ll y){
    ll res=1;
    for(;y;y>>=1){
        if(y&1) res=res*x%p;
        x=x*x%p;
    }
    return res;
}

void add(ll x,ll y){
    e[++tot]=y,ne[tot]=h[x],h[x]=tot;
}

void Del(ll v,ll u){
    ll pos=0;
    while(f[v][pos]==0) pos++;
    for(int j=0;j<=siz[u]-len[v];j++){
        for(int k=min(len[v],j+pos);k>pos;k--){
            g[j+pos]=(g[j+pos]-g[j+pos-k]*f[v][k]%p+p)%p;
            G[j+pos]=(G[j+pos]-G[j+pos-k]*f[v][k]%p-g[j+pos-k]*(F[v][k]+f[v][k]*siz[v]%p)%p+2*p)%p;
        }
        g[j]=g[j+pos]*power(f[v][pos],p-2)%p;
        G[j]=((G[j+pos]-g[j]*(F[v][pos]+f[v][pos]*siz[v]%p))%p*power(f[v][pos],p-2)%p+p)%p;
    }
    for(int i=siz[u]-len[v]+1;i<=siz[u];i++) g[i]=G[i]=0;
}
void Add(ll v,ll u){
    for(int j=0;j<=siz[u]-len[v];j++) tmp[j]=g[j],Tmp[j]=G[j],g[j]=G[j]=0;
    for(int j=0;j<=siz[u]-len[v];j++){
        for(int k=1;k<=len[v];k++){
            g[j+k]=(g[j+k]+tmp[j]*f[v][k]%p)%p;
            G[j+k]=(G[j+k]+Tmp[j]*f[v][k]+tmp[j]*(F[v][k]+f[v][k]*siz[v]%p))%p;
        }
    }
}

void dfs(ll u,ll fa){
    siz[u]=len[u]=0;
    for(int i=0;i<=n;i++) f[u][i]=F[u][i]=0;
    for(int i=h[u];i!=0;i=ne[i]){
        if(e[i]==fa) continue;
        dfs(e[i],u);
    }
    v.clear();
    for(int i=h[u];i!=0;i=ne[i]){
        if(e[i]==fa) continue;
        v.push_back(e[i]);
    }
    sort(v.begin(),v.end(),[&](ll x,ll y)->bool{return len[x]<len[y];});
    if(v.size()>2){
        ll x=v.back();v.pop_back();
        reverse(v.begin(),v.end());
        v.push_back(x);
    }

    for(int i=1;i<=n;i++) g[i]=G[i]=0;g[0]=1,G[0]=0;
    if(v.size()) siz[u]+=len[v[0]];
    for(int i=1;i<v.size();i++){
        for(int j=0;j<=siz[u];j++) tmp[j]=g[j],Tmp[j]=G[j],g[j]=G[j]=0;
        for(int j=0;j<=siz[u];j++){
            for(int k=1;k<=len[v[i]];k++){
                g[j+k]=(g[j+k]+tmp[j]*f[v[i]][k]%p)%p;
                G[j+k]=(G[j+k]+Tmp[j]*f[v[i]][k]+tmp[j]*(F[v[i]][k]+f[v[i]][k]*siz[v[i]]%p))%p;
            }
        }
        siz[u]+=len[v[i]];
    }
    if(v.size()){
        for(int i=0;i<v.size();i++){
            for(int j=0;j<=siz[u]-len[v[i]];j++){
                for(int k=1;k<=len[v[i]];k++){
                    f[u][k+1]=(f[u][k+1]+g[j]*f[v[i]][k]%p*invn[j+k]%p*k)%p;
                    F[u][k+1]=(F[u][k+1]+(g[j]*F[v[i]][k]+G[j]*f[v[i]][k])%p*invn[j+k]%p*k)%p;
                }
            }
            if(i!=v.size()-1){
                Add(v[i],u);
                Del(v[i+1],u);
            }
        }
    }
    else f[u][1]=1;
    siz[u]=1;
    for(int i=0;i<v.size();i++) len[u]=max(len[u],len[v[i]]),siz[u]+=siz[v[i]];
    len[u]++;
}

void solve(){
    n=read();
    for(int i=1;i<=n;i++) invn[i]=power(i,p-2),h[i]=0;tot=0;
    for(int i=1;i<n;i++){
        ll x=read(),y=read();
        add(x,y),add(y,x);
    }
    dfs(1,0);
    ll ans=0;
    for(int i=0;i<=len[1];i++) ans=(ans+F[1][i])%p;
    write(ans),putchar('\n');
}

int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    read();ll T=read();
    while(T--) solve();
    return 0;
}