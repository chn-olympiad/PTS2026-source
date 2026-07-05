#include<bits/stdc++.h>
using namespace std;
int n, m;
const int inf = INT_MAX;
const int MAXN = 300;
int a[MAXN], b[MAXN];
int main()
{
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int c, T;
    cin >> c >> T;
    while (T--)
    {
        cin >> n >> m;
        for(int i = 1; i <= n; ++i) cin >> a[i];
        for(int i = 1; i <= m; ++i) cin >> b[i];
        int len = n - m;
        int ans = inf;
        for(int S = 0; S < (1 << len); ++S)
        {
            deque<int> q(a + 1, a + n + 1);
            for(int i = 0; i < len; ++i)
            {
                if (S & (1 << i))
                {
                    q.push_back(q[1] ^ q[2]);
                    q.pop_front();
                    q.pop_front();
                }
                else 
                {
                    int x = q.back();
                    q.pop_back();
                    x ^= q.back();
                    q.pop_back();
                    q.push_front(x);
                }
            }
            bool flg = true;
            for(int i = 1; i <= m; ++i)
            {
                if (q[i] != b[i]) flg = false;
            }
            if (flg) ans = S;
        }
        if (ans == inf)
        {
            cout << "No\n";
        }
        else
        {
            for(int i = 0; i < len; ++i) cout << (ans & (1 << i)) + 1 << ' ';
            cout << '\n';
        }
    }
    return 0;
}