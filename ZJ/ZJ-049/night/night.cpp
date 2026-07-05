#include <bits/stdc++.h>
using namespace std;
int c;
int n, m;
int a[255], b[255];
namespace S1 {
    int opt[20], tp;
    bool dfs(int l, int r){
        if (r - l + 1 == m){
            if (equal(a + l, a + r + 1, b + 1)){
                cout << "Yes" << "\n";
                for (int i = 1; i <= tp; ++i)cout << opt[i] << " ";
                cout << "\n";
                return 1;
            }
            return 0;
        }
        int bk = a[r + 1];
        a[r + 1] = a[l] ^ a[l + 1];
        opt[++tp] = 1;
        if (dfs(l + 2, r + 1))return 1;
        a[r + 1] = bk;
        bk = a[l - 1];
        assert(l - 1 >= 0);
        a[l - 1] = a[r - 1] ^ a[r];
        opt[tp] = 2;
        if (dfs(l - 1, r - 2))return 1;
        a[l - 1] = bk;
        --tp;
        return 0;
    }
    void sol1(){
        if (accumulate(a + 1, a + n + 1, 0, bit_xor<>{}) != accumulate(b + 1, b + m + 1, 0, bit_xor<>{})){
            cout << "No" << "\n";
            return;
        }
        tp = 0;
        copy(a + 1, a + n + 1, a + n + 1);
        if (!dfs(n + 1, n + n)){
            cout << "No" << "\n";
        }
    }
}
namespace S2 {
    void sol2(){
        if (accumulate(a + 1, a + n + 1, 0, bit_xor<>{}) != accumulate(b + 1, b + m + 1, 0, bit_xor<>{})){
            cout << "No" << "\n";
            return;
        } else {
            cout << "Yes" << "\n";
            for (int c = n - m; c; --c)cout << 1 << " ";
            cout << "\n";
        }
    }
}
void work(){
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)cin >> a[i];
    for (int i = 1; i <= m; ++i)cin >> b[i];
    if (1 <= c && c <= 2)return S1::sol1(); // 1-2   8pts
    if (c == 3)return S2::sol2();  // 3   4pts
}
int main(){
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    // freopen("night2.in", "r", stdin);
    // freopen(".out", "w", stdout);
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int t;
    cin >> c >> t;
    while (t--)work();
    return 0;
} // g++ night.cpp -o night -std=gnu++14 -O2 -static