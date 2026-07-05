#include<bits/stdc++.h>
using namespace std;
// #define int long long
#define ll long long
#define pii pair<int,int>
#define popc __builtin_popcount
#define lowbit(x) (x&-x)
#define ull unsigned long long
#define All(v) v.begin(),v.end()
#ifdef int
const int inf=1e18;
#else 
const int inf=1e9;
#endif
const int N=1e5+5;
int n,c,q;
vector<int> a[N];
inline int read(){
    int x(0),t(0);
    static char ch=getchar();
    while(!isdigit(ch)) t|=ch=='-',ch=getchar();
    while(isdigit(ch)) x=(x<<1)+(x<<3)+(ch^48),ch=getchar();
    return t?-x:x;
}
int fa[N];
int dep[N];
inline void dfspre(int x,int last){
    fa[x]=last;
    dep[x]=dep[last]+1;
    for(int y:a[x]){
        if(y==last) continue;
        dfspre(y,x);
    }
}
inline int LCA(int x,int y){
    if(dep[x]<dep[y]) swap(x,y);
    while(dep[x]^dep[y]) x=fa[x];
    while(x^y) x=fa[x],y=fa[y];
    return x;
}
inline int dis(int x,int y){
    return dep[x]+dep[y]-dep[LCA(x,y)]*2;
}
inline bool pd(int x,int y,int d){
    if(x==y) return 1;
    if(d==1) return x==y;
    if(n==2) return 1;
    if(c==1){
        if(a[x].size()==n-1) return 1;
        if(a[y].size()==n-1) return 1;
        return d>=3;
    }
    if(c==2) return x==y;
    if(dis(x,y)>=d) return 0;
    return 1;
}
vector<int> now;
inline vector<int>& get(int x,int y){
    now.clear();
    if(dep[x]<dep[y]) swap(x,y);
    while(dep[x]^dep[y]) now.emplace_back(x),x=fa[x];
    while(x^y) now.emplace_back(x),now.emplace_back(y),x=fa[x],y=fa[y];
    now.emplace_back(x);
    return now;
}
namespace work1{
    const int N=2005,mod=998244353;
    int rk[N][N];
    vector<int> son[N];
    ll val[N];
    inline ll f(ll x){return (x*1313131+20100125)%mod;}
    unordered_map<int,int> mp[N];
    inline int cmp(int x,int y){
        if(val[x]==val[y]) return 0;
        if(mp[x].count(y)) return mp[x][y];
        for(int i=0;i<min(son[x].size(),son[y].size());i++){
            const int op=cmp(son[x][i],son[y][i]);
            if(op==1) return mp[x][y]=1;
            if(op==2) return mp[x][y]=2;
        }
        return mp[x][y]=(son[x].size()>son[y].size()?1:(son[x].size()==son[y].size()?0:2));
    }
    inline void dfs(int x,int last){
        val[x]=0;
        for(int y:a[x]){
            if(y==last) continue;
            dfs(y,x);
            val[x]+=f(val[y]);
            son[x].emplace_back(y);
        }
        val[x]%=mod;
        sort(All(son[x]),[&](int x,int y){return cmp(x,y)==1;});
    }
    inline void init(){
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++) mp[j].clear(),son[j].clear();
            dfs(i,0);
            iota(rk[i]+1,rk[i]+1+n,1);
            sort(rk[i]+1,rk[i]+1+n,[&](int x,int y){return cmp(x,y)==1;});
            static int P[N];
            for(int j=1;j<=n;j++){
                P[rk[i][j]]=j;
                if(j>1&&cmp(rk[i][j],rk[i][j-1])==0) P[rk[i][j]]=P[rk[i][j-1]];
            }
            copy(P+1,P+1+n,rk[i]+1);
        }
    }
    inline void main(){
        init();
        while(q--){
            int x=read(),y=read(),_=read(),__=read(),d=read();
            cout<<(rk[x][y]<=d?1:0)<<'\n';
        }
        exit(0);
    }
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    c=read();
    n=read();
    for(int i=1;i<n;i++){
        int x=read(),y=read();
        a[x].emplace_back(y);
        a[y].emplace_back(x);
    }
    q=read();
    if(5<=c&&c<=8){
        work1::main();
    }
    dfspre(1,0);
    while(q--){
        int x=read(),y=read(),op1=read(),op2=read(),d=read();
        if(c==2){
            if(op1&&op2) cout<<dis(x,y)+1<<'\n';
            if(op1^op2) cout<<1<<'\n';
            if(!op1&&!op2) cout<<(x==y)<<'\n';
            continue;
        }
        vector<int> X=op1?get(x,y):vector<int>{x};
        vector<int> Y=op2?get(x,y):vector<int>{y};
        int res=0;
        for(int x:X) for(int y:Y) res+=pd(x,y,d);
        printf("%d\n",res);
    }
    return 0;
}