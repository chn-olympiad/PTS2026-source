#include <bits/stdc++.h>
using namespace std;
int c,t;
int n,k;
string s;


namespace imc {
    void brute() {
        for (int i = n; i <= 15; ++i) for (int ts = 0; ts < (1 << i); ++ts) {
            // cerr << ts << '\n';
            string t = "";
            for (int j = 0; j < i; ++j) t = t + to_string((ts >> j) & 1);
            int si = t.find(s);
            if (si == -1) continue;
            auto cmp = [&](const pair<int,int>& x, const pair<int,int>& y) {
                return t.substr(x.first,x.second-x.first+1) < t.substr(y.first, y.second - y.first + 1);
            };
            pair<int,int> sp = {si,si+n-1};
            vector<pair<int,int>> a;
            for (int l = 0; l < t.size(); ++l) for (int r = l; r < t.size(); ++r) {
                a.emplace_back(l,r);
            }
            sort(a.begin(), a.end(), cmp);
            int pos = lower_bound(a.begin(), a.end(), sp, cmp) - a.begin();
            if (pos == k) {
                cout << t << '\n';
                return;
            }
        }
        cout << "Impossible\n";
        return;
    }
    void allzero() {
        auto get = [&](int x) {
            if (x < n) return x * (x + 1) / 2;
            else return (2 * x - n + 2) * (n - 1) / 2;
        };
        if (k < get(n) || s == "0") {
            cout << "Impossible\n";
            return;
        }
        string ans = "";
        for (int j = 0; ; ++j) {
            string t = s;
            int uk = k - get(n + j), l = n-1;
            if (uk < 0) break;
            while (uk) {
                while (get(l) > uk) --l;
                uk -= get(l);
                t += '1'; t += string(l, '0');
            }
            if (ans == "" || t.size() < ans.size()) ans = t;
            s += '0';
        }
        cout << ans << '\n';
    }
    void allone() {

    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    cin >> c >> t;
    while(t--) {
        cin >> n >> k;
        cin >> s;
        if (s.find('1') == -1) imc::allzero();
        // else if (s.cind('0') == -1) imc::allone();
        else imc::brute();
    }
    return 0;
}