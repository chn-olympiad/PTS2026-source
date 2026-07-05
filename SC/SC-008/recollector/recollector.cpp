#include<bits/stdc++.h>
using namespace std;

const int maxn=5e3+10;
const int mod=998244353;

inline int add(const int &a,const int &b){
    return (a+b)>=mod?(a+b-mod):(a+b);
}
inline int del(const int &a,const int &b){
    return (a<b)?(a-b+mod):(a-b);
}
inline int mul(const int &a,const int &b){
    return 1ll*a*b%mod;
}
int qpow(int x,int a){
    int sum=1;
    while(a>0){
        if(a&1) sum=mul(sum,x);
        x=mul(x,x);
        a>>=1;
    }
    return sum;
}
int fac[maxn],inv[maxn],inv1[maxn];
int f[maxn][maxn],g[maxn][maxn];
vector<int> v[maxn];
vector<int> st,qwq;
bool vis[maxn];
int sz[maxn],dep[maxn];
void init(){
    int n=5e3;
    fac[0]=inv[0]=1;
    for(int i=1;i<=n;i++){
        fac[i]=mul(fac[i-1],i);
    }
    inv[n]=qpow(fac[n],mod-2);
    for(int i=n-1;i>=1;i--){
        inv[i]=mul(inv[i+1],i+1);
    }
    for(int i=1;i<=n;i++) inv1[i]=mul(inv[i],fac[i-1]);
}
void dfs1(int x,int pos){
    if(x==qwq.size()){
        int bons=1,sum=0,len=0;
        for(int i=0;i<st.size();i++){
            bons=mul(bons,g[qwq[i]][st[i]]);
            sum=add(sum,f[qwq[i]][st[i]]);
            len=add(len,st[i]);
        }
        //fprintf(stderr,"%d %d %d\n",bons,sum,len);
        for(int i=0;i<st.size();i++){

            sum=add(sum,sz[pos]-sz[qwq[i]]-1);
            f[pos][st[i]+1]=add(f[pos][st[i]+1],mul(sum,mul(bons,mul(st[i],inv1[len]))));
            g[pos][st[i]+1]=add(g[pos][st[i]+1],mul(bons,mul(st[i],inv1[len])));
            sum=del(sum,sz[pos]-sz[qwq[i]]-1);
        }
        return;
    }
    for(int i=1;i<=dep[qwq[x]]+1;i++){
        st.push_back(i);
        dfs1(x+1,pos);
        st.pop_back();
    }
}
int n;
void print(int x){
    fprintf(stderr,"?%d\n",x);
    for(int i=0;i<=n;i++){
        fprintf(stderr,"%d %d %d\n",i,f[x][i],g[x][i]);
    }
}
void dfs(int x){
    for(int i=0;i<=n;i++) f[x][i]=g[x][i]=0;
    vis[x]=true;
    vector<int> res;
    for(int k:v[x]){
        if(!vis[k]){
            dfs(k);
            res.push_back(k);
        }
    }
    //fprintf(stderr,"\nqwq %d\n\n",x);
    vis[x]=false;
    if(res.size()==0){
        g[x][1]=1;
        return;
    }
    qwq=res;
    dfs1(0,x);
    for(int i=1;i<=dep[x]+1;i++){   
        f[x][i]=mul(f[x][i],qpow(g[x][i],mod-2));
    }
   // print(x);
}
void get_sz(int x){
    vis[x]=true;
    sz[x]=1,dep[x]=0;
    for(int k:v[x]){
        if(!vis[k]){
            get_sz(k);
            sz[x]+=sz[k],dep[x]=max(dep[x],dep[k]+1);
        }
    }
    vis[x]=false;
}
void solve(){
    
    scanf("%d",&n);
    for(int i=1;i<=n;i++) v[i].clear();
    int a,b;
    for(int i=1;i<n;i++){
        scanf("%d%d",&a,&b);
        v[a].push_back(b);
        v[b].push_back(a);
    }
    get_sz(1);
    dfs(1);
    int sum=0;
    for(int i=1;i<=n;i++) sum=add(sum,mul(f[1][i],g[1][i]));
    printf("%d\n",sum);
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int id,T;
    scanf("%d%d",&id,&T);
    init();
    while(T--){
        solve();
    }
    return 0;
}