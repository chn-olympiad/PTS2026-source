#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define rep(i, a, b) for(ll i=a;i<=b;i++)
#define rrep(i, a, b) for(ll i=a;i>=b;i--)
void init(int c, int t) {
    return;
}
ll N;
unordered_map <ll, ll> mp;
ll Que(ll l, ll r){
    ll adt=l*N+r;
    if(mp.count(adt)){
        return mp[adt];
    }
    ll tmp=query(l, r);
    mp[adt]=tmp;
    return tmp;
}
ll findgreaterR(ll z, ll st, ll x){
    //固定左端点z时，从[st, n-1]中找到最小的y，使得query(z,y)>=x，-1表示找不到
    ll l=st, r=N-1, mid, ans=-1;
    while(l<=r){
        mid=(l+r)/2;
        if(Que(z, mid)>=x){
            ans=mid;r=mid-1;
        }else{
            l=mid+1;
        }
    }
    return ans;
}
ll findgreaterL(ll y, ll st, ll x){
    ll l=0, r=st, mid, ans=-1;
    while(l<=r){
        mid=(l+r)/2;
        if(Que(mid, y)>=x){
            ans=mid;l=mid+1;
        }else{
            r=mid-1;
        }
    }
    return ans;
}
std::vector<int> perm(int n) {
    mp.clear();
    N=n;
    ll pos0=findgreaterR(0, 0, 1);
    vector <int> res(n);
    fill(res.begin(), res.end(), -1);
    res[pos0]=0;
    ll Lest=pos0, Rest=pos0;
    rep(i, 1, n-1){
        if(Que(Lest, Rest)>i){
            rep(j, Lest, Rest){
                if(res[j]==-1){
                    res[j]=i;break;
                }
            }
            continue;
        }
        if(Que(Lest, n-1)>i){
            ll pos=findgreaterR(Lest, Rest+1, i+1);
            res[pos]=i;Rest=pos;
        }else{
            ll pos=findgreaterL(Rest, Lest-1, i+1);
            res[pos]=i;Lest=pos;
        }
    }
    return res;
}
//预计能得到51分，大败而归