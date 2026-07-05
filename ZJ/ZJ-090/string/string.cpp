#include <bits/stdc++.h>
using namespace std;
template<typename T>
void _db(T x) { cerr << " {" << x << "}"; }
template<typename T, typename ...args>
void _db(T x, args ...tmp) { _db(x), _db(tmp...); }
#define de(...) cerr << "(" << __LINE__ << ") " << #__VA_ARGS__ << " =", _db(__VA_ARGS__), cerr << endl
#define endl '\n'
const int N = 3005;
typedef long long ll;

int n, k;
string s;

namespace sub1
{
    void solve()
    {
        for (int len = n; len <= 15; len++)
        {
            for (int S = 0; S < (1 << len); S++)
            {
                string t;
                for (int i = 0; i < len; i++)
                {
                    t += '0' + !!(S & (1 << i));
                }
                int cnt = 0;
                for (int i = 0; i <= len - n; i++)
                {
                    if (t.substr(i, n) == s)
                    {
                        goto Nxt;
                    }
                }
                continue;
                Nxt:;
                for (int i = 0; i < len; i++)
                {
                    for (int j = 1; j <= len - i; j++)
                    {
                        cnt += t.substr(i, j) < s;
                    }
                }
                if (cnt == k)
                {
                    cout << t << endl;
                    return;
                }
            }
        }
        cout << "Impossible" << endl;
    }
}

namespace sub2
{
    string f[N];
    void solve()
    {
        for (int j = k; j >= 0; j--)
            f[j] = "";
        for (int i = 1; i <= n; i++)
        {
            int sum = (i + 1) * i / 2 - (i == n);
            if (sum > k)
                break;
            string t = "1";
            for (int j = 1; j <= i; j++)
                t += "0";
            for (int j = 0; j <= k - sum; j++)
            {
                if (f[j + sum].size() == 0 || f[j + sum].size() > f[j].size() + i + 1)
                {
                    f[j + sum] = f[j] + t;
                }
            }
        }
        string res;
        int now = (n + 1) * n / 2 - 1;
        for (int i = 1; i <= 10000; i++)
        {
            if (now > k)
                break;
            if (res.size() == 0 || f[k - now].size() + s.size() < res.size())
                res = s + f[k - now];
            now += n - 1;
            s += "0";
        }
        if (res.size() == 0)
            cout << "Impossible\n";
        else
            cout << res << endl;
    }
}

void Main()
{
    cin >> n >> k >> s;
    if (n <= 15)
        return sub1::solve();
    return sub2::solve();
}

signed main()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int TID = 0, TaskCnt = 1;
    cin >> TID >> TaskCnt;
    while (TaskCnt--)
        Main();
    return 0;
}