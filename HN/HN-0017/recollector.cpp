#include<bits/stdc++.h>
using namespace std;
// #define int long long
#define pii pair<int,int> 
#define ll long long
#define All(v) v.begin(),v.end()
#define popc __builtin_popcount
#define lowbit(x) (x&-x)
#ifdef int
const int inf=1e18;
#else 
const int inf=1e9;
#endif
const int N=5005,mod=998244353;
int n,f[N][N],dep[N],res[N],siz[N];
vector<int> a[N];
inline int read(){
    int x(0),t(0);
    static char ch=getchar();
    while(!isdigit(ch)) t=ch=='-',ch=getchar();
    while(isdigit(ch)) x=(x<<1)+(x<<3)+(ch^48),ch=getchar();
    return t?-x:x;
}
inline void put(int x){
    if(x>=10) put(x/10);
    putchar(x%10+'0');
}
inline void Add(int &x,const int y){(x+=y)>=mod&&(x-=mod);}
inline int ksm(int a,int b){
    int x=1;
    while(b){
        if(b&1) x=1ll*x*a%mod;
        a=1ll*a*a%mod;
        b>>=1;
    }
    return x;
}
int d[N],g[N][N],s[N],h[N][N];
int inv[N],tmp[N];
inline void dfs(int x,int last){
    siz[x]=1;
    fill(f[x],f[x]+1+n,0);
    d[x]=1;
    vector<int> son;son.reserve(a[x].size());
    son.emplace_back(0);
    if(a[x].size()==1&&x!=1) return f[x][1]=1,void();
    for(int y:a[x]){
        if(y==last) continue;
        dep[y]=dep[x]+1;
        dfs(y,x);
        siz[x]+=siz[y];
        son.emplace_back(y);
        d[x]=max(d[x],d[y]+1);
    }
    g[0][0]=1;s[0]=0;
    for(int i=1;i<son.size();i++){
        int y=son[i];
        s[i]=s[i-1]+d[y];
        fill(g[i],g[i]+1+n,0);
        for(int j=1;j<=d[y];j++)
            if(f[y][j])
                for(int s=0;s<=::s[i-1];s++)
                    if(g[i-1][s]) Add(g[i][s+j],1ll*g[i-1][s]*f[y][j]%mod);
    }
    fill(h[son.size()],h[son.size()]+1+n,0);
    h[son.size()][0]=1;
    for(int i=son.size()-1;i;i--){
        int y=son[i];
        fill(h[i],h[i]+1+n,0);
        for(int j=1;j<=d[y];j++)
            if(f[y][j])
                for(int s=::s[son.size()-1]-::s[i-1];s>=j;s--) if(h[i+1][s-j]) Add(h[i][s],1ll*h[i+1][s-j]*f[y][j]%mod);
    }
    for(int i=1;i<son.size();i++){
        fill(tmp,tmp+1+n,0);
        int y=son[i];
        for(int j=0;j<=s[i-1];j++) if(g[i-1][j]) for(int k=0;k<=s[son.size()-1]-s[i];k++) if(h[i+1][k]) Add(tmp[j+k],1ll*g[i-1][j]*h[i+1][k]%mod);
        for(int k=1;k<=d[y];k++){
            if(f[y][k]){
                const int coef=1ll*f[y][k]*k%mod;
                int now=0;
                for(int j=s[son.size()-1];j>=k;j--){
                    if(tmp[j-k]){
                        const int tt=1ll*tmp[j-k]*inv[j]%mod;
                        Add(now,tt);
                    }
                }
                now=1ll*now*coef%mod;
                Add(res[y],now);
                Add(f[x][k+1],now);
            }
        }
    }
}
inline void work(){
    fill(a+1,a+1+n,vector<int>());
    for(int i=1;i<=n;i++) fill(f[i]+1,f[i]+1+d[i],0),res[i]=0;
    n=read();
    for(int i=1;i<=n;i++) inv[i]=ksm(i,mod-2);
    int flag=1;
    for(int i=1;i<n;i++){
        int x=read(),y=read();
        flag&=(y==x+1);
        a[x].emplace_back(y);
        a[y].emplace_back(x);
    }
    if(flag) return cout<<0<<'\n',void();
    dfs(1,0);
    int ans=0;
    for(int i=2;i<=n;i++) Add(ans,1ll*(mod-res[i])*siz[i]%mod),Add(ans,dep[i]);
    cout<<ans<<'\n';
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int _=read();
    int T=read();
    while(T--) work();
    return 0;
}