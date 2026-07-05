#include <bits/stdc++.h>
using namespace std;
#define ll long long
inline ll read(){
    ll x=0; char ch; bool f=0;
    while(((ch=getchar())<'0'||ch>'9')&&ch!='-') ;
    if(ch=='-') f=1;
    else x=(ch^48);
    while((ch=getchar())>='0'&&ch<='9') x=(x<<1)+(x<<3)+(ch^48);
    return f?-x:x;
}
bool st1;
const int N=5005+55,mod=998244353;
int n,head[N],tot;
struct edge{
    int nex,y;
}e[N<<1];
void add(int x,int y){
    e[++tot]={head[x],y}; head[x]=tot;
}
ll f[N][N];
int sz[N],mx[N];
ll C;
int son[N];
ll fir[N][N],sf[N][N],inv[N];
void re(){
    inv[0]=inv[1]=1;
    for(int i=2;i<N;i++){
        inv[i]=(mod-mod/i)*inv[mod%i]%mod;
    }
}
inline void ad(ll &x,ll y){
    x=(x+y)%mod;
}
ll ans;
int L[N],R[N];
int p1[N],p2[N];
void dfs(int x,int fa){
    sz[x]=1; mx[x]=1;
    for(int i=0;i<=n;i++) f[x][i]=0;
    for(int i=head[x];i;i=e[i].nex){
        int y=e[i].y;
        if(y==fa) continue;
        dfs(y,x);
        sz[x]+=sz[y];
        mx[x]=max(mx[x],mx[y]+1);
    }
    int cnt=0;
    for(int i=head[x];i;i=e[i].nex){
        int y=e[i].y;
        if(y==fa) continue;
        son[++cnt]=y;
    }
    if(!cnt){
        f[x][1]=1; return;
    }
    L[0]=0,R[cnt+1]=0;
    int s1=0;
    fir[0][0]=1;
    sf[cnt+1][0]=1;
    for(int i=1;i<=cnt;i++){
        int y=son[i];
        for(int k=0;k<=s1+sz[y];k++) fir[i][k]=0;
        for(int j=0;j<=sz[y];j++){
            for(int k=0;k<=s1;k++){
                ad(fir[i][j+k],fir[i-1][k]*f[y][j]);
            }
        }
        s1=s1+sz[y];
        L[i]=s1;
    }
    s1=0;
    for(int i=cnt;i>=1;i--){
        int y=son[i];
        for(int k=0;k<=s1+sz[y];k++) sf[i][k]=0;
        for(int j=0;j<=sz[y];j++){
            for(int k=0;k<=s1;k++){
                ad(sf[i][j+k],sf[i+1][k]*f[y][j]);
            }
        }
        s1=s1+sz[y];
        R[i]=s1;
    }
    for(int i=1;i<=cnt;i++){
        int y=son[i];
        int l1=0,r1=0;
        for(int l=0;l<=L[i-1];l++){
            if(fir[i-1][l]) p1[++l1]=l;
        }
        for(int r=0;r<=R[i+1];r++){
            if(sf[i+1][r]) p2[++r1]=r;
        }
        for(int j=0;j<=sz[y];j++){
            if(!f[y][j]) continue;
            for(int P=1;P<=l1;P++){
                int l=p1[P];
                ll s1=0;
                for(int Q=1;Q<=r1;Q++){
                    int r=p2[Q];
                    ad(s1,fir[i-1][l]*sf[i+1][r]%mod*inv[l+r+j]);
                }
                s1=s1*j%mod;
                ad(f[x][j+1],f[y][j]*s1);
                ad(ans,f[y][j]*(sz[x]-1-sz[y])%mod*s1);
            }
        }
    }
    // cout<<x<<":---------------\n";
}
void solve(){
    n=read();
    tot=0;
    for(int i=1;i<=n;i++) head[i]=0;
    for(int i=1;i<n;i++){
        int x=read(),y=read();
        add(x,y),add(y,x);
    }
    ans=0;
    C=0;
    dfs(1,0);
    // cout<<C<<"!!\n";
    printf("%lld\n",(ans%mod+mod)%mod);
}
bool st2;
int main(){
    // cout<<(&st1-&st2)/1024/1024; return 0;
    // system("diff -wB recollector1.ans recollector.out"); return 0;
    // double st=clock();
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    re();
    int c=read(),T=read();
    while(T--) solve();
    // cerr<<(clock()-st)/1e3<<"\n";
    return 0;
}
/*
chai gong xian
suan chu x -> fa[x] wei qin bian de gai lv he
f[x][i]biao shi x suo zai zhong lian chang wei i de gai lv
f[x][i]=\sum f[y][i]
------------------
mei ge dian zhi ding yi ge ye zi,
*/