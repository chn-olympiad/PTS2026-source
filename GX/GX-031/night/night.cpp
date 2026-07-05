#include <bits/stdc++.h>
using namespace std;
const int N = 250;
int c, t; int n, m;
int a[N + 5], b[N + 5];
int cpya[N + 5];
int actions[N + 5], actl;
int main()
{
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios :: sync_with_stdio(false);
    cin.tie(0);
    cin >> c >> t;
    if (c <= 2)
    {
        ++t; while (--t)
        {
            cin >> n >> m;
            for (int i = 21; i <= n + 20; ++i) { cin >> a[i]; }
            for (int i = 1; i <= m; ++i) { cin >> b[i]; }
            int rest = n - m;
            int flag = 0;
            for (int i = 0; i < (1 << rest); ++i)
            {
                int head = 21, tail = n + 20;
                for (int j = head; j <= tail; ++j) { cpya[j] = a[j]; }
                bitset<16> bits = i;
                for (int j = 0; j < rest; ++j)
                {
                    if (bits[j]) { cpya[--head] = cpya[tail--] ^ cpya[tail--]; }
                    else { cpya[++tail] = cpya[head++] ^ cpya[head++]; }
                }
                int fl = 1;
                for (int j = 1; j <= m; ++j)
                {
                    if (cpya[j + head - 1] != b[j]) { fl = 0; break; }
                }
                if (fl)
                {
                    cout << "Yes\n";
                    for (int j = 0; j < rest; ++j) { cout << bits[j] + 1 << ' '; }
                    cout << '\n'; flag = 1; break;
                }
            }
            if (!flag) { cout << "No\n"; }
        }
    }
    if (c == 3)
    {
        ++t; while (--t)
        {
            cin >> n >> m; int res = 0;
            for (int i = 1; i <= n; ++i) { cin >> a[i]; res ^= a[i]; }
            cin >> b[1];
            if (res == b[1]) { cout << "Yes\n"; for (int i = 1; i < n; ++i) { cout << "2 "; } cout << '\n'; }
            else { cout << "No\n"; }
        }
    }
    if (c >= 7 && c <= 11)
    {
        ++t; while (--t)
        {
            actl = 0;
            cin >> n >> m;
            for (int i = 1; i <= n; ++i) { cin >> a[i]; }
            for (int i = 1; i <= m; ++i) { cin >> b[i]; }
            if ((n - m) % 3 || m == 3 && n != 3) { cout << "No\n"; continue; }
            if (n == 3 && m == 3) { cout << "Yes\n\n"; continue; }
            int ind = m, cur = 0, lst = n;
            for (int i = n; i >= 4; --i)
            {
                //if (ind > m) { ind = -1; break; }
                cur ^= a[i];
                //cout << cur << ' ';
                if (!((lst - i) % 3) && cur == b[ind] && ind > 4 && i < n)
                {
                    //cout << "converted\n";
                    cur = 0; --ind;
                    for (int j = 1; j < (lst - i) / 3; ++j)
                    {
                        actions[actl + 1] = actions[actl + 2] = 2;
                        actions[actl + 3] = 1;
                        actl += 3;
                    }
                    actions[actl + 1] = actions[actl + 2] = 2;
                    actl += 2;
                    lst = i + 1;
                }
            }
            if (ind > 4 || cur != b[4]) { cout << "No\n"; continue; }
            for (int j = 1; j <= (lst - 4) / 3; ++j)
            {
                //cout << "Final\n";
                actions[actl + 1] = actions[actl + 2] = 2;
                actions[actl + 3] = 1;
                actl += 3;
            }
            for (int i = 1; i < m - 3; ++i)
            {
                actions[++actl] = 1;
            }
            cout << "Yes\n";
            for (int i = 1; i <= n - m; ++i)
            {
                cout << actions[i] << ' ';
            }
            cout << '\n';
        }
    }
    cout << endl;
    return 0;
}
