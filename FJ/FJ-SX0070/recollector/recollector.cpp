#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define forto(i,a,b) for(int i(a),_##i(b);i<=_##i;i++)
#define forbk(i,a,b) for(int i(a),_##i(b);i>=_##i;i--)
#define forv(i,a) for(int i(0),_##i(a);i<_##i;i++)
#define il inline
#define mkp make_pair
#define eb emplace_back
using namespace std;
il int read(){
    int x=0,f=1;char c=getchar();
    while(c<'0'||'9'<c){if(c=='-')f=-1;c=getchar();}
    while('0'<=c&&c<='9')x=x*10+(c-'0'),c=getchar();
    return x*f;
}

const int N=5005,P=998244353;
int n,inv[N];
vector<int>e[N];
int f[N][N],siz[N],g[N][N],h[N][N],v[N],id[N],m,ml[N],mr[N],ans=0;
il void addto(int &x,int y){x+=y;if(x>=P)x-=P;}
il void dfs(int x,int fa){
    forto(i,0,n)f[x][i]=0;
    siz[x]=1;
    for(int y:e[x])if(y!=fa)dfs(y,x),siz[x]+=siz[y];

    m=0;
    for(int y:e[x])if(y!=fa)id[++m]=y;
    if(!m){
        f[x][1]=1;
        return;
    }
    ml[0]=0,g[0][0]=1;
    forto(p,1,m){
        int y=id[p];
        ml[p]=ml[p-1]+siz[y];
        forto(i,0,ml[p])g[p][i]=0;
        forto(i,0,ml[p-1])forto(j,0,siz[y])addto(g[p][i+j],1ll*g[p-1][i]*f[y][j]%P);
        while(ml[p]&&!g[p][ml[p]])ml[p]--;
    }
    mr[m+1]=0,h[m+1][0]=1;
    forbk(p,m,1){
        int y=id[p];
        mr[p]=mr[p+1]+siz[y];
        forto(i,0,mr[p])h[p][i]=0;
        forto(i,0,mr[p+1])forto(j,0,siz[y])addto(h[p][i+j],1ll*h[p+1][i]*f[y][j]%P);
        while(mr[p]&&!h[p][mr[p]])mr[p]--;
    }
    forto(p,1,m){
        int len=ml[p-1]+mr[p+1],y=id[p];
        forto(i,0,len)v[i]=0;
        forto(i,0,ml[p-1])forto(j,0,mr[p+1])addto(v[i+j],1ll*g[p-1][i]*h[p+1][j]%P);
        forto(i,0,siz[y])if(f[y][i])forto(j,0,len){
            int p=1ll*i*inv[i+j]%P*f[y][i]%P*v[j]%P;
            addto(f[x][i+1],p),addto(ans,1ll*p*(siz[x]-siz[y]-1)%P);
        }
    }
    // int len=0;g[1][0]=1;
    // for(int y:e[x])if(y!=fa){
    //     forto(i,0,len+siz[y])g[0][i]=g[1][i],g[1][i]=0;
    //     forto(i,0,len)forto(j,0,siz[y])g[1][i+j]=(g[1][i+j]+1ll*g[0][i]*f[y][j])%P;
    // }
    // for(int y:e[x])if(y!=fa){
    //     forto(i,0,len)g[0][i]=g[1][i];
        
    //     // forto(i,0,len)forto(j,0,siz[y])g[0][i]=
    //     // g[1][i+j]=(g[1][i+j]+1ll*g[0][i]*f[y][j])%P;
    // }
    // int len=0;
    // g[1][0][0]=1;
    // for(int y:e[x])if(y!=fa){
    //     forv(c,2)forto(i,0,len+siz[y])g[0][c][i]=g[1][c][i],g[1][c][i]=0;
    //     forto(i,0,len)forto(j,0,siz[y]){

    //     }
    // }
}
/*
f[i][j] 对答案的贡献可以统计
但 f 如何转移？

相当于要求：钦定一个点贡献为 l，最后除以 sum a
sum a 难以避免
枚举 suma 再枚举钦定的点贡献就直接是 n^3 的
*/
il void work(){
    n=read();
    int x,y;
    forto(i,2,n)x=read(),y=read(),e[x].eb(y),e[y].eb(x);
    ans=0,dfs(1,0);
    forto(i,1,n)e[i].clear();
    printf("%d\n",ans);
}

signed main(){
    freopen("recollector.in","r",stdin),freopen("recollector.out","w",stdout);
    int c=read(),t=read();
    inv[0]=0,inv[1]=1;
    forto(i,2,N-1)inv[i]=1ll*(P-P/i)*inv[P%i]%P;
    while(t--)work();
    return 0;
}