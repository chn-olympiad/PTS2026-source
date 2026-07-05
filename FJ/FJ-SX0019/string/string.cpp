#include <bits/stdc++.h>
using namespace std;
const int N=51,M=2010;
int n,m;
int inf;
char s[N];
int nxt[N];
int a[N],c[N];
int to[N];
int f[2][N][M][M];
bitset <M> vis[2][N][M];
inline void chkmin(int &x,int y){
    x=min(x,y);
}
inline bool chkans(int x,int y){
    return x==y+1;
}
inline int dfs(bool o,int x,int k,int b){
    if(k==0)
        return o==0?(x==n?0:inf):0;
    if(k<b)
        return inf;
    if(vis[o][x][k][b])
        return f[o][x][k][b];
    vis[o][x][k][b]=1;
    f[o][x][k][b]=inf;
    if(x==n){
        chkmin(f[o][x][k][b],dfs(1,nxt[x],k,b));
        return f[o][x][k][b];
    }
    if(s[x+1]=='0'){
        {
            int y=x+1;
            int K=k-b-a[x+1]-(c[x]+1-c[x+1]);
            int B=b+(c[x]+1-c[x+1]);
            chkmin(f[o][x][k][b],dfs(o,y,K,B));
        }
        {
            int y=to[x+1];
            int K=k-b-a[to[x+1]];
            int B=b;
            chkmin(f[o][x][k][b],dfs(o,y,K,B));
        }
    }
    else{
        {
            int y=x+1;
            int K=k-b-a[x+1];
            int B=b;
            chkmin(f[o][x][k][b],dfs(o,y,K,B));
        }
        {
            int y=to[x+1];
            int K=k-b-a[x]-(n>1||s[1]=='1');
            int B=b+(a[x]-a[to[x+1]])+(n>1||s[1]=='1');
            chkmin(f[o][x][k][b],dfs(o,y,K,B));
        }
    }
    f[o][x][k][b]++;
    chkmin(f[o][x][k][b],inf);
    return f[o][x][k][b];
}
inline void print(bool o,int x,int k,int b){
    if(k==0)
        return ;
    if(k<b)
        return ;
    if(x==n){
        print(1,nxt[x],k,b);
        return ;
    }
    if(s[x+1]=='0'){
        {
            int y=x+1;
            int K=k-b-a[x+1]-(c[x]+1-c[x+1]);
            int B=b+(c[x]+1-c[x+1]);
            if(chkans(f[o][x][k][b],dfs(o,y,K,B))){
                putchar('0');
                print(o,y,K,B);
                return ;
            }
        }
        {
            int y=to[x+1];
            int K=k-b-a[to[x+1]];
            int B=b;
            if(chkans(f[o][x][k][b],dfs(o,y,K,B))){
                putchar('1');
                print(o,y,K,B);
                return ;
            }
        }
    }
    else{
        {
            int y=x+1;
            int K=k-b-a[x+1];
            int B=b;
            if(chkans(f[o][x][k][b],dfs(o,y,K,B))){
                putchar('1');
                print(o,y,K,B);
                return ;
            }
        }
        {
            int y=to[x+1];
            int K=k-b-a[x]-(n>1||s[1]=='1');
            int B=b+(a[x]-a[to[x+1]])+(n>1||s[1]=='1');
            if(chkans(f[o][x][k][b],dfs(o,y,K,B))){
                putchar('0');
                print(o,y,K,B);
                return ;
            }
        }
    }
}
void solve(){
    scanf("%d%d",&n,&m);
    scanf("%s",s+1);
    for(int i=2;i<=n;i++){
        nxt[i]=nxt[i-1];
        while(nxt[i]&&s[nxt[i]+1]!=s[i])
            nxt[i]=nxt[nxt[i]];
        if(s[nxt[i]+1]==s[i])
            nxt[i]++;
    }
    for(int i=1;i<=n;i++)
        a[i]=a[nxt[i]]+(i<n);
    for(int i=1;i<=n;i++)
        c[i]=c[nxt[i]]+1;
    for(int i=1;i<=n;i++){
        to[i]=i-1;
        while(to[i]&&s[to[i]+1]==s[i])
            to[i]=nxt[to[i]];
        if(s[to[i]+1]==s[i])
            to[i]=-1;
        to[i]++;
    }
    memset(f,0,sizeof(f));
    memset(vis,0,sizeof(vis));
    inf=n*(m+1)+1;
    int ans=dfs(0,0,m,0);
    if(ans==inf){
        puts("Impossible");
        return ;
    }
    print(0,0,m,0);
    puts("");
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int cid,T;
    scanf("%d%d",&cid,&T);
    while(T--)
        solve();
    return 0;
}