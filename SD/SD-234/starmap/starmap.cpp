#include "starmap.h"
#include<bits/stdc++.h>
// #define int long long
#define fi first
#define se second
#define pii std::pair<int,int>
#define SZ(x) (x).size()
#define all(x) (x).begin(),(x).end()
#define vint std::vector<int>
#define vpair std::vector<pii>
#define eb emplace_back
#define debug(...) fprintf(stderr,##__VA_ARGS__)

template<typename T>
void read(T&a){
    a=0;
    int f=1;
    char c=getchar();
    while(c<'0'||c>'9'){
        if(c=='-')f=-1;
        c=getchar();
    }
    while(c>='0'&&c<='9')a=a*10+(c-'0'),c=getchar();
    a*=f;
}

std::stack<char>st;
template<typename T>
void print(T a){
    if(a==0)putchar('0');
    if(a<0)putchar('-'),a=-a;
    while(a)st.push('0'+a%10),a/=10;
    while(SZ(st))putchar(st.top()),st.pop();
}

template<typename T>
void printsp(T a){
    print(a),putchar(' ');
}

template<typename T>
void println(T a){
    print(a),putchar('\n');
}

template<typename T,typename I>
bool chkmax(T&a,I b){
    if(a<b)return a=b,1;
    return 0;
}

template<typename T,typename I>
bool chkmin(T&a,I b){
    if(a>b)return a=b,1;
    return 0;
}

template<typename T,typename I>
void addedge(std::vector<T>&vec,I u,I v){vec[u].eb(v);}

template<typename T,typename I,typename K>
void addedge(std::vector<T>&vec,I u,I v,K w){vec[u].eb(v,w);}

template<typename T,typename I>
void addd(std::vector<T>&vec,I u,I v){addedge(vec,u,v),addedge(vec,v,u);}

template<typename T,typename I,typename K>
void addd(std::vector<T>&vec,I u,I v,K w){addedge(vec,u,v,w),addedge(vec,v,u,w);}

bool Mbe;

#define ll long long

const int inf=1e9,MOD1=998244353,MOD2=1e9+7;

const int maxn=510;

int h[maxn][maxn],n,m,k,p,g[1<<18];

bool Men;

#define popc __builtin_popcount

void init(int c,int t){

}

namespace k3{
int f[maxn][maxn][maxn],num[4],e[maxn][maxn][4];
// std::set<std::pair<int,ll> >mst;
// std::priority_queue<std::pair<int,ll>,std::vector<std::pair<int,ll>,std::greater<std::pair,int,ll> >pq;
// std::vector<ll>w[4];
std::set<pii>w[4];
ll hsh(int a,int b,int c){return 501ll*501ll*a+501ll*b+c;}
void clear(){
    // while(SZ(pq))pq.pop();
    memset(f,0,sizeof(f));memset(num,0,sizeof(num));memset(e,0,sizeof(e));
    w[0].clear(),w[1].clear(),w[2].clear(),w[3].clear();
    for(int a=1;a<=n;a++)
        for(int b=a+1;b<=n;b++)
            for(int c=b+1;c<=n;c++)e[a][b][0]++;
    for(int a=1;a<=n;a++)for(int b=a+1;b<n;b++)w[0].insert({a,b});
}
int get(ll i){
    int a,b,c;
    c=i%501,i/=501;
    b=i%501,i/=501;
    a=i%501;
    return f[a][b][c];
}
void set0(int u,int v){
    h[u][v]=0;
    for(int W=1;W<=n;W++)if(W!=u&&W!=v){
        int a=std::min(std::min(u,v),W),c=std::max(std::max(u,v),W),b=u^v^W^a^c;
        assert(a!=b&&b!=c&&a!=c);
        e[a][b][f[a][b][c]]--;
        if(!e[a][b][f[a][b][c]])w[f[a][b][c]].erase({a,b});
        f[a][b][c]--;
        assert(f[a][b][c]>=0);
        if(!e[a][b][f[a][b][c]])w[f[a][b][c]].insert({a,b});
        e[a][b][f[a][b][c]]++;
    }
}
void set1(int u,int v){
    h[u][v]=1;
    // debug("u=%d v=%d\n",u,v);
    for(int W=1;W<=n;W++)if(W!=u&&W!=v){
        int a=std::min(std::min(u,v),W),c=std::max(std::max(u,v),W),b=u^v^W^a^c;
        assert(a!=b&&b!=c&&a!=c);
        e[a][b][f[a][b][c]]--;
        // debug("%d\n",e[a][b][f[a][b][c]]);
        if(!e[a][b][f[a][b][c]])w[f[a][b][c]].erase({a,b});//,debug("%d erase %d %d\n",f[a][b][c],a,b);
        f[a][b][c]++;
        // debug("a=%d b=%d c=%d f=%d\n",a,b,c,f[a][b][c]);
        assert(f[a][b][c]<=3);
        if(!e[a][b][f[a][b][c]])w[f[a][b][c]].insert({a,b});
        e[a][b][f[a][b][c]]++;
    }
}
std::pair<int,ll>get(){
    if(SZ(w[0])){
        auto z=*w[0].begin();
        int a=z.fi,b=z.se,C=-1;
        assert(e[a][b][0]);
        for(int c=b+1;c<=n;c++)if(f[a][b][c]==0){C=c;break;}
        // debug("a=%d b=%d c=%d\n",a,b,C);
        return {0,hsh(a,b,C)};
    }
    if(SZ(w[1])){
        auto z=*w[1].begin();
        int a=z.fi,b=z.se,C=-1;
        for(int c=b+1;c<=n;c++)if(f[a][b][c]==1){C=c;break;}
        return {1,hsh(a,b,C)};
    }
    return {2,-1};
}
void solve(){
    // debug("ok\n");
    clear();
    int ans=0;std::vector<ll> Ans;
    // debug("ok\n");
    for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)if(h[i][j])set1(i,j),ans++;
    for(int i=1;i<=p;i++){
        auto z=get();
        // debug("i=%d %d %lld\n",i,z.fi,z.se);
        if(z.fi>1)break;
        ans+=3-2*z.fi;
        int a,b,c;
        ll lz=z.se;
        c=z.se%501,z.se/=501;
        b=z.se%501,z.se/=501;
        a=z.se%501;
        // debug("a=%d b=%d c=%d\n",a,b,c);
        // if(i>30)exit(0);
        if(h[a][b])set0(a,b);
        else set1(a,b);
        if(h[a][c])set0(a,c);
        else set1(a,c);
        if(h[b][c])set0(b,c);
        else set1(b,c);
        // debug("push %lld\n",lz);
        Ans.eb(lz);
    }
    // debug("ans=%d\n",ans);
    report(ans);
    for(ll i:Ans){
        int a,b,c;
        c=i%501,i/=501;
        b=i%501,i/=501;
        a=i%501;
        // debug("a=%d b=%d c=%d\n",a,b,c);
        vint v;v.eb(a),v.eb(b),v.eb(c);
        invert(v);
    }
}
}

