#include <bits/stdc++.h>
#include "perm.h"

#define pii pair<int,int>
#define fi first
#define se second
#define mp(x,y) make_pair(x,y)
#define rep(i,l,r) for(int i=(l);i<=(r);i++)
#define pb(x) push_back(x)
#define all(s) s.begin(),s.end()

using namespace std;

int C;

int query(int l, int r);
void init(int c, int t){
    C=c;
}

const int N=3e4+10;

vector<pair<pii,int> > dp;
bool cmp(pair<pii,int> x,pair<pii,int> y){
    return x.fi.se<y.fi.se;
}
int l[N],r[N],L,R,res[N];
vector<int> ans;
map<int,map<int,int> > mp;
set<int> s;

int inline ask(int _l,int _r){
    if(mp.count(_l) && mp[_l].count(_r)){
        return mp[_l][_r];
    }
    return mp[_l][_r]=query(_l,_r);
}

std::vector<int> perm(int n){
    dp.clear();
    mp.clear();
    int u=0,d=n-1;
    while(u<d){
        int mid=(u+d)/2;
        if(ask(0,mid)>0){
            d=mid;
        }else{
            u=mid+1;
        }
    }
    L=R=d;
    l[0]=r[0]=d;
    rep(i,1,n-1){
        if(ask(L,R)>i){
            l[i]=L,r[i]=R;
            continue;
        }
        if(ask(0,R)>i){
            do{
                L--;
            }while(ask(L,R)<=i);
            l[i]=r[i]=L;
        }else{
            do{
                R++;
            }while(ask(L,R)<=i);
            l[i]=r[i]=R;
        }
    }
    rep(i,0,n-1){
        dp.pb(mp(mp(l[i],r[i]),i));
    }
    sort(all(dp),cmp);

    s.clear();
    rep(i,0,n-1) s.insert(i);

    rep(i,0,n-1){
        auto it=s.lower_bound(dp[i].fi.fi);
        res[*it]=dp[i].se;
        s.erase(it);
    }
    ans.clear();
    rep(i,0,n-1) ans.pb(res[i]);
    return ans;
}