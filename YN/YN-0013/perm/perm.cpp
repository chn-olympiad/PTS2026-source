#include<bits/stdc++.h>
#include "perm.h"
int id;
void init(int c, int t) {
    id = c;
    return;
}
std::vector<int> perm(int n) {
    std::vector<int> ans,s;
    ans.resize(n);
    for(int i = 0; i<n; i++) s.push_back(i);
    int l = 0, r = n-1, L = 0, R = 0, now = 0;
    if(id<9 || id>10) {
        while(l<=r){
            int mid = l+r>>1;
            if(query(0,mid)!=0) L = R = mid, r = mid-1;
            else l = mid+1;
        }
    }
    s.erase(lower_bound(s.begin(),s.end(),L)); ans[L] = 0;
    while(1){
        int tmp = query(L,R);
        for(int i = now+1; i<tmp; i++){
            int x = *lower_bound(s.begin(),s.end(),L);
            ans[x] = i, s.erase(lower_bound(s.begin(),s.end(),L));
        }
        if(L==0 && R==n-1) break;
        now = tmp;
        if(query(0,R)==tmp){
            l = R+1, r = n-1;
            while(l<=r){
                int mid = l+r>>1;
                if(query(L,mid)!=tmp) R = mid, r = mid-1;
                else l = mid+1;
            }
            s.erase(lower_bound(s.begin(),s.end(),R)), ans[R] = tmp;
        } else{
            l = 0, r = L-1;
            while(l<=r){
                int mid = l+r>>1;
                if(query(mid,R)!=tmp) L = mid, l = mid+1;
                else r = mid-1;
            }
            s.erase(lower_bound(s.begin(),s.end(),L)), ans[L] = tmp;
        }
    }
    return ans;
}
