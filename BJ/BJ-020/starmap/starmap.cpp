#include"starmap.h"
#include<bits/stdc++.h>
namespace JZQ{
    using namespace std;
    typedef long long ll;
    typedef pair<int,int> pii;
    typedef pair<int,ll> pil;
    typedef pair<ll,int> pli;
    typedef pair<ll,ll> pll;
    template<typename T>
    void chkmin(T &x,const T &y){x=min(x,y);}
    template<typename T>
    void chkmax(T &x,const T &y){x=max(x,y);}
    const int inf=0x3f3f3f3f;
    const ll infll=0x3f3f3f3f3f3f3f3f;
    const int N=505;
    int n,m,k,p,ans=0;
    vector<int> s;
    vector<vector<int>> sol,vec,stk;
    bitset<1<<28> vis;
    int id[N][N];
    void myInvert(int &stat,const vector<int> &vec){
        for(int i=0;i<vec.size();i++){
            for(int j=i+1;j<vec.size();j++){
                int u=vec[i],v=vec[j];
                if(u>v) swap(u,v);
                stat^=(1<<id[u][v]);
            }
        }
    }
    void dfs1(int i,int cnt){
        if(cnt==k){
            vec.push_back(s);
            return;
        }
        if(i>n) return;
        dfs1(i+1,cnt);
        s.push_back(i);
        dfs1(i+1,cnt+1);
        s.pop_back();
    }
    void dfs2(int cnt,int stat){
        if(vis[stat]) return;
        vis[stat]=1;
        int tmp=__builtin_popcount(stat);
        if(tmp>ans){
            ans=tmp;
            sol=stk;
        }
        if(cnt<p){
            int oldstat=stat;
            for(auto v:vec){
                stk.push_back(v);
                myInvert(stat,v);
                dfs2(cnt+1,stat);
                stat=oldstat;
                stk.pop_back();
            }
        }
    }
    void init(int c,int t){}
    void starmap(const vector<int> &u,const vector<int> &v){
        int tot=0;
        for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) id[i][j]=tot++;
        int stat=0;
        for(int i=0;i<m;i++){
            if(u[i]<v[i]) stat|=(1<<id[u[i]][v[i]]);
            else stat|=(1<<id[v[i]][u[i]]);
        }
        vec.clear(),s.clear();
        dfs1(1,0);
        ans=0,sol.clear(),vis=0,stk.clear();
        dfs2(0,stat);
        report(ans);
        for(const auto &v:sol) invert(v);
    }
}
void init(int c,int t){JZQ::init(c,t);}
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
    JZQ::n=n,JZQ::m=m,JZQ::k=k,JZQ::p=p;
    JZQ::starmap(u,v);
}