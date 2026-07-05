#include<bits/stdc++.h>
using namespace std;
#define int long long
const int P=998244353,N=5005;

int read(){
    int ans=0;
    char c=getchar();
    bool f=0;
    for(;!isdigit(c);c=getchar())if(c=='-')f=1;
    for(;isdigit(c);c=getchar())ans=(ans<<=1)+(ans<<2)+(c^48);
    return f?-ans:ans;
}

void print(int x){
    if(x<0)x=-x,putchar('-');
    if(x>9)print(x/10);
    putchar(x%10|48);
}

// bool f1;
int f[N][N],h[N],n,siz[N],len[N],ans,etot,iv[N];
struct edge{
    int nxt,to;
}e[N<<1];

int power(int x,int y){
    int ans=1;
    while(y){
        if(y&1)ans=ans*x%P;
        x=x*x%P;
        y>>=1;
    }
    return ans;
}

void adde(int u,int v){
    static int i=0;
    e[++i]={h[u],v};
    h[u]=i;
}

inline void ad(int &x,int y){
    x+=y;x=x>=P?x-P:x;
}

struct poly{
    int f[N],n;
    poly(int nn=1){
        n=nn;
        for(int i=0;i<=n;++i)f[i]=0;
    }
    void operator=(const poly &n1){
        n=n1.n;
        for(int i=0;i<=n;++i)f[i]=n1.f[i];
    }
    
    poly operator*(const poly &n1)const{
        poly ans(n+n1.n);
        for(int i=0;i<=n;++i)
            for(int j=0;j<=n1.n;++j)
                ad(ans.f[i+j],f[i]*n1.f[j]%P);
        return move(ans);
    }

    poly operator/(const poly &n1)const{
        poly ans(n-n1.n),an=*this;
        int inv=power(n1.f[n1.n],P-2);
        for(int i=n-n1.n;i>=0;--i){
            ans.f[i]=an.f[i+n1.n]*inv%P;
            for(int j=n1.n-1;j>=1;--j)
                an.f[i+j]=(an.f[i+j]+P-ans.f[i]*n1.f[j]%P)%P;
        }
        return move(ans);
    }

    void output(){
        for(int i=0;i<=n;++i)cout<<f[i]<<" ";cout<<endl;
    }
}fp[N];

void dfs(int u,int fa){
    siz[u]=1;len[u]=1;
    f[u][1]=1;
    int ss=0;
    poly gg(0);gg.f[0]=1;
    for(int i=h[u],v;i;i=e[i].nxt){
        v=e[i].to;if(v==fa)continue;
        dfs(v,u);
        gg=gg*fp[v];
        siz[u]+=siz[v];
    }
    if(siz[u]>1)f[u][1]=0;

    for(int i=h[u],v;i;i=e[i].nxt){
        v=e[i].to;if(v==fa)continue;
        poly g=gg/fp[v];
        // for(int i=h[u],vv;i;i=e[i].nxt){
        //     vv=e[i].to;if(vv==fa||vv==v)continue;
        //     g=g*fp[vv];
        // }
        int p=0;
        for(int i=0;i<=g.n;++i){
            for(int j=1;j<=len[v];++j){
                int np=g.f[i]*f[v][j]%P*j%P*iv[i+j]%P;
                ad(p,np);
                ad(f[u][j+1],np);
            }
        }
        int pp=(P+1-p)%P;
        len[u]=max(len[u],len[v]+1);
        ad(ans,pp*siz[v]%P);
    }
    fp[u].n=len[u];
    for(int i=0;i<=len[u];++i)fp[u].f[i]=f[u][i];
}

void work(){
    n=read();etot=0;ans=0;
    for(int i=1;i<=n;++i)
        h[i]=0;
    for(int i=1,u,v;i<n;++i)
        u=read(),v=read(),adde(u,v),adde(v,u);
    memset(f,0,sizeof(f));
    dfs(1,0);
    print(ans);putchar('\n');
}
// bool f2=0;

signed main(){
    // int siz=&f2-&f1;
    // cout<<" siz:"<<siz/1024/1024<<" MB"<<endl;
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    // int x=clock();
    for(int i=1;i<N;++i)iv[i]=power(i,P-2);
    int c=read(),T=read();
    while(T--)work();
    // int y=clock();
    // cerr<<" time:"<<y-x<<endl;
    return 0;
}
/*
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

*/