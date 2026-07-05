#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
template<class T>
void in(T &x){
    x=0; int f=1; char c=getchar();
    while(c<'0'||c>'9'){
        if(c=='-') f=-1;
        c=getchar();
    }
    while(c>='0'&&c<='9'){
        x=x*10+c-'0';
        c=getchar();
    }
    x*=f;
}
const int N=5010,Mod=998244353;
void upd(int &x,int y){
    x+=y;
    if(x>=Mod) x-=Mod;
}
ll ksm(ll a,ll b){
    ll res=1;
    while(b){
        if(b&1) res=res*a%Mod;
        a=a*a%Mod; b>>=1;
    }
    return res;
}
vector<int> g[N];
int inv[N];
int n,u,v,hi[N],son[N],sz[N];
int f[N][N],tmp[N],tmp2[N];
ll ans=0;//,tot=0;
void dfs(int u,int fa){
    // printf("%d %d\n",u,fa);
    hi[u]=1; sz[u]=1; son[u]=0;
    int mx=0;
    for(int v:g[u]){
        if(v==fa) continue;
        dfs(v,u);
        sz[u]+=sz[v];
        if(hi[v]>hi[son[u]]) son[u]=v;
        mx=max(mx,hi[v]);
    }
    hi[u]+=hi[son[u]];
}
void solve(int u,int fa){
    f[u][0]=1;
    if(!son[u]){
        f[u][0]=0;
        f[u][1]=1;
        return;
    }
    int cnt=0;
    for(int v:g[u]){
        if(v==fa||v==son[u]) continue;
        solve(v,u);
        cnt+=hi[v];
        for(int i=cnt;i>=0;i--){
            f[u][i]=0;
            for(int j=1;j<=hi[v]&&j<=i;j++)
                upd(f[u][i],f[v][j]*(ll)f[u][i-j]%Mod);//,tot++;
        }
    }
    solve(son[u],u);
    memset(tmp,0,sizeof(tmp));
    for(int i=1;i<=hi[son[u]];i++){
        for(int j=0;j<=cnt;j++){
            ll p=f[u][j]*(ll)f[son[u]][i]%Mod;
            p=p*inv[i+j]%Mod*i%Mod;
            // printf("node%d %d %d %lld\n",u,i,j,p);
            upd(tmp[i+1],p);
            (ans+=p*sz[son[u]])%=Mod;
            // tot++;
        }
    }
    cnt+=hi[son[u]];
    for(int i=cnt;i>=0;i--){
        f[u][i]=0;
        for(int j=max(1,i-cnt+hi[son[u]]);j<=hi[son[u]]&&j<=i;j++)
            upd(f[u][i],f[son[u]][j]*(ll)f[u][i-j]%Mod);//,tot++;
    }
    // printf("P %d: ",u);
    // for(int i=0;i<=cnt;i++) printf("%d ",f[u][i]);
    // putchar('\n');
    // printf("A %d: ",u);
    // for(int i=0;i<=hi[u];i++) printf("%d ",tmp[i]);
    // putchar('\n');
    for(int v:g[u]){
        if(v==fa||v==son[u]) continue;
        int cur,iv;
        for(int i=0;i<=hi[v];i++)
            if(f[v][i]){
                cur=i;
                break;
            }
        memset(tmp2,0,sizeof(int)*(cnt+2));
        iv=ksm(f[v][cur],Mod-2);
        // printf("cur=%d iv=%d\n",cur,iv);
        // for(int i=0;i<=hi[v];i++) printf("%d ",f[v][i]); putchar('\n');
        for(int i=cur;i<=cur+cnt-hi[v];i++){
            ll sum=0;
            for(int j=0;j<=min(i,hi[v]);j++) (sum+=f[v][j]*(ll)tmp2[i-j])%=Mod;//,tot++;
            tmp2[i-cur]=(f[u][i]-sum+Mod)*iv%Mod;
        }
        // putchar('\n');
        // for(int i=0;i<=cnt-hi[v];i++) printf("%d ",tmp2[i]); putchar('\n');
        for(int i=1;i<=hi[v];i++){
            for(int j=0;j<=cnt-hi[v];j++){
                ll p=tmp2[j]*(ll)f[v][i]%Mod;
                p=p*inv[i+j]%Mod*i%Mod;
                upd(tmp[i+1],p);
                (ans+=p*sz[v])%=Mod;
                // tot++;
            }
        }
    }
    for(int i=0;i<=hi[u];i++) f[u][i]=tmp[i];
    for(int i=hi[u]+1;i<=n;i++) f[u][i]=0;
    cnt=0;
    for(int i=1;i<=n;i++) (cnt+=f[u][i])%=Mod;
    // printf("B %d: ",u);
    // for(int i=0;i<=hi[u];i++) printf("%d ",f[u][i]);
    // putchar('\n');
}
void work(){
    in(n);
    for(int i=1;i<=n;i++)
        memset(f[i],0,sizeof(f[i]));
    for(int i=1;i<=n;i++) g[i].clear();
    for(int i=1;i<n;i++){
        in(u); in(v);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    ans=0; ll ans2=0;
    dfs(1,0);
    solve(1,0);
    ll cnt=0;
    for(int i=0;i<=n;i++) (cnt+=f[1][i])%=Mod;
    // if(cnt!=1) printf("BAD %lld\n",cnt);
    for(int i=2;i<=n;i++) ans2+=sz[i];
    printf("%lld\n",(ans2-ans+Mod)%Mod);
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    for(int i=1;i<=5000;i++) inv[i]=ksm(i,Mod-2);
    int c,t;
    in(c); in(t);
    while(t--) work();
    // printf("%lld\n",tot);
    return 0;
}