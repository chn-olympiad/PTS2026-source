#include<bits/stdc++.h>
using namespace std;
#define int long long 
const int N=1e4 + 5,p=998244353;

int C,T,vis[N],head[N],to[N],nxt[N],tot,n,siz[N],val[N];
int fac[N],inv[N],jcinv[N];
void add_edge(int u,int v){
    nxt[++tot]=head[u];
    head[u]=tot;
    to[tot]=v;
}
void dfs(int x){
    vis[x]=1;
    for(int i=head[x];i;i=nxt[i]){
        int t=to[i];
        if(vis[t]){
            continue ;
        }
        dfs(t);
        siz[x]+=siz[t];
    }
}
void prep(){
    for(int i=1;i<=n;++i){
        head[i]=vis[i]=0;
    }
    for(int i=1;i<=tot;++i){
        nxt[i]=to[i]=0;
    }
    tot=0;
}
int qpow(int a,int b){
    int res=1;
    while(b){
        if(b&1){
            res*=a;
            res%=p;
        }
        a*=a;
        a%=p;
        b>>=1;
    }
    return res;
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    inv[1]=1;
    for(int i=2;i<=10000;++i){
        inv[i]=(p-p/i)*inv[p%i]%p;
    }
    cin>>C>>T;
    while(T--){
        prep();
        cin>>n;
        for(int i=1;i<=n;++i){
            siz[i]=1;
        }
        bool flag=1;
        for(int i=1;i<n;++i){
            int u,v;
            cin>>u>>v;
            if(u!=i||v!=i+1){
                flag=0;
                break ;
            }
            add_edge(u,v);
            add_edge(v,u);
        }
        dfs(1);
        if(flag){
            cout<<0<<'\n';
            continue;
        }
    }
    return 0;
}
/*
plz subscribe luogu user:304613 (liuhaodong947) and snowy_fujisaki
suan shi bu shang le NOIP mei you xie de you ji ba()
8:22 arrive at NFLS , the last one I suppose .
LJN sits at my back .
10:00 12pts , grood
tetris qi dong
gomoku qi dong
this is my last round of OI , unlike gty(iniaugoty) , syx(igunareo) , zzy(zzy0618) , I am just here to experience the atmosphere .
However , LuoFeng Nanami isn't here , he got 1= but he turned to MO , what a pity .
god I can't come up with any solution to string , not even brute force .
my arknights name is feng xi jun fa (in chinese) and my Wang is lv 60 with model lv2 , if you have ew ,do add me plz .
All I want is mon3tr , but I put all my resources and only got Logos and goldfish
I want to play Senren Banka , can't CCF install that on Linux ?
10:33 finally get string's brute force version
11:44 why can't I get any other pts only 27 , how difficult it is to get 138
12:13 damn I know recollector's solution , but I don't know how to solve the inv of a random number , I hate maths
turned to night as a result
now LJN decides to go to the wc , I shall follow him
13:15 string B has corner case , just find two , hope it is enough
*/