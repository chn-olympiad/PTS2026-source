#include<bits/stdc++.h>
#define int long long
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

const int inf=1e18,MOD1=998244353,MOD2=1e9+7;

const int maxn=1e5+10;

int caseid,n,m,f[maxn][20],dep[maxn],d[maxn],near[maxn],cmx[maxn],RT;

vint a[maxn];

void dfs(int p,int fa){
    near[p]=0,cmx[p]=-inf;
    f[p][0]=fa;dep[p]=dep[fa]+1;
    for(int i:a[p])if(i^fa){
        dfs(i,p);
        if(near[i]+1>near[p])cmx[p]=near[p],near[p]=near[i]+1;
        else if(near[i]+1>cmx[p])cmx[p]=near[i]+1;
        else if(cmx[i]+1>cmx[p])cmx[p]=cmx[i]+1;
    }
    // debug("p=%lld near=%lld cmx=%lld\n",p,near[p],cmx[p]);
}

void Dfs(int p,int fa,int g){
    int num=0;
    for(int i:a[p])if(i^fa){
        if(near[p]!=near[i]+1)Dfs(i,p,std::max(g,near[p])+1);
        else Dfs(i,p,std::max(g,cmx[p])+1);
    }
    chkmax(near[p],g);
}

void init(){
    RT=1;
    for(int i=1;i<=n;i++)if(d[i]>1)RT=i;
    // debug("RT=%lld\n",RT);
    dfs(RT,0);
    Dfs(RT,0,-inf);
    for(int j=1;j<20;j++)
        for(int i=1;i<=n;i++)f[i][j]=f[f[i][j-1]][j-1];
}

int lca(int x,int y){
    if(dep[x]<dep[y])std::swap(x,y);
    for(int i=19;~i;i--)
        if(dep[f[x][i]]>=dep[y])x=f[x][i];
    if(x==y)return x;
    for(int i=19;~i;i--)
        if(f[x][i]^f[y][i])x=f[x][i],y=f[y][i];
    return f[x][0];
}

int DIS(int x,int y){return dep[x]+dep[y]-2*dep[lca(x,y)]+1;}

namespace sub1{
const int mod=1e9+7,base=998244353,mod0=1e9+9,base0=base;
void inc(int&a,int b){a+=b;if(a>=mod)a-=mod;}
struct info{
    int id,t,r;
    info(){}
    info(int id_,int t_,int r_){id=id_,t=t_,r=r_;}
};
std::vector<info>v[maxn];
vint son[maxn];
int h[maxn],h0[maxn],ans[maxn],ht[maxn];
int compare(int x,int y){//0:x<y 1:x>y 2:x=y
    if(ht[x]>ht[y])return 1;
    if(ht[x]<ht[y]) return 0;
    // if(h[x]==h[y]&&h0[x]==h0[y])return 2;
    int mi=std::min(SZ(son[x]),SZ(son[y]));
    for(int i=0;i<mi;i++){
        int k=compare(son[x][i],son[y][i]);
        if(k==2)continue;
        return k;
    }
    if(SZ(son[x])>SZ(son[y]))return 1;
    else if(SZ(son[x])<SZ(son[y]))return 0;
    return 2;
}
void dfs(int p,int fa){
    ht[p]=1;
    for(int i:a[p])if(i^fa)son[p].eb(i),dfs(i,p),chkmax(ht[p],ht[i]+1);
    std::sort(all(son[p]),[](int x,int y){return compare(x,y)!=0;});
    h[p]=h0[p]=1;
    for(int i:son[p])h[p]=h[p]*base+h[i],h[p]%=mod,h0[p]=h0[p]*base0+h0[i],h0[p]%=mod0;
}
int qwq[maxn],num;
void Solve(int rt){
    if(caseid>=3&&caseid<=4){
        if(d[rt]==1){
            for(info i:v[rt]){
                int t=i.t;
                if(t==rt)ans[i.id]=1;
                else if(DIS(t,rt)==2)ans[i.id]=1;
                else ans[i.id]=0;
            }
            return ;
        }
        int id=0;
        for(int i:a[rt])if(near[i]<=near[rt])id=i;
        if(id){
            for(info i:v[rt]){
                int t=i.t;
                if(t==rt)ans[i.id]=1;
                else if(DIS(t,rt)>2)ans[i.id]=0;
                else if(id==t)ans[i.id]=1;
                else ans[i.id]=0;
            }
            return ;
        }
    }
    for(int i=1;i<=n;i++)son[i].clear();
    dfs(rt,0);
    vint w;
    for(int i:son[rt])w.eb(ht[i]);
    int las=-1;std::sort(all(w));
    for(int i:w)if(i==las){num++;break;}else las=i;
    for(info i:v[rt]){
        int t=i.t,r=i.r,rk=1;
        for(int j=1;j<=n&&rk<=r;j++)if(compare(j,t)==1)rk++;
        if(rk<=r)ans[i.id]=1;
        else ans[i.id]=0;
    }
}
// void move(int x,int y){

// }
void solve(){
    read(m);
    for(int i=1;i<=m;i++){
        int s,t,r,ox,oy;read(s),read(t),read(ox),read(oy),read(r);
        v[s].eb(info(i,t,r));
    }
    num=0;
    for(int i=1;i<=n;i++)Solve(i);
    for(int i=1;i<=m;i++)println(ans[i]);
}
}

namespace sub3{
void solve(){
    read(m);
    while(m--){
        int s,t,r,ox,oy;read(s),read(t),read(ox),read(oy),read(r);
        // assert(r==1);
        if(ox==0&&oy==0){
            if(s==t)println(1);
            else println(0);
            continue;
        }
        if(ox==0||oy==0)println(1);
        else println(DIS(s,t));
    }
}
}

namespace sub2{
int rt;
vint get(int x,int y,int o){
    if(o==0)return (vint){x};
    if(x==rt&&y==rt)return (vint){x};
    if(x==rt||y==rt)return (vint){x,y};
    return (vint){x,y,rt};
}
void solve(){
    rt=1;
    for(int i=2;i<=n;i++)if(d[i]>1)rt=i;
    read(m);
    while(m--){
        int s,t,r,ox,oy,ans=0;read(s),read(t),read(ox),read(oy),read(r);
        vint A=get(s,t,ox),B=get(t,s,oy);
        for(int i:A)
            for(int j:B)if(DIS(i,j)<=r)ans++;
        println(ans);
    }
}
}

bool Men;

signed main(){
    freopen("industry.in","r",stdin),freopen("industry.out","w",stdout);
    debug("%.6lfMB\n",(&Mbe-&Men)/1048576.0);
    read(caseid),read(n);
    for(int i=1;i<n;i++){
        int u,v;
        read(u),read(v);
        a[u].eb(v),a[v].eb(u);
        d[u]++,d[v]++;
    }
    init();
    if(caseid==1){
        sub2::solve();
        return 0;
    }
    if(caseid==2){
        sub3::solve();
        return 0;
    }
    if(caseid>=3||caseid<=8){
        sub1::solve();
        return 0;
    }
    debug("%.6lfms\n",1e3*clock()/CLOCKS_PER_SEC);
}