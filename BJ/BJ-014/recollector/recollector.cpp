//12:35 E:48~100 rp++ happy AFO
#include<bits/stdc++.h>
using namespace std;
const int N=5005,M=5000,mod=998244353;
inline int read(){
    int x=0,w=1;
    char ch=getchar();
    for(;ch<'0'||'9'<ch;ch=getchar())if(ch=='-')w=-1;
    for(;'0'<=ch&&ch<='9';ch=getchar())x=10*x+ch-'0';
    return x*w;
}
struct edge{int to,nxt;}e[N<<1];
int n,jc[N],inv[N],tot,head[N],siz[N],dep[N],a[N][N],f[N][N],g[N][N],psz[N],nsz[N],h[N],ans;
vector<int>s[N];
inline int add(int a,int b){return a+=b,a>=mod?a-mod:a;}
inline int del(int a,int b){return a-=b,a<0?a+mod:a;}
inline int mul(long long a,int b){return a*=b,a>=mod?a%mod:a;}
inline int KSM(int a,int b){
    int res=1;
    while(b){
        if(b&1)res=mul(res,a);
        a=mul(a,a),b>>=1;
    }return res;
}
void Add(int u,int v){e[++tot].to=v,e[tot].nxt=head[u],head[u]=tot;}
void DFS(int u,int fa){
    siz[u]=dep[u]=1,s[u].clear(),s[u].push_back(0);
    for(int i=head[u],v;i;i=e[i].nxt)if((v=e[i].to)!=fa)
        s[u].push_back(v),DFS(v,u),siz[u]+=siz[v],dep[u]=max(dep[u],dep[v]+1);
}
void dfs(int u){
    int m=s[u].size();
    if(m<=1){a[u][1]=1;return;}
    for(int i=1;i<m;++i)dfs(s[u][i]);
    for(int i=0,sz=0;i<=m;++i){
        for(int i=1;i<m;++i)sz+=dep[s[u][i]];
        for(int j=0;j<=sz;++j)f[i][j]=g[i][j]=0;
    }f[0][0]=g[m][0]=1;
    for(int i=0;i<=m;++i)psz[i]=nsz[i]=0;
    for(int i=1,v,sz=0;i<m;++i){
        v=s[u][i];
        for(int k=0;k<=sz;++k)
            for(int j=1;j<=dep[v];++j)
                f[i][k+j]=add(f[i][k+j],mul(f[i-1][k],a[v][j]));
        sz+=dep[v],psz[i]=sz;
    }
    for(int i=m-1,v,sz=0;i;--i){
        v=s[u][i];
        for(int k=0;k<=sz;++k)
            for(int j=1;j<=dep[v];++j)
                g[i][k+j]=add(g[i][k+j],mul(g[i+1][k],a[v][j]));
        sz+=dep[v],nsz[i]=sz;
    }
    for(int i=1,v,p;i<m;++i){
        v=s[u][i],p=0;
        for(int j=nsz[1];j>=0;--j)h[j]=0;
        for(int l=0;l<=psz[i-1];++l)
            for(int r=0;r<=nsz[i+1];++r)
                h[l+r]=add(h[l+r],mul(f[i-1][l],g[i+1][r]));
        for(int j=dep[v],q;j;--j)
            for(int k=psz[i-1]+nsz[i+1];k>=0;--k)
                q=mul(mul(a[v][j],j),mul(h[k],inv[k+j])),a[u][j+1]=add(a[u][j+1],q),p=add(p,q);
        ans=add(ans,mul(del(1,p),siz[v]));
    }
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int id=read(),T=read();jc[0]=1;
    for(int i=1;i<=M;++i)jc[i]=mul(jc[i-1],i);
    inv[M]=KSM(jc[M],mod-2);
    for(int i=M;i;--i)inv[i-1]=mul(inv[i],i);
    for(int i=M;i;--i)inv[i]=mul(inv[i],jc[i-1]);
    while(T--){
        n=read(),tot=ans=0,memset(head,0,sizeof head),memset(a,0,sizeof a);
        for(int i=1,u,v;i<n;++i)u=read(),v=read(),Add(u,v),Add(v,u);
        DFS(1,0),dfs(1),printf("%d\n",ans);
    }return 0;
}