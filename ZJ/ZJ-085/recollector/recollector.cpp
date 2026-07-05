#include<bits/stdc++.h>
#define raed read
#define Spa putchar(' ')
#define Nxt puts("")
#define Pline puts("--------------------")
namespace FastIO{
    int read_x,read_f,write_top;
    char read_char;
    int write_st[20];
    int read(int &x){
        x=0;
        read_f=1;
        read_char=getchar();
        while(!isdigit(read_char)){
            if(read_char=='-')read_f=-1;
            read_char=getchar();
        }
        while(isdigit(read_char)){
            x=(x<<1)+(x<<3)+(read_char-'0');
            read_char=getchar();
        }
        return x=x*read_f;
    }
    int read(){
        read_x=0;
        read_f=1;
        read_char=getchar();
        while(!isdigit(read_char)){
            if(read_char=='-')read_f=-1;
            read_char=getchar();
        }
        while(isdigit(read_char)){
            read_x=(read_x<<1)+(read_x<<3)+(read_char-'0');
            read_char=getchar();
        }
        return read_x*read_f;
    }
    void write(int x){
        if(x<0)putchar('-'),x=-x;
        do{
            write_st[++write_top]=x%10;
            x/=10;
        }while(x);
        while(write_top)putchar(write_st[write_top--]+'0');
    }
    void tomax(int &x,int y){
        if(x<y)x=y;
        return ;
    }
    void tomin(int &x,int y){
        if(x>y)x=y;
        return ;
    }
}
using namespace FastIO;
using namespace std;
const int N=5005,mod=998244353;
int n,cnt;
vector<int>e[N];
bool checkin(int l,int r,int x){
    return l<=x&&x<=r;
}
int add(int x,int y){
    cnt++;
    x+=y;
    return x>=mod?x-mod:x;
}
int sub(int x,int y){
    cnt++;
    x-=y;
    return x<0?x+mod:x;
}
int mul(int x,int y){
    cnt++;
    long long res=1ll*x*y;
    return res>=mod?res%mod:res;
}
int binpow(int a,int b){
    int res=1;
    while(b){
        if(b&1)res=mul(res,a);
        a=mul(a,a);
        b>>=1;
    }
    return res;
}
namespace Subtask1{
int cnt_dfn,ans;
int dfn[N],l[N],fa[N];
int siz[N];
void init(int u){
    dfn[++cnt_dfn]=u;
    siz[u]=1;
    for(int v:e[u]){
        if(v==fa[u])continue;
        fa[v]=u;
        init(v);
        siz[u]+=siz[v];
    }
}
void dfs(int now,int sum,int p){
    if(now==0){
        ans=add(ans,mul(sum,p));
        return ;
    }
    int u=dfn[now],sumlen=0;
    for(int v:e[u]){
        if(v==fa[u])continue;
        sumlen+=l[v];
    }
    if(!sumlen){
        l[u]=1;
        dfs(now-1,sum,p);
    }
    int inv=binpow(sumlen,mod-2);
    for(int v:e[u]){
        if(v==fa[u])continue;
        l[u]=l[v]+1;
        dfs(now-1,sum+siz[u]-siz[v]-1,mul(p,mul(l[v],inv)));
    }
}
void solve(){
    cnt_dfn=0;
    ans=0;
    init(1);
    dfs(cnt_dfn,0,1);
    write(ans),Nxt;
}
}
namespace Subtask2{
//定义 f[u][x] 表示从 u 开始，向下的重链长度为 x 的概率 
//定义一个辅助数组 g[u][x] 表示 u 的所有子树中，重链的长度和为 x 的概率 
int ans;
int siz[N],sum[N],mx[N],Inv[N];
int f[N][N],g[N][N],tmp[N];
void dfs(int u,int fa){
    siz[u]=1;
    g[u][0]=1,sum[u]=0;
    mx[u]=0;
    for(int v:e[u]){
        if(v==fa)continue;
        dfs(v,u);
        siz[u]+=siz[v];
        for(int i=0;i<=sum[u];i++)
            for(int j=1;j<=mx[v];j++){
                // if(u==1&&v==2)cout<<tmp[i+j]<<endl;
                tmp[i+j]=add(tmp[i+j],mul(g[u][i],f[v][j]));
                
            }
                
        sum[u]+=mx[v];
        for(int i=0;i<=sum[u];i++){
            g[u][i]=tmp[i];
            tmp[i]=0;
        }
        
        tomax(mx[u],mx[v]+1);
    }
    if(!sum[u]){
        f[u][1]=1;
        mx[u]=1;
        return ;
    }
    for(int i=0;i<=mx[u];i++)
        f[u][i]=0;
    memset(tmp,0,sizeof(tmp));
    for(int v:e[u]){
        if(v==fa)continue;
        // if(u==2)cout<<v<<endl;
        int tmpsum=sum[u]-mx[v];
        //f[u][sum[u]]=f[v][mx[v]]*f'[u][tmpsum]
        //f'[u][tmpsum]=f[u][sum[u]]/f[v][mx[v]]
        //f[u][sum[u]-1]=f[v][mx[v]]*f'[u][tmpsum-1]+f[v][mx[v]-1]*f'[u][tmpsum]
        int inv=binpow(f[v][mx[v]],mod-2);
        // if(v==2)write(f[v][mx[v]]),Spa,write(g[u][sum[u]]),Nxt;
        tmp[tmpsum]=mul(g[u][sum[u]],inv);
        for(int i=sum[u]-1;i>=mx[v];i--){
            int now=g[u][i];
            for(int j=1;j<=mx[v]-1;j++){
                //此时已经求出来的是 [i+1-mx[v],tmpsum]
                if(i-j>tmpsum)continue;
                // if(v==2)cout<<now<<' '<<tmp[i-rj]<<' '<<f[v][j]<<endl;
                now=sub(now,mul(tmp[i-j],f[v][j]));
            }
            tmp[i-mx[v]]=mul(now,inv);
        }
        // if(v==2){
        //     for(int i=0;i<=tmpsum;i++)
        //         cout<<tmp[i]<<' ';
        //     cout<<endl;
        // }
        int p=0;
        for(int i=1;i<=sum[u];i++){
            for(int j=1;j<=mx[v];j++){
                if(i-j>tmpsum)continue;
                if(i-j<0)continue;
                //j/i*f[v][j]*tmp[i-j] 选择 v，此时重链长度为 j+1
                int now=mul(mul(mul(j,Inv[i]),f[v][j]),tmp[i-j]);
                // if(u==2)cout<<j+1<<' '<<now<<endl;
                f[u][j+1]=add(f[u][j+1],now);
                p=add(p,now);
            }
        }
        for(int i=0;i<=tmpsum;i++)
            tmp[i]=0;
        // cout<<v<<' '<<p<<endl;
        //那么选中 v 的概率就是 p
        //所以有 1-p 的概率不选 v
        ans=add(ans,mul(siz[v],sub(1,p)));
    }
}
void solve(){
    cnt=0;
    for(int i=1;i<=n;i++)
        Inv[i]=binpow(i,mod-2);
    ans=0;
    dfs(1,0);
    write(ans),Spa,write(cnt),Nxt;
}
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int type,t;
    read(type),read(t);
    while(t--){
        read(n);
        for(int i=1;i<=n;i++)
            e[i].clear();
        for(int i=2,u,v;i<=n;i++){
            read(u),read(v);
            e[u].push_back(v);
            e[v].push_back(u);
        }
        Subtask2::solve();
        // if(checkin(1,5,type))Subtask1::solve();
        
    }
}
//g++ -std=c++14 -O2 -Wl,-z,stack-size=10240000 ./recollector.cpp -o recollector.exe
//./recollector.exe < ./recollector1.in > ./recollector.ans
//diff ./recollector.ans ./recollector1.ans
/*
0 1
8
2 1
3 2
4 3
5 2
6 2
7 4
8 3
*/