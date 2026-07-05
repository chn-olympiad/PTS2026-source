#include<bits/stdc++.h>
using namespace std;
const int N = 205;

namespace {
int c, T;
int n, k;
bool s[N], tmp[N], ans[N];
string str;

bool get_ans(int x, int y, int z) {
    if(x > y + n) {
        int tot = 0;
        for(int i = 1; i <= y + n; ++i) {
            for(int j = 1; j <= n && i + j - 1 <= y + n; ++j) {
                if(tmp[i + j - 1] == s[j] && j < n) {
                    ++tot;
                    continue;
                }
                if(tmp[i + j - 1] < s[j]) tot += y + n - (i + j - 1) + 1;
                break;
            }
        }
        if(tot == k) {
            for(int i = 1; i <= y + n; ++i) ans[i] = tmp[i];
            return 1;
        }
        return 0;
    }
    if(x <= z || x > z + n) {
        tmp[x] = 0;
        if(get_ans(x + 1, y, z)) return 1;
        tmp[x] = 1;
        if(get_ans(x + 1, y, z)) return 1;
    }
    else {
        tmp[x] = s[x - z];
        if(get_ans(x + 1, y, z)) return 1;
    }
    return 0;
}

void sol() {
    cin >> n >> k;
    cin >> str;
    for(int i = 1; i <= n; ++i) s[i] = str[i - 1] - 48;
    bool flag = 0;
    for(int i = 0; i <= 19; ++i) {
        for(int j = 0; j <= i; ++j) {
            if(get_ans(1, i, j)) {
                for(int k = 1; k <= i + n; ++k) cout << ans[k];
                cout << '\n';
                flag = 1;
                break;
            }
        }
        if(flag) break;
    }
    if(!flag) cout << "Impossible\n";
}

void MAIN() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    cin >> c >> T;
    while(T--) sol();
}
}

int main() {
    MAIN();
    return 0;
}