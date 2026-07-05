#include<bits/stdc++.h>
#define rep(i,a,b) for(auto i=a;i<b;++i)
using namespace std;
ifstream inf("industry.in");
ofstream ouf("industry.out");
template<class _Ty>
using heap=priority_queue<_Ty,vector<_Ty>,greater<_Ty>>;
class tree{
private:
    vector<vector<int>> gr,idc;
    map<pair<int,int>,int> id;
    vector<int> val,pre,uf;
    auto init(){
        const auto n=(int)(gr.size());
        auto ucnt=0;
        vector<vector<int>> cur(n*2),tgt(n*2);
        val.resize(n*2);
        vector<int> cnt(n*2);
        rep(u,0,n) for(auto&i:gr[u]) id[{u,i}]=ucnt++;
        auto ecnt=0;
        rep(u,0,n) for(auto&i:gr[u]) for(auto&j:gr[u]) if(i!=j){
            ++cnt[id[{u,i}]];
            tgt[id[{j,u}]].emplace_back(id[{u,i}]);
            ++ecnt;
        }
        heap<pair<vector<int>,int>> q;
        rep(i,0,ucnt) if(!cnt[i]) q.emplace(vector<int>(),i);
        map<vector<int>,int> idq;
        auto rkcnt=0;
        // for(auto&[a,b]:id) clog<<a.first<<' '<<a.second<<": "<<b<<'\n';
        while(!q.empty()){
            const auto[s,u]=q.top();q.pop();
            if(idq.count(s)) val[u]=idq[s];
            else val[u]=idq[s]=rkcnt++;
            // clog<<val[u]<<'\n';
            for(auto&x:tgt[u]) if(cur[x].emplace_back(val[u]);!(--cnt[x])){
                sort(cur[x].begin(),cur[x].end(),greater<void>());
                q.emplace(cur[x],x);
            }
        }
    }
    auto dfs(int u,int f=-1)->void{
        uf[u]=f;
        for(auto&i:gr[u]) if(i!=f) dfs(i,u);
    }
public:
    auto link(int u,int v){
        gr[u].emplace_back(v);
        gr[v].emplace_back(u);
    }
    auto chk_init(){
        const auto n=(int)(gr.size());
        dfs(0);
        init();
        rep(i,1,n) ++pre[val[id[{i,uf[i]}]]];
        for(auto i=n*2-2;~i;--i) pre[i]+=pre[i+1];
        rep(u,0,n) for(auto&x:gr[u]) idc[u].emplace_back(id[{u,x}]);
    }
    auto count(int x,int y,int r){
        if(x==y) return true;
        if(r==1) return false;
        const auto n=(int)(gr.size());
        auto uval=val[id[{y,uf[y]}]];
        auto px=uf[x],pl=x;
        while(~px){
            if(px==y) uval=val[id[{px,pl}]];
            pl=px;
            px=uf[px];
        }
        px=uf[x],pl=x;
        auto xcnt=pre[uval+1]+1;
        if(x&&val[id[{x,uf[x]}]]>uval) --xcnt;
        if(y&&val[id[{y,uf[y]}]]>uval) --xcnt;
        while(~px){
            auto getid=[&](int u,int v){
                if(gr[u].size()>30) return id[{u,v}];
                rep(i,0,(int)(gr[u].size())) if(gr[u][i]==v) return idc[u][i];
                return -1;
            };
            if(px!=y&&px&&val[getid(px,uf[px])]>uval) --xcnt;
            if(val[getid(px,pl)]>uval) ++xcnt;
            pl=px;
            px=uf[px];
        }
        // dfs(x);
        // auto xcnt=1;
        // const auto w=val[id[{y,uf[y]}]];
        // rep(i,0,n) if(i!=x) xcnt+=val[id[{i,uf[i]}]]>w;
        return xcnt<r;
    }
    tree(int _n):gr(_n),idc(_n),pre(_n*2),uf(_n){}
};
int main(){
    ios::sync_with_stdio(false),inf.tie(nullptr);
    int c,n;inf>>c>>n;
    tree gr(n);
    rep(i,0,n-1){
        int u,v;inf>>u>>v;--u;--v;
        gr.link(u,v);
    }
    gr.chk_init();
    int q;inf>>q;
    rep(i,0,q){
        int s,t,ox,oy,r;inf>>s>>t>>ox>>oy>>r;--s;--t;
        ouf<<gr.count(s,t,r)<<'\n';
    }
    return 0;
}