#include <bits/stdc++.h>

using namespace std;

typedef unsigned long long ull;

const int N = 100;
const int base = 139999;

int c, t, n, m, a[N * 2], b[N], tot, top, stk[N];
unordered_map<int, int> mp;
unordered_map<ull, bool> vis[N];
ull tar;
bool found;

ull hashing(int* begin, int* end) {
    ull hs = 0;
    for (; begin != end; begin++) {
        int x = *begin;
        if (!mp[x]) {
            mp[x] = ++tot;
        }
        hs = hs * base + mp[x];
    }
    return hs;
}

void dfs(int l, int r) {
    if (found) {
        return ;
    }
    ull hs = hashing(a + l, a + r + 1);
    if (r - l + 1 == m && hs == tar) {
        cout << "Yes\n";
        for (int i = 1; i <= top; i++) {
            cout << stk[i] << ' ';
        }
        cout << '\n';
        found = true;
        return ;
    }

    int len = r - l + 1;
    if (len <= m || vis[len][hs]) {
        return ;
    }
    vis[len][hs] = true;

    // int A = accumulate(a + l, a + r + 1, 0, bit_or<int>());
    // int B = accumulate(b + 1, b + m + 1, 0, bit_or<int>());
    // if ((A & B) != B) {
    //     return ;
    // }

    stk[++top] = 1;
    int tmp = a[r + 1];
    a[r + 1] = a[l] ^ a[l + 1];
    dfs(l + 2, r + 1);
    a[r + 1] = tmp;

    stk[top] = 2;
    tmp = a[l - 1];
    a[l - 1] = a[r] ^ a[r - 1];
    dfs(l - 1, r - 2);
    a[l - 1] = tmp;
    top--;
}

int main() {
    freopen("night1.in", "r", stdin);
    // freopen("night.out", "w", stdout);
    
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    
    cin >> c >> t;
    while (t--) {
        cin >> n >> m;
        if (m == 1) {
            for (int i = 1; i <= n; i++) {
                cin >> a[i];
            }
            for (int i = 1; i <= m; i++) {
                cin >> b[i];
            }

            if (accumulate(a + 1, a + n + 1, 0, bit_xor<int>()) == m) {
                cout << "Yes\n";
                for (int i = 1; i <= n - m; i++) {
                    cout << 1 << ' ';
                }
                cout << '\n';
            } else {
                cout << "No\n";
            }
        }

        for (int i = 1; i <= n; i++) {
            cin >> a[30 + i];
        }
        for (int i = 1; i <= m; i++) {
            cin >> b[i];
        }

        mp.clear();
        for (int i = 1; i <= n; i++) {
            vis[i].clear();
        }
        top = 0;
        found = false;
        tar = hashing(b + 1, b + m + 1);
        dfs(31, 30 + n);

        if (!found) {
            cout << "No\n";
        }
    }
    return 0;
}