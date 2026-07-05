#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
const int N = 3e5 + 10;
int ans[N];
void init(int c , int t){
    return ;
}
vector<int> perm(int n){
    int l = 0,r = n - 1,now = 1;
    while(l != r){
        int mid = (l + r) >> 1;
        int x = query(l , mid);
        if(x >= 1)r = mid;
        else l = mid + 1;
    }
    queue<int> q;
    ans[l] = 0;
    for(int i = 1;i < n;i ++){
        if(l == 0 && r == n - 1 || now > i){
            ans[q.front()] = i;
            q.pop();
            continue;
        }
        if(l == 0 || (l > 0 && query(0 , r) == i)){
            int L = r + 1,R = n - 1,mid;
            while(L != R){
                mid = (L + R) >> 1;
                if(query(l , mid) > i)R = mid;
                else L = mid + 1;
            }   
            for(int i = r + 1;i < L;i ++){
                q.push(i);
            }
            ans[L] = i;
            r = L;
        }
        else{
            int L = 0,R = l - 1,mid;
            while(L != R){
                mid = (L + R) >> 1;
                if(query(mid + 1 , r) > i)L = mid + 1;
                else R = mid;
            }
            for(int i = L + 1;i < l;i ++){
                q.push(i);
            }
            ans[L] = i;
            l = L;
        }
        now = query(l , r);
    }
    vector<int> v;
    for(int i = 0;i < n;i ++)
        v.push_back(ans[i]);
    return v;
}