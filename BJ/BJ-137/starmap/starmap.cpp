#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
#define CO const
#define PB push_back
using CI=CO int;
using LL=long long;using CL=CO LL;
constexpr int N=500+5;
#define FOR(i,l,r) for(int i=(l);i<=(r);++i)
#define FER(i,r,l) for(int i=(r);i>=(l);--i)
int C;
set<int>a[N];
set<array<int,2>>s;
vector<vector<int>>an;
void del(CI x,CI y){
    s.erase({a[x].size(),x});
    s.erase({a[y].size(),y});
    if(a[x].count(y))a[x].erase(y);
    else a[x].insert(y);
    if(a[y].count(x))a[y].erase(x);
    else a[y].insert(x);
    s.insert({a[x].size(),x});
    s.insert({a[y].size(),y});
}
#define SE (*prev(s.end()))
void init(int c, int t){}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    s.clear();
    FOR(i,1,n)a[i].clear();
    FOR(i,0,m-1){
        a[u[i]].insert(v[i]);
        a[v[i]].insert(u[i]);
    }
    FOR(i,1,n)FOR(j,1,n)if(i!=j){
        if(a[i].count(j))a[i].erase(j);
        else a[i].insert(j);
    }
    FOR(i,1,n)s.insert({a[i].size(),i});
    an.clear();
    if(k%2==0){
        k/=2;
        if(k%2==0){
            int ans=n*(n-1)/2;
            if(ans%2!=m%2)--ans;
            report(ans);
        }else report(n*(n-1)/2);
        if(k==1){
            while(SE[0]>=1){
                CI p=SE[1];
                int x=*a[p].begin();del(p,x);
                an.push_back({p,x});
            }
        }
    }else{
        while(SE[0]>=2){
            CI p=SE[1];
            int x=*a[p].begin();del(p,x);
            int y=*a[p].begin();del(p,y);
            del(x,y);
            if(k==3)an.push_back({p,x,y});
        }
        int ans=0;
        FOR(i,1,n)ans+=a[i].size();
        report((n*(n-1)-ans)/2);
    }
    if(an.size()<=p)for(auto&x:an)invert(x);
}