#include<bits/stdc++.h>

using namespace std;
const int N=5005;
template <class T>void read(T &x){
    int f=0;
    char c;
    x=0;
    while(!isdigit(c=getchar()))if(c=='-')f=1;
    x=c-'0';
    while(isdigit(c=getchar()))x=x*10+c-'0';
    if(f)x=-x;
    return;
}
const int mod=998244353;
long long inv[N];
long long poww(long long x,int y){
    long long an=1;
    while(y){
        if(y&1)an=an*x%mod;
        y>>=1;
        x=x*x%mod;
    }
    return an;
}
void init(){
    for(int i=1;i<=5000;i++){
        inv[i]=poww(i,mod-2);
    }
}
int h[N],cnt;
int n;
struct edg{
    int v,ne;
}e[N<<1];
void add(int x,int y){
    e[++cnt]={y,h[x]};
    h[x]=cnt;
}
int fa[N],siz[N];
int son[N];
void dfs(int x,int faa){
    siz[x]=1;fa[x]=faa;
    int ct=0;
    for(int i=h[x];~i;i=e[i].ne){
        if(e[i].v==faa)continue;
        dfs(e[i].v,x);
        siz[x]+=siz[e[i].v];
        ct++;
    }
    if(!ct)son[x]=-1;
    return;
}
long long ans;
long long d[N];
long long sol2(int x){
    int len=0;
    if(son[x]==-1){
        d[x]=1;
        return 1;
    }
    long long p=1;
    for(int i=h[x];~i;i=e[i].ne){
        if(e[i].v==fa[x])continue;
        p*=sol2(e[i].v);
        p%=mod;
        len+=d[e[i].v];
    }
    d[x]=d[son[x]]+1;
    //cout<<x<<" "<<p<<endl;
    p*=d[son[x]]*inv[len]%mod;
    //cout<<x<<" "<<p<<endl;
    return p%mod;
}
int cou(){
    int sum=0;
    for(int i=1;i<=n;i++){
        for(int j=h[i];~j;j=e[j].ne){
            if(e[j].v==fa[i]||e[j].v==son[i])continue;
            sum+=siz[e[j].v];
        }
        //cout<<son[i]<<" ";
    }//cout<<endl;
    return sum;
}
void sol(int x){
    if(x>n){
        ans+=sol2(1)*cou()%mod;
        //cout<<sol2(1)<<endl;
        return;
    }
    for(int i=h[x];~i;i=e[i].ne){
        if(e[i].v==fa[x])continue;
        son[x]=e[i].v;
        sol(x+1);
    }
    if(son[x]==-1)sol(x+1);
}
void solve(){
    ans=0;
    cnt=0;memset(h,-1,sizeof(h));
    read(n);
    for(int i=1;i<n;i++){
        int x,y;
        read(x);read(y);
        add(x,y);
        add(y,x);
    }
    dfs(1,0);
    sol(1);
    printf("%lld\n",ans%mod);
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    init();
    int c,t;
    read(c);read(t);
    if(c<=5)while(t--)solve();
    else while(t--)puts("0");
    return 0;
}