#include <bits/stdc++.h>
#define rept(i,a,b) for(int i(a);i<=b;++i)
#define pert(i,a,b) for(int i(a);i>=b;--i)
#define rep(i,a,b) for(int i(a);i<b;++i)
#define per(i,a,b) for(int i(a);i>b;--i)
#define ll long long
#define ull unsigned long long
#define fi first
#define se second
#define umap unordered_map
#define uset unordered_set
#define mmap multimap
#define mset multiset
#define eb emplace_back
#define lb lower_bound
#define ub upper_bound
#define lowbit(x) ((x)&-(x))
#define ls(x) ((x)<<1)
#define rs(x) ((x)<<1|1)
using namespace std;
constexpr int N=5005;
struct item{
    vector<item*> vec;
    inline bool operator<(const item &rhs)const{
        if(vec.size()^rhs.vec.size()) return vec.size()<rhs.vec.size();
        rep(i,0,vec.size()){
            const item &p=*vec[i],&q=*rhs.vec[i];
            if(p<q) return true;
            else if(q<p) return false;
        }
        return false;
    }
}a[N];
int c,n,q,tim;
int l[N],r[N],id[N];
vector<int> g[N];
inline bool cmp(int x,int y){
    return a[y]<a[x];
}
void dfs(int u,int pre){
    l[u]=++tim,id[l[u]]=u;
    if(g[u].size()-bool(pre)==0){
        r[u]=l[u];
        a[u].vec.clear();
        assert(a[u].vec.size()==0);
        return;
    }
    for(int v:g[u]){
        if(v==pre) continue;
        dfs(v,u);
    }
    r[u]=tim;
    vector<int> tmp;
    rept(i,l[u]+1,r[u]){
        tmp.eb(id[i]);
    }
    sort(tmp.begin(),tmp.end(),cmp);
    a[u].vec.clear();
    rep(i,0,tmp.size()){
        a[u].vec.eb(&a[tmp[i]]);
    }
}
int f(int x,int y){
    tim=0;
    dfs(x,0);
    int ans=1;
    rept(z,1,n){
        ans+=a[y]<a[z];
    }
    return ans;
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin.tie(0)->sync_with_stdio(0);
    cin>>c>>n;
    rep(i,1,n){
        int u,v;cin>>u>>v;
        g[u].eb(v),g[v].eb(u);
    }
    cin>>q;
    while(q--){
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        assert(!ox&&!oy);
        if(f(s,t)<=r) cout<<"1\n";
        else cout<<"0\n";
    }
    return 0;
}