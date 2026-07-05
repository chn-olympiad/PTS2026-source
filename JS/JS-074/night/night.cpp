#include <bits/stdc++.h>
using namespace std;

int c, T, n, m, v;
deque <int> a, b;
string ans;

void dfs(deque <int> s, string opt) {
    if(s.size() == m) {
        deque <int> t = b;
        while(s.size()) {
            int p = s.front(), q = t.front();
            if(p != q) return;
            s.pop_front();
            t.pop_front();
        }
        ans = opt;
        return;
    }
    deque <int> L = s, R = s;
    int u = L.front(); L.pop_front();
    int v = L.front(); L.pop_front();
    L.push_back(u ^ v);
    dfs(L, opt + "1 ");
    if(ans != "No") return;
    u = R.back(); R.pop_back();
    v = R.back(); R.pop_back();
    R.push_front(u ^ v);
    dfs(R, opt + "2 ");
}

void Brute() {
    ans = "No";
    dfs(a, "");
    if(ans == "No") cout << "No\n";
    else cout << "Yes\n" << ans << '\n';
}

void special() {
    int sum = 0;
    while(a.size()) {
        sum ^= a.front();
        a.pop_front();
    }
    if(sum == b.front()) {
        cout << "Yes\n";
        for(int i = 1 ; i <= n - m; i++) cout << "1 ";
        cout << '\n';
    }
    else cout << "No\n";
}

int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios :: sync_with_stdio(0);
    cin.tie(0);
    cin >> c >> T;
    while(T--) {
        cin >> n >> m;
        a.clear();
        b.clear();
        for(int i = 1; i <= n; i++) {
            cin >> v;
            a.push_back(v);
        }
        for(int i = 1; i <= m; i++) {
            cin >> v;
            b.push_back(v);
        }
        if(1 <= c && c <= 2) Brute();
        else if(m == 1) special();
    }
    return 0;
}
