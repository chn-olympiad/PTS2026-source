#include "perm.h"
#include <bits/stdc++.h>
#define N 30005
int testcase;

void init(int c, int t) {
    testcase = c;
    return;
}

int qq[15][15];
bool vis[N];
int res[N];
std::vector<int> perm(int n) {
    std::vector<int> tmp;
    tmp.clear();
    for(int i = 0; i < n; i++) vis[i] = 0;
    if(testcase <= 3) {
        for(int i = 0; i < n; i++) for(int j = i; j < n; j++) qq[i][j] = query(i, j);
        for(int i = 0; i < n; i++) tmp.push_back(i);
        do {
            bool ok = 1;
            for(int i = 0; i < n; i++) for(int j = i; j < n; j++) {
                for(int k = 0; k < n; k++) vis[k] = 0;
                for(int k = i; k <= j; k++) vis[tmp[k]] = 1;
                for(int k = 0; k < n; k++) if(!vis[k]) {
                    if(k != qq[i][j]) ok = 0;
                    break;
                }
            }
            if(ok) return tmp;
        } while(next_permutation(tmp.begin(), tmp.end()));
        return tmp;
    }
    else if(testcase == 9 || testcase == 10) {
        for(int i = 1; i < n; i++) res[i] = 0;
        int pre = 1;
        for(int i = 1; i < n; i++) {
            int ttmp = query(0, i);
            if(ttmp != pre) res[i] = pre, vis[pre] = 1;
            pre = ttmp;
        }
        for(int i = n-1, j = n-1; i; i--) {
            if(!res[i]) {
                while(vis[j]) j--;
                res[i] = j;
                vis[j] = 1;
            }
        }
        for(int i = 0; i < n; i++) tmp.push_back(res[i]);
        return tmp;
    }
    else if(testcase == 11 || testcase == 12) {
        int pre = -1, K = n-1;
        for(int i = 1; i < n; i++) {
            int ttmp = query(i, n-1);
            tmp.push_back(ttmp);
            if(ttmp == 0) {
                K = i-1;
                break;
            }
        }
        std::vector<int> tmp1;
        tmp1.clear();
        for(int j = n-2; j >= K; j--) tmp1.push_back(query(0, j));
        while((int)tmp1.size()) {
            tmp.push_back(tmp1.back());
            tmp1.pop_back();
        }
        return tmp;
    }
    return tmp;
}