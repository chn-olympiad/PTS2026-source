#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#include "perm.h"
using namespace std;
using namespace __gnu_pbds;

void init(int c, int t){
    // zhang_kevin
    return;
}

bool box[30005];
int premin[30005], sufmin[30005];

vector<int> perm(int n){
    vector<int> res(n, -1);
    int lst = query(0, 0);
    for(int i = 1; i < n; i++){
        sufmin[i] = lst;
        int now = query(0, i);
        if(now != lst) res[i] = lst;
        lst = now;
    }
    lst = query(n - 1, n - 1);
    for(int i = n - 2; i >= 0; i--){
        premin[i] = lst;
        int now = query(i, n - 1);
        if(now != lst) res[i] = lst;
        lst = now;
    }
    tree<int, null_type, less<int>, rb_tree_tag> t;
    for(int i = 0; i < n; i++) box[i] = 0;
    for(int i = 0; i < n; i++) if(~res[i]) box[res[i]] = 1;
    for(int i = 0; i < n; i++) if(!box[i]) t.insert(i);
    int nxt = n - 1;
    for(int i = n - 1; i > 0; i--){
        if(!~res[i]){
            auto it = t.lower_bound(max(premin[i], sufmin[i]));
            res[i] = *it, box[*it] = 1, t.erase(it);
            // cerr << *it << '\n';
        }
    }
    for(int i = 0; i < n; i++) if(!box[i]) res[0] = i;
    // for(int i = 0; i < n; i++) cout << res[i] << ' ';
    return res;
}//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static