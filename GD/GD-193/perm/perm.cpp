#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
using uint = unsigned int; using ll = long long; using ull = unsigned long long; using ld = long double;
using pii = pair<int, int>; using pll = pair<ll, ll>;
void fileIO(const string &s) { freopen((s + ".in").c_str(), "r", stdin); freopen((s + ".out").c_str(), "w", stdout); }
int test_id, test_case = 1, test_num;

void init(int c, int t) {
    test_id = c, test_num = t;
    return;
}
vector<int> perm(int n) {
    vector<int> pre(n);
    vector<int> suf(n);
    vector<int> p(n, -1);
    int zero_pos = n - 1;
    for(int i = 0; i < n - 1; i++) {
        pre[i] = query(i + 1, n - 1);
        if(pre[i] == 0) { zero_pos = i; break; }
    }
    for(int i = n - 1; i > zero_pos; i--) {
        suf[i] = query(0, i - 1);
    }
    vector<bool> vis(n);
    for(int i = 0; i < n; i++) {
        if(vis[pre[i]] == false) p[i] = pre[i], vis[pre[i]] = true;
    }
    for(int i = n - 1; i >= 0; i--) {
        if(vis[suf[i]] == false) p[i] = suf[i], vis[suf[i]] = true;
    }
    vector<int> gr(n, -1);
    for(int i = 0; i < n; i++) {
        if(p[i] == -1) gr[i] = max(gr[i], pre[i]);
    }
    for(int i = n - 1; i >= 0; i--) {
        if(p[i] == -1) gr[i] = max(gr[i], suf[i]);
    }
    priority_queue<pii, vector<pii>, less<pii> > pq;
    for(int i = 0; i < n; i++) if(p[i] == -1) {
        pq.emplace(gr[i], i);
    }
    vector<int> rst;
    for(int i = 0; i < n; i++) if(vis[i] == false) rst.emplace_back(i);
    // assert(rst.size() == pq.size());
    while(!pq.empty()) {
        auto [g, i] = pq.top(); pq.pop();
        // assert(rst.back() >= g);
        p[i] = rst.back(); rst.pop_back();
    }
    // cout << "pre : ";
    // for(auto x : pre) cout << x << " ";
    // cout << "\n";
    // cout << "suf : ";
    // for(auto x : suf) cout << x << " ";
    // cout << "\n";
    // cout << "p : ";
    // for(auto x : p) cout << x << " ";
    // cout << "\n";

    return p;
}