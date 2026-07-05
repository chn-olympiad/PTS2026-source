#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

void init(int c, int t){
    return;
}
std::vector<int> perm(int n){
    vector<int> le, ri;
    le.resize(n);
    ri.resize(n);
    le[n-1] = ri[0] = n;
    int Rbound = n;
    for(int i = 1; i < n; ++ i){
        ri[i] = query(i, n - 1);
        if(ri[i] == 0){
            Rbound = i;
            break;
        }
    }
    for(int i = n - 2; i >= 0; -- i){
        if(i + 2 == Rbound){
            break;
        }
        le[i] = query(0, i);
        if(le[i] == 0){
            break;
        }
    }
    vector<int> ans, pos;
    ans.resize(n);
    pos.resize(n);
    for(int i = 0; i < n; ++ i){
        pos[i] = -1;
        ans[i] = -1;
    }
    for(int i = 0; i <= n - 1; ++ i){
        int j = i;
        while(j < n - 1 && le[j+1] == le[i]) ++ j;
        if(j < n - 1){
            ans[j+1] = le[i];
            pos[le[i]] = j + 1;
        }
        i = j;
    }
    for(int i = n - 1; i >= 0; -- i){
        int j = i;
        while(j > 0 && ri[j-1] == ri[i]) -- j;
        if(j > 0){
            ans[j-1] = ri[i];
            pos[ri[i]] = j - 1;
        }
        i = j;
    }
    stack<int> can;
    int L = pos[0], R = pos[0];
    for(int i = 1; i < n; ++ i){
        if(pos[i] == -1){
            while(ans[can.top()] != -1) can.pop();
            ans[can.top()] = i;
        } else {
            if(pos[i] < L) for(int j = pos[i]; j < L; ++ j) can.push(j);
            if(pos[i] > R) for(int j = pos[i]; j > R; -- j) can.push(j);
            L = min(L, pos[i]);
            R = max(R, pos[i]);
        }
    }
    return ans;
}
