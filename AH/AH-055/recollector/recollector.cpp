#include<bits/stdc++.h>
#define int long long
using namespace std;
int read(){
    int x=0,f=1; char ch=getchar();
    while(!isdigit(ch)){
        if(ch=='-') f=-1;
        ch=getchar();
    }
    while(isdigit(ch)){
        x=x*10+ch-'0';
        ch=getchar();
    }
    return x*f;
}

const int N=505, MOD=998244353;

int qpow(int x,int y){
    int ansss=1;
    while(y){
        if(y&1) ansss=ansss*x%MOD;
        x=x*x%MOD;
        y>>=1;
    }
    return ansss;
}

pair<int,int> add(pair<int,int> a,pair<int,int> b){
    pair<int,int> c = {a.first*b.second+a.second*b.first,a.second*b.second};
    int x=__gcd(c.first,c.second);
    c.first/=x;c.second/=x;
    return c;
}

pair<int,int> mul(pair<int,int> a,pair<int,int> b){
    pair<int,int> c = {a.first*b.first,a.second*b.second};
    int x=__gcd(c.first,c.second);
    c.first/=x;c.second/=x;
    return c;
}

vector<int> e[N],son[N];
vector<pair<int,pair<int,int> > > len[N],now;
pair<int,int> lenn[N][N],ans[N];
int n,fa[N],size[N];

void solve(int x){
    int alllen=0;
    pair<int,int> p={1,1};
    for(int i=0;i<son[x].size();i++){
        pair<int,pair<int,int>> c=now[i];
        alllen+=c.first;
        p=mul(p,c.second);
    }
    for(int i=0;i<son[x].size();i++){
        ans[son[x][i]]=add(ans[son[x][i]],mul(p,{now[i].first,alllen}));
        lenn[x][now[i].first+1]=add(lenn[x][now[i].first+1],mul(p,{now[i].first,alllen}));
    }
}

void dfs(int x,int s){
    if(s>=son[x].size()){
        solve(x);
        return;
    }
    for(pair<int,pair<int,int>> c:len[son[x][s]]){
        now[s]=c;
        dfs(x,s+1);
    }
}

void build(int x,int f){
    len[x].clear();
    for(int i=1;i<=n;i++){
        lenn[x][i]={0,1};
    }
    size[x]=1;
    for(int y:e[x]){
        if(y==f) continue;
        son[x].push_back(y);
        fa[y]=x; build(y,x);
        size[x]+=size[y];
    }
    if(son[x].size()<1) lenn[x][1]={1,1};
    dfs(x,0);
    for(int i=1;i<=n;i++){
        if(lenn[x][i].first)
            len[x].push_back({i,lenn[x][i]});
    }
}

signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    for(int i=1;i<=N;i++) now.push_back({0,{0,1}});
    int C=read(),T=read();
    while(T--){
        n=read();
        for(int i=1;i<=n;i++) ans[i]={0,1};
        for(int i=1;i<=n;i++)
            e[i].clear(),son[i].clear();
        for(int i=1;i<n;i++){
            int u=read(),v=read();
            e[u].push_back(v);
            e[v].push_back(u);
        }
        build(1,0);
        int anss=0;
        for(int i=2;i<=n;i++){
            anss=(anss+((ans[i].second-ans[i].first)*qpow(ans[i].second,MOD-2)%MOD)*size[i]%MOD)%MOD;
        }
        cout<<anss<<endl;
    }
}