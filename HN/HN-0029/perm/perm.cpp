#include <bits/stdc++.h>
#include "perm.h"

int query(int l, int r);
void init(int c, int t){}

std::vector<int> perm(int n){
    std::vector<int> res(n, -1);
    std::vector<bool> vis(n, false);
    std::set<int> S; S.insert(-1); for(int i = 0; i < n; i++) S.insert(i);
    std::map<std::pair<int, int>, int> qryd;
    auto Query = [&](int l, int r){
        if(qryd.count({l, r})) return qryd[{l, r}];
        return qryd[{l, r}] = query(l, r);
    };
    auto findR = [&](int l, int Ls, int x){
        int L = l, R = n - 1;
        while(L < R){
            int mid = (L + R) >> 1;
            if(Query(Ls, mid) > x) R = mid;
            else L = mid + 1;
        }
        return L;
    };
    auto findL = [&](int r, int Rs, int x){
        int L = 0, R = r;
        while(L < R){
            int mid = (L + R + 1) >> 1;
            if(Query(mid, Rs) > x) L = mid;
            else R = mid - 1;
        }
        return L;
    };
    for(int i = 0, pl = 0, pr = 0; i < n; i++){
        if(vis[i]) continue;
        if(i){
            int lp = findL(pl, pr, i);
            if(Query(lp, pr) > i){
                int val = Query(lp, pr);
                int cnt = i; std::vector<int> V;
                for(auto it = S.find(lp); it != S.end() && *it <= pr && cnt < val; it++){
                    int j = *it; V.push_back(j);
                    vis[cnt] = true, res[j] = cnt++;
                }
                for(int j : V) S.erase(j);
                pl = lp;
                continue;
            }
        }
        int rp = findR(pr, pl, i), val = Query(pl, rp);
        if(i){
            int cnt = i; std::vector<int> V;
            for(auto it = S.find(rp); *it >= pl && cnt < val; it--){
                int j = *it; V.push_back(j);
                vis[cnt] = true, res[j] = cnt++;
            }
            for(int j : V) S.erase(j);
        }
        else{
            vis[0] = true, res[rp] = 0, pl = rp, S.erase(rp);
        }
        pr = rp;
    }
    return res;
}
