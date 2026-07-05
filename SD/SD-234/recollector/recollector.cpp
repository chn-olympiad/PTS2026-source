#include<bits/stdc++.h>
#define int long long
#define fi first
#define se second
#define pii std::pair<int,int>
#define vint std::vector<int>
#define vpair std::vector<pii>
#define SZ(x) (x).size()
#define all(x) (x).begin(),(x).end()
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

const int inf=1e18,MOD1=998244353,MOD2=1e9+7,mod=998244353;

void inc(int&a,int b){a+=b;if(a>=mod)a-=mod;}
void dec(int&a,int b){a-=b;if(a<0)a+=mod;}

int ksm(int x,int y=mod-2,int p=mod){
    if(!y)return 1;
    int z=ksm(x,y>>1,p);
    z=z*z%p;
    if(y&1)z=z*x%p;
    return z;
}

const int maxn=5010;

int f[maxn][maxn],g[maxn][maxn],h[maxn][maxn],o[maxn],n,caseid,T,sz[maxn],ans[maxn],inv[maxn],
tlab,mx,NUM;

vint son[maxn],a[maxn];

// void solve(int rt,int l,int r,int tot,int lab){
//     if(l==r){
//         int id=son[rt][l];
//         ans[id]=0;
//         for(int j=1;j<=sz[id];j++)
//             for(int k=0;k<=tot;k++){
//                 int x=f[id][j]*o[tlab][k]%mod*inv[k+j]%mod*j%mod;
//                 inc(f[rt][j+1],x);
//                 inc(ans[id],x);
//             }
//         ans[id]=(mod+1-ans[id])%mod;
//         return ;
//     }
//     int mid=(l+r)>>1,las=tot;++tlab;
//     for(int i=0;i<=tot;i++)o[tlab][i]=o[lab][i];
//     for(int i=l;i<=mid;i++){
//         int id=son[rt][i];
//         for(int j=0;j<=tot+sz[id];j++)g[j]=0;
//         for(int j=0;j<=tot;j++)
//             for(int k=1;k<=sz[id];k++)inc(g[j+k],o[tlab][j]*f[id][k]%mod);
//         for(int j=0;j<=tot+sz[id];j++)o[tlab][j]=g[j];
//         tot+=sz[id];
//     }
//     solve(rt,mid+1,r,tot,tlab);
//     tlab++;tot=las;
//     for(int i=0;i<=tot;i++)o[tlab][i]=o[lab][i];
//     for(int i=mid+1;i<=r;i++){
//         int id=son[rt][i];
//         for(int j=0;j<=tot+sz[id];j++)g[j]=0;
//         for(int j=0;j<=tot;j++)
//             for(int k=1;k<=sz[id];k++)inc(g[j+k],o[tlab][j]*f[id][k]%mod);
//         for(int j=0;j<=tot+sz[id];j++)o[tlab][j]=g[j];
//         tot+=sz[id];
//     }
//     solve(rt,l,mid,tot,tlab);
// }

void dfs(int p,int fa){
    int s=0,fl=0;
    for(int i:a[p])if(i^fa)dfs(i,p),s+=sz[i],fl=1,son[p].eb(i);
    std::sort(all(son[p]),[](int x,int y)->bool{return sz[x]<sz[y];});
    // for(int i=0;i<=s+1;i++)g[0][i]=h[0][i]=0;
    for(int i=0;i<=s+1;i++)f[p][i]=0;
    if(!fl){
        f[p][1]=1;sz[p]=1;
        return ;
    }
    // tlab=1;
    // o[tlab][0]=1;
    // solve(p,0,SZ(son[p])-1,0,1);
    // chkmax(mx,tlab);
    for(int i=0;i<=s+1;i++)g[0][i]=h[0][i]=0;
    g[0][0]=h[0][0]=1;
    s=0;int las=0;
    for(int i:son[p])if(i^fa){
        for(int j=0;j<=s+sz[i];j++)o[j]=0;
        for(int j=0;j<=s;j++)
            for(int k=1;k<=sz[i];k++)inc(o[j+k],g[las][j]*f[i][k]%mod);
        s+=sz[i];
        for(int j=0;j<=s;j++)g[i][j]=o[j];
        las=i;
    }
    las=0;s=0;
    std::reverse(all(son[p]));
    for(int i:son[p])if(i^fa){
        for(int j=0;j<=s+sz[i];j++)o[j]=0;
        for(int j=0;j<=s;j++)
            for(int k=1;k<=sz[i];k++)inc(o[j+k],h[las][j]*f[i][k]%mod);
        s+=sz[i];
        for(int j=0;j<=s;j++)h[i][j]=o[j];
        las=i;
    }
    std::reverse(all(son[p]));
    int t=0;
    for(int i=0;i<SZ(son[p]);i++)if(son[p][i]^fa){
        int pre=0,suf=0,id=son[p][i];
        if(i)pre=son[p][i-1];
        if(i+1<SZ(son[p]))suf=son[p][i+1];
        // int iv=ksm(f[id][1]);
        // for(int i=0;i<=s-sz[id];i++){
        //     int u=h[las][i+1];
        //     for(int j=2;j<=sz[id]&&j<=i+1;j++)dec(u,f[id][j]*o[i+1-j]%mod);
        //     o[i]=u*iv%mod;
        // }
        for(int i=0;i<=s-sz[id];i++)o[i]=0;
        // for(int j=1;j<=s-sz[id];j++)
        //     for(int k=1;k<=sz[id]&&k<=j;k++)dec(o[j],f[id][k]*o[j-k]%mod);
        for(int j=0;j<=t;j++)if(g[pre][j])
            for(int k=0;k<=s-sz[id]-t;k++)inc(o[j+k],g[pre][j]*h[suf][k]%mod),NUM++;
        ans[id]=0;
        for(int j=1;j<=sz[id];j++)
            for(int k=0;k<=s-sz[id];k++){
                int x=f[id][j]*o[k]%mod*inv[k+j]%mod*j%mod;
                inc(f[p][j+1],x);
                inc(ans[id],x);
            }
        t+=sz[id];
        ans[id]=(mod+1-ans[id]);
    }
    sz[p]=s+1;
}

void pdfs(int p,int fa){
    for(int i:a[p])if(i^fa)inc(ans[i],ans[p]),pdfs(i,p);
}

bool Men;

signed main(){
    freopen("recollector.in","r",stdin),freopen("recollector.out","w",stdout);
    debug("%.6lfMB\n",(&Mbe-&Men)/1048576.0);
    for(int i=1;i<maxn;i++)inv[i]=ksm(i);
    read(caseid),read(T);
    while(T--){
        read(n);
        for(int i=1;i<=n;i++)a[i].clear(),son[i].clear();
        for(int i=1;i<n;i++){
            int u,v;
            read(u),read(v);
            a[u].eb(v),a[v].eb(u);
        }
        dfs(1,0);
        pdfs(1,0);
        int Ans=0;
        for(int i=1;i<=n;i++)inc(Ans,ans[i]);
        println(Ans);
        // debug("%lld\n",NUM);
    }
    debug("%.6lfms\n",1e3*clock()/CLOCKS_PER_SEC);
}