#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c,int t){return;}
vector<int> perm(int n){
    int x = 0,y = n - 1,cnt;
    while(x <= y){
        int mid = (x + y) >> 1;
        cnt = query(x,mid);
        if(x == y) break;
        if(!cnt) x = mid + 1;
        else y = mid;
    }
    vector<int> ans(n,-1);
    ans[x] = 0;
    for(int i = cnt;i < n;i++){
        int l = y + 1,r = n - 1;
        while(l <= r){
            int mid = (l + r) >> 1;
            cnt = query(x,mid);
            if(l == r) break;
            if(cnt <= i) l = mid + 1;
            else r = mid;
        }
        if(cnt > i){
            ans[l] = i;
            for(int j = x + 1,k = i + 1;k < cnt;k++){
                while(~ans[j]) j++;
                ans[j] = k;
            }
            y = r,i = cnt - 1;
            continue;
        }
        l = 0,r = x - 1;
        while(l <= r){
            int mid = (l + r + 1) >> 1;
            cnt = query(mid,y);
            if(l == r) break;
            if(cnt <= i) r = mid - 1;
            else l = mid;
        }
        if(cnt > i){
            ans[l] = i;
            for(int j = l + 1,k = i + 1;k < cnt;k++){
                while(~ans[j]) j++;
                ans[j] = k;
            }
            x = l,i = cnt - 1;
            continue;
        }
    }
    return ans;
}
