#include <bits/stdc++.h>
using namespace std;
template<typename T>
void _db(T x) { cerr << " {" << x << "}"; }
template<typename T, typename ...args>
void _db(T x, args ...tmp) { _db(x), _db(tmp...); }
#define de(...) cerr << "(" << __LINE__ << ") " << #__VA_ARGS__ << " =", _db(__VA_ARGS__), cerr << endl
#define endl '\n'
const int N = 255;
typedef long long ll;

int n, m, a[N], b[N];
namespace sub1
{
    int v[N];
    void solve()
    {
        int t = n - m;
        for (int S = 0; S < (1 << t); S++)
        {
            int l = n + 1, r = n + n;
            for (int i = 1; i <= n; i++)
                v[i + n] = a[i];
            for (int i = 0; i < t; i++)
            {
                if (S & (1 << i))
                {
                    v[r + 1] = v[l] ^ v[l + 1];
                    l += 2; ++r;
                }
                else
                {
                    v[l - 1] = v[r] ^ v[r - 1];
                    r -= 2; --l;
                }
            }
            for (int i = 1; i <= m; i++)
            {
                if (v[i + l - 1] != b[i])
                {
                    goto Break;
                }
            }
            cout << "Yes\n";
            for (int i = 0; i < t; i++)
            {
                if (S & (1 << i))
                    cout << "1 ";
                else
                    cout << "2 ";
            }
            cout << endl;
            return;
        Break:;
        }
        cout << "No\n";
        return;
    }
}

namespace sub2
{
    void solve()
    {
        int sum = 0;
        for (int i = 1; i <= n; i++)
            sum ^= a[i];
        if (sum == b[1])
        {
            cout << "Yes\n";
            for (int i = 1; i < n; i++)
                cout << "2 ";
            cout << endl;
        }
        else
            cout << "No\n";
    }
}

namespace sub3
{
    void solve()
    {
    }
}

void Main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    for (int i = 1; i <= m; i++)
        cin >> b[i];
    if (n <= 16)
        return sub1::solve();
    if (m == 1)
        return sub2::solve();
    if (m == 2)
        return sub3::solve();
}

signed main()
{
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int TID = 0, TaskCnt = 1;
    cin >> TID >> TaskCnt;
    while (TaskCnt--)
        Main();
    return 0;
}