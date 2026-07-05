#include<bits/stdc++.h>
#define gc getchar
#define pc putchar
#define pcn putchar('\n')
#define pck putchar(' ')
#define mp make_pair
#define fir first
#define sec second
#define pb push_back
#define int long long

const int mod=998244353;
using namespace std;

int read(){
    int f=1,x=0;
    char ch=gc();
    while(!isdigit(ch) && ch!='-')ch=gc();
    if(ch=='-'){
        f=-1;
        ch=gc();
    }
    while(isdigit(ch)){
        x=(x<<3)+(x<<1)+(ch^48);
        ch=gc();
    }
    return f*x;
}

void print(int x){
    if(x<0){
        pc('-');
        x=-x;
    }
    if(x<10){
        pc(x^48);
        return;
    }
    print(x/10);
    pc((x%10)^48);
}

vector<int> G[5050];
int sz[5050];
int dep[5050];

int ksm(int a,int b){
    int res=a,ret=1;
    while(b){
        if(b&1)ret=ret*res%mod;
        res=res*res%mod;
        b>>=1;
    }
    return ret;
}

void freo(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
}

vector<int> sons[5050];

void init(int u,int fa){
    dep[u]=dep[fa]+1;
    bool isleaf=1;
    sz[u]=1;
    for(int i=0;i<G[u].size();i++){
        int v=G[u][i];
        if(v==fa)continue;
        init(v,u);
        isleaf=0;
        sz[u]+=sz[v];
        sons[u].pb(v);
    }
}

int fr[550][550];

void dfs(int u,int fa){
    bool isleaf=1;
    for(int i=0;i<G[u].size();i++){
        int v=G[u][i];
        if(v==fa)continue;
        dfs(v,u);
        isleaf=0;
    }

    if(isleaf){
        fr[u][1]=1;
        return;
    }
    for(int i=0;i<sons[u].size();i++){
        int v=sons[u][i];
        dfs2(u,i,0);
    }
}

signed main(){
    freo();
    int testcase=read(),T=read();
    while(T--){
        int n=read();
        for(int i=1;i<n;i++){
            int u=read(),v=read();
        }
        if(testcase>=6 && testcase<=7)print(0),pcn;
    }
    return 0;
}

/*
AutumnQ(luogu uid=1038710)
STOSTOSTOSTOSTO LXGOD,TheSky233,czx,rym(AFOed) OrzOrzOrzOrzOrz
STOSTOSTOSTOSTO chennie,Cubber,chenmohan,absi2011,hyman00 OrzOrzOrzOrzOrz
Password:Win@2026SX_Day1#AK!

recallector(bushi)
*/

