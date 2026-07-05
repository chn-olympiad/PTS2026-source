#include<bits/stdc++.h>
using namespace std;
#include "starmap.h"
int C;
void init(int c, int t) {
    C=c;
    return;
}
#define vi vector<int>
#define pii pair<int,int>
#define ull unsigned long long
#define rep(x,y,z) for(int x=(y);x<=(z);x++)
#define per(x,y,z) for(int x=(y);x>=(z);x--)
#define eb emplace_back
#define pob pop_back
#define fi first
#define se second
#define debug(x) (cerr<<"line("<<__LINE__<<") "<<#x<<": "<<(x)<<"\n")
#define all(x) begin(x),end(x)
#define N 505
#define vpii vector<pii>
#define mkp make_pair 
set<int> g[N];
#define emp emplace
int deg[N];
int id[15][15];
#define rod helloworldhahahaah
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    if(C<3){
        unordered_map<int,int>pre;
        unordered_map<int,int>dmp;
        queue<int> q;
        int c=0;
        rep(i,1,n){
            rep(j,i+1,n){
                id[i][j]=(c++);
            }
        }
        map<pii,bool> mp;
        rep(i,0,m-1){
            mp[minmax(u[i],v[i])]=1;
        }
        int cs=0;
        rep(i,1,n){
            rep(j,i+1,n){
                if(mp[{i,j}]){
                    cs|=1<<id[i][j];
                }
            }
        }
        q.emp(cs);
        pre[cs]=-1;
        vi ot;
        rep(S,0,(1<<n)-1){
            int xr=0;
            if(__builtin_popcount(S)!=k) continue;
            rep(i,1,n){
                if((S>>(i-1))&1){
                    rep(j,1+i,n){
                        if(((S>>(j-1))&1)){
                            xr|=(1<<id[i][j]);
                        }
                    }
                }
            }
            ot.eb(xr);
            dmp[xr]=S;
        } 
        int ANS=cs,as=m;
        // assert(0);
        for(;q.size();){
            int S=q.front();
            // cerr<<"S: "<<bitset<6>(S)<<"\n";
            q.pop();
            int d=__builtin_popcount(S);
            if(d>as){
                as=d;
                ANS=S;
                if(d==n*(n-1)/2) break;
            }
            
            for(int&i:ot){
                if(!pre.count(i^S)){
                    q.emp(i^S);
                    pre[i^S]=S;
                }
            }
        }
        report(as);
        int st=0;
        int T=ANS;
        // cerr<<"T: "<<T<<"\n";
        vi rea;
        for(;pre[T]!=-1;){
            // cerr<<T<<"\n";
            rea.eb(dmp[T^pre[T]]);
            st++;
            if(st>=501){
                st=505;
                break;
            }
            T=pre[T];
        }
        if(rea.size()<=500){
            for(int&i:rea){
                // cerr<<"i: "<<bitset<4>(i)<<"\n";
                vi v;
                rep(j,1,n){
                    if((i>>(j-1))&1){
                        v.eb(j);
                    }
                }
                invert(v);
            }
        }
        return;
    }
        // map<pii,bool> mp;
    rep(i,1,n){
        deg[i]=n-1;
        rep(j,1,n) if(i!=j)g[i].emplace_hint(end(g[i]),j);
    }
    rep(i,0,m-1){
        deg[u[i]]--;
        deg[v[i]]--; 
        g[u[i]].erase(v[i]);
        g[v[i]].erase(u[i]);
    }
    set<int> s;
    int res=0;
    rep(i,1,n){
        if(deg[i]>=2){
            s.emp(i);
            res+=(deg[i]%2);
        }
    }
    res/=2;
    // debug(res);
    // debug(n*(n-1)/2);
    report(n*(n-1)/2-res);
    for(;s.size();){
        int u=*begin(s);
        s.erase(begin(s));
        for(;g[u].size()>1;){
            int x=*begin(g[u]);
            g[u].erase(begin(g[u]));
            g[x].erase(u);
            int y=*begin(g[u]);
            g[y].erase(u);
            g[u].erase(begin(g[u]));
            if(g[x].count(y)){
                g[x].erase(y);
                g[y].erase(x);
                if(g[x].size()==1){
                    s.erase(x);
                }
                if(g[y].size()==1){
                    s.erase(y);
                }
            }else{
                g[x].emp(y);
                g[y].emp(x);
                if(g[x].size()==2){
                    s.emp(x);
                }
                if(g[y].size()==2){
                    s.emp(y);
                }
            }
            // cerr<<"{"<<x<<","<<u<<","<<y<<"\n";
            invert(vi({x,u,y}));
        }
    }
    rep(i,1,n) g[i].clear();
    rep(i,1,n)  deg[i]=0;
}

