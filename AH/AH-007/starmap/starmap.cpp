#include <bits/stdc++.h>
#include "starmap.h"
#define ll long long
using namespace std;
int C;
void init(int c, int t) { C = c; }
namespace qwq {
    const int N = 505;
    int n, m, k, p;
    bool vis[N];
    bitset<N> bt[N], tmp;
    vector<vector<int> > op;
    void Op(vector<int> vec) {
        op.emplace_back(vec);
        for(auto v : vec) tmp[v] = 1;
        for(auto v : vec) tmp[v] = 0, bt[v] ^= tmp, tmp[v] = 1;
        for(auto v : vec) tmp[v] = 0;
    }
    void Solve1() {
        int i; deque<int> q;
        for(i = 1; i <= n; i++) if((n - 1 - bt[i].count()) % 2 == 0) q.emplace_front(i);
        else q.emplace_back(i);
        while(!q.empty()) {
            int u = q.front(), cnt = 0, cnte = 0;
            q.pop_front();
            if(vis[u]) continue;
            vis[u] = true;
            // cerr << u << endl;
            vector<int> rem, _rem;
            for(i = 1; i <= n; i++) if(!vis[i]) {
                rem.emplace_back(i), cnt++;
                if(!bt[u][i]) cnte++, _rem.emplace_back(i);
            }
            if(cnt <= 2) {
                int t = (!bt[rem[0]][rem[1]]) + (!bt[u][rem[0]]) + (!bt[u][rem[1]]);
                if(t > 1) rem.emplace_back(u), Op(rem);
                // cerr << "QwQ" << endl;
                break;
            }
            while(_rem.size() > 1) {
                int x = _rem.back(); _rem.pop_back();
                int y = _rem.back(); _rem.pop_back();
                Op({x, y, u});
            }
            if(!_rem.empty()) q.emplace_front(_rem[0]);
        }
        for(i = 1; i <= n; i++) vis[i] = false;
        int ans = 0;
        for(i = 1; i <= n; i++) ans += bt[i].count();
        // cerr << ans << endl;
        report(ans / 2);
        for(auto v : op) invert(v);
    }
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    int i; qwq::n = n, qwq::m = m, qwq::k = k, qwq::p = p, qwq::op.clear();
    for(i = 1; i <= n; i++) qwq::bt[i].reset();
    for(i = 0; i < m; i++) qwq::bt[u[i]][v[i]] = qwq::bt[v[i]][u[i]] = 1;
    qwq::Solve1();
}