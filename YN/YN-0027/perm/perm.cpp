#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
#define For(x,y,z) for(int x = y;x <= z;x++)

using ll = long long;

int fl = 0;

void init(int c, int t) {
    if(c <= 10 && c >= 9) fl = 1;
    return;
}

map<pair<int,int>,int> mp;

int Q(int l,int r){
    if(mp[{l,r}] != 0){
        // cerr << l << " " << r << " " << mp[{l,r}] << endl;
        return mp[{l,r}]==-1?0:mp[{l,r}];
    }
    // cerr << l << " " << r; 
    int ans = query(l,r);
    mp[{l,r}] = (ans == 0?-1:ans);
    // cerr << " " << ans << endl;
    return ans;
}

std::vector<int> perm(int n) {
    mp.clear();
    int l = -1,r = n-1;
    vector<int> ans(n);
    deque<int> dq;
    if(fl==0){
        while(l+1<r){
            int mid = (l+r)/2;
            if(Q(0,mid) == 0){
                l = mid;
            }else{
                r = mid;
            }
        }
        l=r;
    }else l = 0;
    pair<int,int> a = {l,l};
    ans[l] = 0;
    // cerr << l << endl;
    // return ans;
    mp[{l,l}] = 1;
    int get = 0;
    int d;
    pair<int,int> ed = {0,n-1};
    while(a != ed){
        if(Q(0,a.second) != get+1){
            // for(int i = a.first-1;i >= 0;i--){
            //     if(Q(i,a.second) != get+1){
            //         // cerr << "asd" << i << endl;
            //         ans[i] = get+1;
            //         for(int j = get+2;j < Q(i,a.second);j++){
            //             ans[dq.front()] = j;dq.pop_front();
            //         }
            //         get = Q(i,a.second)-1;
            //         a = {i,a.second};
            //         break;
            //     }
            //     dq.push_front(i);
            // }
            int ll = 0,rr = a.first;
            while(ll+1<rr){
                int mid = (ll+rr)/2;
                if(Q(mid,a.second) != get+1){
                    ll = mid;
                }else{
                    rr = mid;
                }
            }
            ans[ll] = get+1;
            For(i,ll+1,a.first-1){
                dq.push_front(i);
            }
            for(int j = get+2;j < Q(ll,a.second);j++){
                ans[dq.front()] = j;dq.pop_front();
            }
            get = Q(ll,a.second)-1;
            a = {ll,a.second};
        }else{
            // for(int i = a.second+1;i < n;i++){
            //     if(Q(a.first,i) != get+1){
            //         // cerr << "asdasdd" << i << endl;
            //         ans[i] = get+1;
            //         for(int j = get+2;j < Q(a.first,i);j++){
            //             ans[dq.back()] = j;dq.pop_back();
            //         }
            //         get = Q(a.first,i)-1;
            //         a = {a.first,i};
            //         break;
            //     }
            //     dq.push_back(i);
            // }
            int ll = a.second,rr = n-1;
            while(ll+1<rr){
                int mid = (ll+rr)/2;
                if(Q(a.first,mid) != get+1){
                    rr = mid;
                }else{
                    ll = mid;
                }
            }
            // ll++;
            ll = rr;
            ans[ll] = get+1;
            For(i,a.second+1,ll-1) dq.push_back(i);
            for(int j = get+2;j < Q(a.first,ll);j++){
                ans[dq.back()] = j;dq.pop_back();
            }
            get = Q(a.first,ll)-1;
            a = {a.first,ll};
        }
        // cerr << a.first << " " << a.second << " " << get << ":::\n";
        // For(i,0,n-1) cerr << ans[i] << ' ';
        // cerr << "\n";
    }
    return ans;
}