#include <iostream>
#include <map>
#include "perm.h"
using namespace std;

const int N = 3e4 + 5;
int c, T, n;
int ans[N];

void init(int _c, int _T){
    c = _c, T = _T;
}

map<int, int> mp[N];
map<int, pair<int, int> > mp1, mp2;

int qry(int l, int r){
    if (mp[l].find(r) != mp[l].end()){
        return mp[l][r];
    }
    int tmp = query(l - 1, r - 1);
    mp[l][r] = tmp;
    if (l == 1){
        if (mp1.find(tmp) == mp1.end()){
            mp1[tmp] = {r, r};
        }
        else{
            auto x = mp1[tmp];
            x.first = min(x.first, r);
            x.second = max(x.second, r);
        }
    }
    if (r == n){
        if (mp2.find(tmp) == mp2.end()){
            mp2[tmp] = {l, l};
        }
        else{
            auto x = mp2[tmp];
            x.first = min(x.first, l);
            x.second = max(x.second, l);
        }
    }
    return tmp;
}

vector<int> perm(int _n){
    n = _n;
    // init
    mp1.clear(), mp2.clear();
    for (int i = 1; i <= n; i++){
        mp[i].clear();
    }
    // find 0
    int l = 1, r = n, cnt = 0;
    while (l < r){
        if (cnt % 2 == 0){
            int mid = (l + r) / 2;
            if (qry(1, mid) > 0){
                r = mid;
            }
            else{
                l = mid + 1;
            }
        }
        else{
            int mid = (l + r + 1) / 2;
            if (qry(mid, n) > 0){
                l = mid;
            }
            else{
                r = mid - 1;
            }
        }
        cnt++;
    }
    ans[l] = 0;
    // find others
    int nl = l, nr = l, nn = 0;
    vector<int> vl;
    while (1 < nl || nr < n){
        if (nl > 1 && qry(1, nr) > nn + 1){
            l = 1, r = nl - 1;
            if (!mp2.empty()){
                auto x = mp2.upper_bound(nn + 1);
                if (x != mp2.end()){
                    l = x->second.second;
                }
                if (x != mp2.begin()){
                    r = (--x)->second.first - 1;
                }
            }
            while (l < r){
                int mid = (l + r + 1) / 2;
                if (qry(mid, n) > nn + 1){
                    l = mid;
                }
                else{
                    r = mid - 1;
                }
            }
            ans[l] = nn + 1;
            for (int i = l + 1; i < nl; i++){
                vl.push_back(i);
            }
            nl = l;
        }
        else{
            l = nr + 1, r = n;
            if (!mp1.empty()){
                auto x = mp1.upper_bound(nn + 1);
                if (x != mp1.end()){
                    r = x->second.first;
                }
                if (x != mp1.begin()){
                    l = (--x)->second.second + 1;
                }
            }
            while (l < r){
                int mid = (l + r) / 2;
                if (qry(1, mid) > nn + 1){
                    r = mid;
                }
                else{
                    l = mid + 1;
                }
            }
            ans[l] = nn + 1;
            for (int i = nr + 1; i < l; i++){
                vl.push_back(i);
            }
            nr = l;
        }
        int tmp = qry(nl, nr) - 1;
        for (int i = 1; i <= tmp - nn - 1; i++){
            ans[vl.back()] = nn + i + 1;
            vl.pop_back();
        }
        nn = tmp;
    }
    // return
    vector<int> v;
    for (int i = 1; i <= n; i++){
        v.push_back(ans[i]);
    }
    return v;
}