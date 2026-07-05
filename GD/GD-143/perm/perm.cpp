#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 LL;
typedef pair<int, int> pii;

const int N = 1e5 + 10;

vector<pair<int, int> > b[N];

int T, id_;

void init(int c, int t) { id_ = c; T = t; }

int a[114514];

unordered_map<ll, int> f;

int ask(int l, int r) {
    if(f[l * 30001 + r]) return f[l * 30001 + r];
    return f[l * 30001 + r] = query(l, r);
}

vector<int> perm(int n) {
    f.clear();
    vector<int> ans(n), pos(n);
    for(int i = 0; i < n; i++) pos[i] = ans[i] = -1;
    int l = 0, r = n - 1, tem = 0;
    while(l < r) {
        int mid = l + r >> 1;
        if(ask(l, mid) > 0) r = mid;
        else l = mid + 1;
    }    
    pos[0] = l;
    b[pos[0]].push_back({pos[0], 0});
    int L = l, R = l;
    for(int i = 1; i < n; i = tem) {
        if(R == n - 1 || ask(0, R) > i) {
            l = 0, r = L - 1;
            while(l < r) {
                int mid = l + r + 1 >> 1;
                tem = ask(mid, R);
                if(tem > i) l = mid;
                else r = mid - 1;
            }
            L = r; pos[i] = r;
        }
        else {
            l = R + 1, r = n - 1;
            while(l < r) {
                int mid = l + r >> 1;
                tem = ask(L, mid);
                if(tem > i) r = mid;
                else l = mid + 1;
            }
            R = l; pos[i] = l;
        }
        tem = ask(L, R);
        b[pos[i]].push_back({pos[i], i});
        for(int j = i + 1; j < tem; j++)
            b[L + 1].push_back({R - 1, j}), pos[j] = L + 1;
        if(tem == n - 1) break;
    }

    for(int i = 0; i < n; i++)
        if(pos[i] == -1) b[0].push_back({n - 1, i});
    priority_queue<pii, vector<pii>, greater<pii> > heap;

    for(int i = 0; i < n; i++) {
        for(pii v : b[i])
            heap.push({v.first, v.second});
        ans[i] = heap.top().second; 
        heap.pop();
        b[i].clear();
    }
    return ans;
}