vint opt,opt2,Ans;

int mat[maxn][maxn],Mat[maxn][maxn],ans;

void apply(int x){
    vint v;
    for(int i=1;i<=n;i++)if((x>>(i-1))&1)v.eb(i);
    for(int i=0;i<SZ(v);i++)
        for(int j=i+1;j<SZ(v);j++)mat[v[i]][v[j]]^=1;
}

void apply(){
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++)mat[i][j]=Mat[i][j];
    for(int i:opt2)apply(i);
    int tot=0;
    for(int i=1;i<=n;i++)
        for(int j=i+1;j<=n;j++)if(mat[i][j])tot++;
    if(chkmax(ans,tot))Ans=opt2;
}

void dfs(int now,int l){
    if(now==SZ(opt)||(!l)){
        apply();
        return ;
    }
    dfs(now+1,l);
    opt2.eb(opt[now]),dfs(now+1,l-1),opt2.pop_back();
}

void starmap(int N,int M,int K,int P,vint u,vint v){
    // debug("%.6lfMB\n",(&Mbe-&Men)/1048576.0);
    n=N,m=M,k=K,p=P,ans=0;
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)h[i][j]=Mat[i][j]=0;
    for(int i=0;i<m;i++){
        if(u[i]>v[i])std::swap(u[i],v[i]);
        h[u[i]][v[i]]=Mat[u[i]][v[i]]=1,ans++;
    }
    opt.clear();Ans.clear();
    for(int i=0;i<(1<<n);i++)if(popc(i)==k)opt.eb(i);
    // debug("s=%d\n",SZ(opt));
    vint V;
    for(int i=1;i<=p;i++){
        int mx=-inf,ch=-1;
        for(int j=0;j<(1<<n);j++)if(popc(j)==k){
            V.clear();g[j]=0;
            for(int k=1;k<=n;k++)if((j>>(k-1))&1)V.eb(k);
            for(int p=0;p<k;p++)for(int q=p+1;q<k;q++)
                if(h[V[p]][V[q]])g[j]--;
                else g[j]++;
            if(chkmax(mx,g[j]))ch=j;
        }
        if(mx<=0)break;
        V.clear();
        for(int k=1;k<=n;k++)if((ch>>(k-1))&1)V.eb(k);
        for(int p=0;p<k;p++)for(int q=p+1;q<k;q++)
            h[V[p]][V[q]]^=1;
        ans+=mx;
        Ans.eb(ch);
    }
    dfs(0,4);
    report(ans);
    for(int i:Ans){
        vint v;
        for(int j=1;j<=n;j++)if((i>>(j-1))&1)v.eb(j);
        invert(v);
    }
    // debug("%.6lfms\n",1e3*clock()/CLOCKS_PER_SEC);
}