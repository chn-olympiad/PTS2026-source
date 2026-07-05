#include<bits/stdc++.h>
#define for1(i,a,b) for(int i=(a);i<=(b);++i)
#define for2(i,a,b) for(int i=(a);i>=(b);--i)
#define fi first
#define se second
#define pb push_back
#define int long long
using namespace std;
template<typename T> void cmax(T &a,T b){if(a<b) a=b;}
template<typename T> void cmin(T &a,T b){if(a>b) a=b;}
typedef long long LL;
typedef pair<int,int> P;
const int N = 5005;
const int M = 1e5+5;
const int MOD = 998244353;
LL qpow(LL p,LL q,LL mod=MOD){//p^q
    if(q==0) return 1;
    if(q==1) return p;
    LL ans=p; q--;
    for(;q;q>>=1,p=(p*p)%mod)
        if(q&1) ans=(ans*p)%mod;
    return ans;
}
int n;
vector<int> g[N],G[N];
vector<P> a[N];//<length,p>
int sum[N];
int cnt[N];
void dfs1(int u,int fa){
    if(!g[u].empty()){
        if((u!=1&&(int)g[u].size()>2)||(u==1&&(int)g[u].size()>1)){
            for(int v:g[u]){
                if(v==fa) continue;
                dfs1(v,u);
                G[u].pb(v);
            }
        }else{
            for(int v:g[u]){
                if(v==fa) continue;
                dfs1(v,u);
                G[u]=G[v];
                cnt[u]+=cnt[v];
            }
        }
    }
}
int ttt[N];
int awa[N];
void ddfs(int idx,int u,LL sm,LL pall){
    if(idx==(int)G[u].size()){
        for1(i,0,idx-1){
            LL kmp=(pall*(awa[i]*qpow(sm,MOD-2)%MOD))%MOD;
            ttt[awa[i]+cnt[u]]=(ttt[awa[i]+cnt[u]]+kmp)%MOD;
            sum[G[u][i]]=(sum[G[u][i]]+kmp)%MOD;
        }
        return ;
    }
    for(P tmp:a[G[u][idx]]) {
        awa[idx]=tmp.fi;
        ddfs(idx+1,u,sm+tmp.fi,pall*tmp.se%MOD);
    }
}
void dfs(int u){
    if(G[u].empty()){
        a[u].pb({cnt[u],1});
        return ;
    }
    for(int v:G[u]) dfs(v);
    for1(i,1,n) ttt[i]=0;
    ddfs(0,u,0,1);
    for1(i,1,n) if(ttt[i]) a[u].pb({i,ttt[i]});
    for(int v:G[u]) sum[v]=(MOD-sum[v]+1)%MOD;
}
LL calc(int u){
    LL ans=0;
    for(int v:G[u]){
        ans=(ans+calc(v))%MOD;
        cnt[u]+=cnt[v];
    }
    return (ans+cnt[u]*sum[u]%MOD)%MOD;
}
void solve(int __c){
    cin>>n; for1(i,1,n) cnt[i]=1,g[i].clear(),G[i].clear(),a[i].clear(),sum[i]=0;
    for1(i,2,n){
        int u,v;
        cin>>u>>v;
        g[u].pb(v);
        g[v].pb(u);
    }
    if(__c==6||__c==7) return cout<<"0\n",void();
    dfs1(1,0);
    dfs(1);
    cout<<calc(1)<<"\n";
    return ;
}

signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false); cout.tie(0); cin.tie(0);
int _c,Testcase=1;
cin>>_c>>Testcase;
    while(Testcase--){
		solve(_c);
    }
    return 0;
}
/*
T1:recollector
注意到可以n^2
注意到链的答案为0
所以若一个节点没有兄弟节点则可以和父节点合并

由于期望的性质，我们对于一条边求出其有多少概率为轻边，对子树进行区间加即可

现在考虑如何求出一条边为轻边的概率：
在父节点u考虑其与所有子节点的连边
对于一个子节点v，求出其有v_pi的概率所在重边长度为i，其所在重边的期望长度为v_e

是否可以认为这条边为重边的概率为v_e/ \sigma v_e？
不能
坠机了

怎么只能过样例一
坠机了

修好了,但T了
*/
