#include <bits/stdc++.h>
using namespace std;
inline long long read(){
    long long c=1,f=0;char ch=getchar();
    while(ch<'0'||ch>'9'){
        if(ch=='-'){
            c=-1;
        }
        ch=getchar();
    }
    while(ch>='0'&&ch<='9'){
        f=f*10+ch-'0';ch=getchar();
    }
    return c*f;
}
inline void write(long long x){
    if(x<0){
        putchar('-');write(-1*x);return;
    }
    if(x>=10){
        write(x/10);
    }
    putchar('0'+x%10);return;
}
const int N=5105;
const long long P=998244353;
long long f[N][N],g[N],d[N],e[N][N],ans,sz[N];
int c,t,n,h[N],w[N*2],ne[N*2],tot,maxn[N],len[N];
inline void add(int x,int y){
    w[++tot]=y;
    ne[tot]=h[x];
    h[x]=tot;
    return;
}
long long work(long long a,long long b){
    long long ret=1;
    while(b){
        if(b&1){
            ret=(ret*a)%P;
        }
        b>>=1;a=(a*a)%P;
    }
    return ret;
}
void dfs(int u,int pre){
    sz[u]=len[u]=1;
    if(ne[h[u]]==0&&u!=1){
        f[u][1]=1;h[u]=0;return;
    }
    for(int i=h[u];i;i=ne[i]){
        if(w[i]==pre){
            continue;
        }
        dfs(w[i],u);sz[u]+=sz[w[i]];len[u]=max(len[u],len[w[i]]+1);
    }
    g[0]=1;maxn[u]=0;
    for(int i=h[u];i;i=ne[i]){
        if(w[i]==pre){
            continue;
        }
        maxn[u]+=len[w[i]];
        for(int j=0;j<=maxn[u];j++){
            d[j]=0;
        }
        for(int j=0;j<=maxn[u]-len[w[i]];j++){
            for(int k=1;k<=len[w[i]];k++){
                d[j+k]=(d[j+k]+g[j]*f[w[i]][k])%P;
            }
        }
        for(int j=0;j<=maxn[u];j++){
            g[j]=d[j];
        }
    }
    for(int i=0;i<=len[u];i++){
        f[u][i]=0;
    }
    for(int i=h[u];i;i=ne[i]){
        if(w[i]==pre){
            continue;
        }
        long long temp=work(f[w[i]][len[w[i]]],P-2);
        for(int j=maxn[u]-len[w[i]];j>=0;j--){
            d[j]=g[j+len[w[i]]];
            for(int k=1;k<len[w[i]];k++){
                if(j+len[w[i]]-k<=maxn[u]-len[w[i]]){
                    d[j]=d[j]-(f[w[i]][k]*d[j+len[w[i]]-k])%P;
                    if(d[j]<0){
                        d[j]+=P;
                    }
                }
            }
            d[j]=(d[j]*temp)%P;
        }
        for(int j=1;j<=len[w[i]];j++){
            for(int k=0;k<=maxn[u]-len[w[i]];k++){
                long long ttt=(f[w[i]][j]*d[k])%P;
                f[u][j+1]=(f[u][j+1]+ttt*e[j+k][j])%P;
                ans=(ans+(ttt*e[j+k][k])%P*sz[w[i]])%P;
            }
        }
    }
    h[u]=0;return;
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    c=read();t=read();
    for(long long i=1;i<=5000;i++){
        e[i][1]=work(i,P-2);
        for(int j=2;j<=i;j++){
            e[i][j]=e[i][j-1]+e[i][1];
            if(e[i][j]>=P){
                e[i][j]-=P;
            }
        }
    }
    while(t--){
        n=read();ans=tot=0;
        for(int i=1;i<n;i++){
            int x=read(),y=read();add(x,y);add(y,x);
        }
        dfs(1,0);write(ans);putchar('\n');
    }
    fclose(stdin);
    fclose(stdout);
    return 0;
}
