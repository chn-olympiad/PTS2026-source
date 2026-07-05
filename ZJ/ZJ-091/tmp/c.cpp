#include <bits/stdc++.h>

using namespace std;

typedef long long ll;
const int maxn = 255; 
int n, m, a[maxn], b[maxn], s1[maxn], s2[maxn]; 
inline int sum1(int l, int r) { return s1[r] ^ s1[l - 1]; }
inline int sum2(int l, int r) { return s2[r] ^ s2[l - 1]; }

namespace Case1 // m = 1
{
    inline void _print(bool x)
    {
        if (x) { cout << "No\n"; return; }
        cout << "Yes\n"; 
        for (int i = 1; i <= n - m; ++i) cout << "1 "; cout << "\n";  
    }
    inline void solve() { _print(s1[n] ^ s2[m]); }
}

namespace Case2 // m = 2
{
    inline void _printFalse() { cout << "No\n"; return; }
    inline bool _try1() 
    {
        for (int i = 1; i <= n; ++i) for (int j = i; j <= n; ++j) if (sum1(i, j) == b[1])
        { cout << "Yes\n"; for (int i = 1; i <= n - m; ++i) cout << "1 "; cout << "\n"; }
    }
    inline bool _try2() 
    {
        for (int i = 1; i <= n; ++i) for (int j = i; j <= n; ++j) if (sum1(i, j) == b[2]) 
        { cout << "Yes\n"; for (int i = 1; i <= n - m; ++i) cout << "1 "; cout << "\n"; }
    }
    inline void solve() 
    {   
        if (s1[n] ^ s2[m]) { _printFalse(); return; } 
        _try1() || _try2() || (_printFalse(), 0);
    }
}

inline void work(int C)
{
    cin >> n >> m; 
    for (int i = 1; i <= n; ++i) { cin >> a[i]; s1[i] = s1[i - 1] ^ a[i]; } 
    for (int i = 1; i <= m; ++i) { cin >> b[i]; s2[i] = s2[i - 1] ^ b[i]; } 
    if (C == 3) { Case1::solve(); }
    else if (C >= 4 && C <= 6) { Case2::solve(); }
}

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0); 
    freopen("night.in", "r", stdin); 
    freopen("night.out", "w", stdout); 
    int _c, _t; cin >> _c >> _t; 
    while (_t--) { work(_c); }
    return 0;
}
/*
1121121
*/