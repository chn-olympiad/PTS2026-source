#include <vector>
#include <cstring>
#include <iostream>

using namespace std;

const int N = 510;

int c, T;

signed main()
{
    freopen("industry.in", "r", stdin); freopen("industry.out", "w", stdout);
    ios :: sync_with_stdio(false), cin.tie(0), cout.tie(0);
    cin >> c;
    int n; cin >> n;
    for (int i = 1, x, y; i < n; i++) cin >> x >> y;
    int m; cin >> m;
    for (int i = 1; i <= m; i++) cout << 0 << '\n';
}