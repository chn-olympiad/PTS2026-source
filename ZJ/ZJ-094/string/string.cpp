#include <bits/stdc++.h>
using namespace std;
int t, n, k;
string s;
int main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    cin.tie(nullptr)->sync_with_stdio(false);
    cin >> t >> t;
    while (t--) {
        cin >> n >> k;
        cin >> s;
        bool flag = true;
        for (int bit = 1; bit < 16; ++bit) {
            for (int i = 0; i < 1 << bit; ++i) {
                string str = bitset<32>(i).to_string().substr(32 - bit);
                if (str.find(s) == string::npos) continue;
                int cnt = 0;
                for (int ind = 0; ind < bit; ++ind) {
                    string tmp = "";
                    for (int j = ind; j < bit; ++j) {
                        tmp.push_back(str[j]);
                        if (tmp < s) ++cnt;
                        else break;
                    }
                }
                if (cnt == k) {
                    cout << str << '\n';
                    flag = false;
                    break;
                }
            }
            if (!flag) break;
        }
        if (flag) cout << "Impossible\n";
    }
    return 0;
}
