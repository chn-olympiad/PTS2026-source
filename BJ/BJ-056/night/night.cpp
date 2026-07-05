#include <bits/stdc++.h>
using namespace std;

int n, m;
int a[255], b[255];

namespace Solve1
{
    int pa[255], pb[255], to[255];

    void work()
    {
        cin >> n >> m;
        for (int i = 1; i <= n; i++) cin >> a[i], pa[i] = pa[i - 1] ^ a[i];
        for (int i = 1; i <= m; i++) cin >> b[i], pb[i] = pb[i - 1] ^ b[i];
        if ((n - m) % 3 || pa[n] != pb[m]) return cout << "No\n", void();
        for (int i = 3; i <= n; i++)
        {
            if (pa[i] != pb[i]) break;

            int k = i + 1; bool Fl = 1;
            for (int j = i + 1; j <= m; j++)
            {
                int len = 0;
                while (k <= n)
                {
                    len++;
                    if (j != k && (j - k) % 3 == 0 && pa[k] == pb[j])
                    {
                        to[j] = len;
                        break;
                    }
                    k++;
                }
                if (k > n) { Fl = 0; break; }
                k++;
            }
            if (!Fl) continue;

            cout << "Yes\n";
            for (int j = 1; j <= (n - k + 1) / 3; j++) cout << "2 1 2 ";
            for (int j = m; j > i; j--)
            {
                while (to[j] > 4) to[j] -= 3, cout << "2 2 1 ";
                cout << "2 2 ";
            }
            for (int j = i + 1; j <= m; j++) cout << "1 "; cout << "\n";
            return;
        }
        cout << "No\n";
    }

    void Solve()
    {
        int T; cin >> T;
        while (T--) work();
    }
}

namespace Solve0
{
    int p[20];

    bool dfs(int ind)
    {
        if (n - ind + 1 < m) return false;
        if (n - ind + 1 == m)
        {
            bool tl = 1;
            for (int i = 1; i <= m; i++) tl &= (a[i] == b[i]);
            if (tl)
            {
                cout << "Yes\n";
                for (int i = 1; i < ind; i++) cout << p[i] << " "; cout << "\n";
                return true;
            }
            return false;
        }

        p[ind] = 1;
        int x = a[1] ^ a[2], t = a[1];
        for (int i = 3; i <= n - ind + 1; i++) a[i - 2] = a[i]; a[n - ind] = x;
        if (dfs(ind + 1)) return true;

        for (int i = n - ind + 1; i >= 3; i--) a[i] = a[i - 2]; a[1] = t, a[2] = x ^ t;
        p[ind] = 2, x = a[n - ind] ^ a[n - ind + 1], t = a[n - ind];
        for (int i = n - ind; i > 1; i--) a[i] = a[i - 1]; a[1] = x;
        if (dfs(ind + 1)) return true;

        for (int i = 2; i <= n - ind; i++) a[i - 1] = a[i]; a[n - ind] = t, a[n - ind + 1] = x ^ t;
        return false;
    }

    void work()
    {
        cin >> n >> m;
        for (int i = 1; i <= n; i++) cin >> a[i];
        for (int i = 1; i <= m; i++) cin >> b[i];
        if (!dfs(1)) cout << "No\n";
    }

    void Solve()
    {
        int T; cin >> T;
        while (T--) work();
    }
}

namespace SolveE
{
    void work()
    {
        cin >> n >> m; int sum = 0;
        for (int i = 1; i <= n; i++) cin >> a[i], sum ^= a[i];
        for (int i = 1; i <= m; i++) cin >> b[i];
        if (sum != b[1]) { cout << "No\n"; }
        else
        {
            cout << "Yes\n";
            for (int i = 1; i < n; i++) cout << "1 "; cout << "\n";
        }
    }

    void Solve()
    {
        int T; cin >> T;
        while (T--) work();
    }
}

// namespace Solve2
// {
//     void work()
//     {
//         cin >> n >> m; int tot = 0;
//         for (int i = 1; i <= n; i++) cin >> a[i], tot ^= a[i];
//         for (int i = 1; i <= m; i++) cin >> b[i];
//         if (tot != (b[1] ^ b[2])) return cout << "No\n", void();

//         for (int i = 1; i <= n; i++)
//         {
//             int sum = 0;
//             for (int j = i; j <= n; j++)
//             {
//                 sum ^= a[j];
//                 if (sum != b[1] && sum != b[2]) continue;
//                 if (i == 2 && j == n - 1) continue;
//                 if ((j - i + 1) % 3 == 0 || (n - (j - i + 1)) % 3 == 0) continue;

//                 int len1, len2;
//                 if (sum == b[1])
//                 {
//                     len1 = j - i + 1, len2 = n - len1;
//                     if ((len1) % 3 == 1) ^ (len2 % 3 == 1))
//                     {
//                         if ()
//                         int cnt = n - j;
//                         while (cnt >= 2) cout << "2 ", cnt -= 2, len2--;
//                         if (cnt == 1) cout << "1 "
//                     }
//                     else
//                     {

//                     }
//                 }
//                 if (sum == b[2])
//                 {

//                 }
//             }
//         }
//         cout << "No\n";
//     }

//     void Solve()
//     {
//         int T; cin >> T;
//         while (T--) work();
//     }
// }

int main()
{
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios::sync_with_stdio(false), cin.tie(0);

    int cid; cin >> cid;
    if (cid >= 1 && cid <= 2) return Solve0::Solve(), 0;
    if (cid == 3) return SolveE::Solve(), 0;
    // if (cid >= 4 && cid <= 6) return Solve2::Solve(), 0;
    if (cid >= 7 && cid <= 11) return Solve1::Solve(), 0;
    return 0;
}