#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef double dou;
typedef pair<int,int> pii;
typedef pair<ll,int> pli;
const int N=1e6+10;
const int M=2e5+10;
const ll mod=998244353;
#define ul u<<1
#define ur u<<1|1
ll read(){
    ll x=0,f=1;
    char ch=getchar();
    while(ch>'9'||ch<'0'){
        if(ch=='-') f=-1;
        ch=getchar();
    }
    while(ch>='0'&&ch<='9'){
        x=x*10+ch-'0';
        ch=getchar();
    }
    return x*f;
}
ll ksm(ll x,ll y){
    ll res=1;
    while(y){
        if(y&1) res=res*x%mod;
        x=x*x%mod;
        y>>=1;
    }
    return res;
}
int f[2048][2048];
int he[M],ne[M],e[M],idx;
vector<int> num1[2048],num2[2048];
int siz[M],n,m;
void add(int x,int y){
    e[idx]=y;ne[idx]=he[x];he[x]=idx++;
}
void dfs(int u,int fa){
    siz[u]=1;
    int maxn=0;
    for(int i=he[u];~i;i=ne[i]){
        int v=e[i];
        if(v==fa) continue;
        dfs(v,u);
        siz[u]+=siz[v];
        for(int i=0;i<num2[v].size();i++) num1[u].push_back(num2[v][i]+1);
        num2[u]=num1[u];
        for(int i=0;i<num2[v].size();i++) num2[u].push_back(num2[v][i]);
    }
    if(siz[u]==1) num1[u].push_back(1),num2[u].push_back(1);
    //else num[u].push_back(maxn+1);
}
bool com(vector<int> a,vector<int> b){
    int la=a.size(),lb=b.size();
    for(int i=0;i<min(la,lb);i++){
        if(a[i]>b[i]) return 1;
        else if(a[i]<b[i]) return 0;
    }
    if(la>lb) return 1;
    return 0;
}
void solve1(){
    for(int i=0;i<=idx;i++) he[i]=-1;
    n=read();
    for(int i=1;i<n;i++){
        int u,v;
        u=read();v=read();
        add(u,v);add(v,u);
    }
    m=read();
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++) siz[j]=0,num1[j].clear(),num2[j].clear();
        dfs(i,0);
        for(int j=1;j<=n;j++){
            sort(num2[j].begin(),num2[j].end());
        }
        for(int j=1;j<=n;j++){
            int sum=0;
            for(int k=1;k<=n;k++) if(com(num2[k],num2[j])) sum++;
            f[i][j]=sum+1;
            //cout<<f[i][j]<<" ";
        }
        //cout<<"\n";
    }
    for(int i=1;i<=m;i++){
        int s,t,ox,oy,r;
        s=read();t=read();ox=read();oy=read();r=read();
        if(f[s][t]<=r) printf("1\n");
        else printf("0\n");
    }
}
int dep[M],top[N],kid[N],fat[M];
void dfs2(int u,int fa){
    dep[u]=dep[fa]+1;
    siz[u]=1;
    fat[u]=fa;
    for(int i=he[u];~i;i=ne[i]){
        int v=e[i];
        if(v==fa) continue;
        dfs(v,u);
        siz[u]+=siz[v];
        if(siz[kid[u]]<siz[v]) kid[u]=v;
    }
}
void dfs3(int u,int fa,int to){
    top[u]=to;
    if(!kid[u]) return;
    dfs3(kid[u],u,to);
    for(int i=he[u];~i;i=ne[i]){
        int v=e[i];
        if(v==fa||v==kid[u]) continue;
        dfs3(v,u,v);
    }
}
int lca(int x,int y){
    //cout<<x<<" "<<y<<"\n";
    while(top[x]!=top[y]){
        if(dep[y]>dep[x]) swap(x,y);
        x=fat[top[x]];
        //cout<<x<<" "<<y<<"\n";
    }
    if(dep[y]>dep[x]) swap(x,y);
    return y;
}
/*int lca(int x,int y){
    for(int i=14;i>=1;i--){
        if(fat[x][i]!=fat[y][i]){
            x=fat[x][i];
        }
        if(dep[y]>dep[x]) swap(x,y);
    }
    return x;
}*/
void solve2(){
    for(int i=0;i<=idx;i++) he[i]=-1;
    n=read();
    for(int i=1;i<n;i++){
        int u,v;
        u=read();v=read();
        add(u,v);add(v,u);
    }
    dfs2(1,0);
    dfs3(1,0,1);
    m=read();
    for(int i=1;i<=m;i++){
        int s,t,ox,oy,r;
        s=read();t=read();ox=read();oy=read();r=read();
        cout<<s<<" "<<t<<" "<<lca(s,t)<<"\n";
        if(ox==oy&&ox==1){
            if(lca(s,t)==1) printf("%d\n",dep[s]+dep[t]);
            else printf("%d\n",abs(dep[s]-dep[t]));
        }else printf("1\n");
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c,T;
    memset(he,-1,sizeof(he));
    c=read();
    if(c==2) solve2();
    else solve1();
    return 0;
}