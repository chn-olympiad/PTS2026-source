#include <bits/stdc++.h>
using namespace std;
#define il inline
const int N = 255;
int ID, T, n, m, s, a[N], b[N], o[N], ok;
void dfs(int c, deque <int> q)
{
    if ((int)q.size() == m)
    {
        for (int i = 1; i <= m; i++) 
            if (q.front() != b[i]) return;
            else q.pop_front();
        ok = 1; return;
    }
    if (ok) return;
    deque <int> q2 = q;
    int u = q2.front(); q2.pop_front(); int v = q2.front(); q2.pop_front(); q2.push_back(u ^ v);
    o[c] = 1; dfs(c + 1, q2);
    if (ok) return;
    q2 = q;
    u = q2.back(); q2.pop_back(); v = q2.back(); q2.pop_back(); q2.push_front(u ^ v);
    o[c] = 2; dfs(c + 1, q2);
}
deque <int> q; vector <int> oper;
int main()
{
    freopen("night.in", "r", stdin); freopen("night.out", "w", stdout);
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    cin >> ID >> T;
    while (T--)
    {
        cin >> n >> m; q.clear(); oper.clear(); s = 0;
        for (int i = 1; i <= n; i++) cin >> a[i], q.push_back(a[i]), s ^= a[i];
        for (int i = 1; i <= m; i++) cin >> b[i], s ^= b[i];
        if (s) cout << "No\n";
        else if (n <= 16)
        {
            ok = 0; dfs(1, q); 
            if (ok)
            {
                cout << "Yes\n";
                if (n == m) cout << "\n";
                for (int i = 1; i <= n - m; i++) cout << o[i] << " \n"[i==n-m];
            }
            else cout << "No\n";
        }
        else if (7 <= ID && ID <= 11)
        {
            if ((n - m) % 3) {cout << "No\n"; continue;}
            if (m == 3)
            {
                cout << "Yes\n";
                for (int i = 1; i <= n - m; i++) cout << (i % 3 ? 2 : 1) << " \n"[i==n-m];
                continue;
            }
            bool ok = 1;
            for (int i = m, j = n; i >= 4; i--)
            {
                if (i == j)
                {
                    for (int k = 4; k <= j; k++) if (a[k] != b[k]) {ok = 0; break;}
                    break;
                }
                if (i == 4)
                {
                    oper.push_back(2); oper.push_back(2); j -= 4;
                    while (j > 3) oper.push_back(1), oper.push_back(2), oper.push_back(2), j -= 3;
                    break;
                }
                int v = a[j] ^ a[j-1] ^ a[j-2] ^ a[j-3];
                j -= 4; oper.push_back(2); oper.push_back(2);
                while (j >= i && v != b[i]) 
                    v ^= a[j] ^ a[j-1] ^ a[j-2], j -= 3, oper.push_back(1), oper.push_back(2), oper.push_back(2);
                if (j < i) {ok = 0; break;}
            }
            if (!ok) cout << "No\n";
            else
            {
                cout << "Yes\n";
                while ((int)oper.size() < n - m) oper.push_back(1);
                for (int i = 1; i <= n - m; i++) cout << oper[i-1] << " \n"[i==n-m];
            }
        }
        else 
        {
            cout << "Yes\n";
            if (n == m) cout << "\n";
            for (int i = 1; i <= n - m; i++) cout << 2 << " \n"[i==n-m];
        }
    }
    return 0;
}