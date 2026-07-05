// 12pts
#include<bits/stdc++.h>
using namespace std;

const int kMaxN = 2e5 + 5;

int C, T, n, m, ok, a[kMaxN], b[kMaxN];
vector<int> res;

void dfs(vector<int> v) {
    if(ok) return;
    if(v.size() == n - m) {
        deque<int> q;
        for(int i = 1; i <= n; i++) {
            q.push_back(a[i]);
        }
        for(int x : v) {
            if(x == 1) {
                int tmp = q.front();
                q.pop_front();
                tmp ^= q.front();
                q.pop_front();
                q.push_back(tmp);
            } else {
                int tmp = q.back();
                q.pop_back();
                tmp ^= q.back();
                q.pop_back();
                q.push_front(tmp);
            }
        }
        int f = 1;
        for(int i = 1; i <= m; i++) {
            f &= (q.front() == b[i]);
            q.pop_front();
        }
        if(f) res = v, ok = 1;
        return;
    }
    v.push_back(1);
    dfs(v);
    v[v.size() - 1] = 2;
    dfs(v);
}

void solve() {
    ok = 0;
    cin >> n >> m;
    res.clear();
    for(int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    for(int j = 1; j <= m; j++) {
        cin >> b[j];
    }
    if(m == 1) {
        int sum = 0;
        for(int i = 1; i <= n; i++) sum ^= a[i];
        cout << (sum == b[1] ? "Yes\n" : "No\n");
        if(sum == b[1]) {
            for(int i = 1; i < n; i++) cout << "1 ";
            cout << '\n';
        }
        return;
    }
    if(C <= 2) {
        dfs(vector<int>());
        cout << (ok ? "Yes\n" : "No\n");
        for(int x : res) {
            cout << x <<' ';
        }
        (ok) && (cout << '\n');
    } else {
        cout << "No\n";
    }
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0);
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    for(cin >> C >> T; T; T--) solve();
    return 0;
}
