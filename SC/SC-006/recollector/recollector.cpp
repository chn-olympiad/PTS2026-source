// 白鸟白鸟不要回头望 你要替我飞去那地方

#include<bits/stdc++.h>
#define rep(i,a,b) for(auto i=a;i<b;++i)
using namespace std;
ifstream inf("recollector.in");
ofstream ouf("recollector.out");
using lint=long long;
static constexpr auto MOD=998244353;
class mathbase{
public:
    constexpr auto qpow(lint a,auto b) const{
        auto res=1ll;
        while(b){
            if(b&1) (res*=a)%=MOD;
            (a*=a)%=MOD;b>>=1;
        }
        return res;
    }
    constexpr auto inv(auto x) const{
        return qpow(x,MOD-2);
    }
} math;
auto convlution(vector<lint> a,vector<lint> b){
    const auto n=(int)(a.size());
    const auto m=(int)(b.size());
    vector<lint> res(n+m-1);
    rep(i,0,n) rep(j,0,m) (res[i+j]+=a[i]*b[j])%=MOD;
    while(res.size()>1&&(!res.back())) res.pop_back();
    return res;
}
auto div(vector<lint> a,vector<lint> b){
    const auto n=(int)(a.size());
    const auto m=(int)(b.size());
    auto ivs=math.inv(b[m-1]);
    vector<lint> res(n-m+1);
    for(auto i=n-1;i>m-2;--i){
        res[i-m+1]=a[i]*ivs%MOD;
        rep(j,0,m) (a[i-j]+=MOD-b[m-1-j]*res[i-m+1]%MOD)%=MOD;
    }
    return res;
}
class tree{
private:
    vector<vector<int>> gr;
    vector<int> siz;
    vector<lint> invw;
    lint ans;
    auto dfsw(int u,int f=-1)->vector<lint>{
        vector<lint> res(1);res[0]=1;
        siz[u]=1;
        vector<pair<vector<lint>,int>> ch;
        for(auto&x:gr[u]) if(x!=f) ch.emplace_back(dfsw(x,u),siz[x]),siz[u]+=siz[x];
        (ans+=(siz[u]-1))%=MOD;
        auto maxlen=1;
        for(auto&[x,sz]:ch) maxlen=max(maxlen,(int)(x.size()));
        for(auto&[x,sz]:ch) res=convlution(res,x);
        vector<lint> ansa(maxlen+1);
        for(auto&[x,sz]:ch){
            const auto info=div(res,x);
            rep(ns,0,(int)(info.size())) rep(nl,0,(int)(x.size())){
                const auto adp=x[nl]*info[ns]%MOD*invw[ns+nl]%MOD*nl%MOD;
                (ansa[nl+1]+=adp)%=MOD;
                (ans+=MOD-adp*sz%MOD)%=MOD;
            }
        }
        if(ch.empty()) ansa[1]=1;
        return ansa;
    }
public:
    auto link(int u,int v){
        gr[u].emplace_back(v);
        gr[v].emplace_back(u);
    }
    auto calc(){
        dfsw(0);
        return ans;
    }
    tree(int _n):gr(_n),siz(_n),invw(_n+7),ans(0){
        rep(i,1,_n+7) invw[i]=math.inv(i);
    }
};
int main(){
    ios::sync_with_stdio(false),inf.tie(nullptr);
    int c,T;inf>>c>>T;
    while(T--) []{
        int n;inf>>n;tree gr(n);
        rep(i,0,n-1){
            int u,v;inf>>u>>v;--u;--v;
            gr.link(u,v);
        }
        ouf<<gr.calc()<<'\n';
    }();
    return 0;
}
