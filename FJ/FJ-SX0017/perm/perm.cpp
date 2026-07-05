#include "perm.h"
#include <bits/stdc++.h>

using namespace std;

void init(int c, int t) {
    return;
}
vector<int> ans, res;
// #define pii pair<int, int>
// #define mk make_pair
vector<int> pos, rest;
std::vector<int> perm(int n) {
    ans.resize(n);
    res.resize(n);
    for(int i = 0; i < n; ++i)
        ans[i] = -1, res[i] = 0;
    pos.clear();
    res[n - 1] = n;
    ans.push_back(n);
    res.push_back(n + 1);
    pos.push_back(n);
    int p = n - 2;
    for(; p >= 0; --p){
        res[p] = query(0, p);
        if(res[p] != res[p + 1]){
            ans[p + 1] = res[p];
            // pos.emplace_back(cur, p + 1);
            pos.emplace_back(p + 1);
        }
        if(res[p] == 0) break;
    }
    // cerr << p + 1 << endl;
    // for(int i = 0; i < n; ++i)
    //     cout << ans[i] << " \n"[i == n - 1];
    if(p == -1) ans[0] = 0;
    // ans[p + 1] = 0;
    int last = 0, j = (int)pos.size() - 1;
    // while(last == ans[pos[j]]){
    //     ++last;
    //     if(j != (int)pos.size() - 1)
    //         for(int x = pos[j + 1] + 1; x < pos[j]; ++x)
    //             rest.push_back(x);
    //     if(j == 0) break;
    //     --j;
    // }
    // auto push1 = [&](const int& x){
    //     while(ans[t1] != -1) ++t1;
    //     ans[t1] = x;
    // }
    auto push2 = [&](const int& x){
        ans[rest.back()] = x;
        rest.pop_back();
    };
    for(int i = p + 1; i >= 0; --i){
        int cur = i == 0 ? n : query(i, n - 1);
        // cout << i << ' ' << cur << ' ' << last << '\n';
        if(cur != last){
            ans[i] = last;
            // ++last;
            while(1){
                int k = min(ans[pos[j]], cur);
                for(int x = last + 1; x < k; ++x)
                    push2(x);
                // cout << "calc : " << last << ' ' << k << endl;
                last = k;
                if(ans[pos[j]] >= cur) break;
                if(j != (int)pos.size() - 1)
                    for(int x = pos[j + 1] + 1; x < pos[j]; ++x)
                        rest.push_back(x);
                --j;
            }
            // for(int i = 0; i < n; ++i)
            //     cout << ans[i] << " \n"[i == n - 1];
        }
        else
            rest.push_back(i);
    }
    // for(int i = 0; i < n; ++i)
    //     cout << ans[i] << " \n"[i == n - 1];
    // cerr << res[69] << ' ' << res[70] << ' ' << res[71] << ' ' << ans[70] << endl;
    ans.pop_back();
    return ans;
}
// g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static && ./perm