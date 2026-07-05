#include <bits/stdc++.h>

using namespace std;

int c, n, q, k;
int getcnt;

string s;

string scut(string t, int l, int r)
{
    int i;
    string ans;
    for (i = l; i <= r; i++)
    {
        ans += t[i];
    }
    return ans;
}

bool check(string t)
{
    int l, r, cnt = 0, len = t.size();
    for (l = 0; l < len; l++)
    {
        for (r = l; r < len; r++)
        {
            if (scut(t, l, r) < s)
            {
                cnt++;
                if (cnt > k) return 0;
            }
        }
    }
    getcnt = cnt;

    return cnt == k;
}

void nxt(string& t)
{
    int len = t.length(), i;
    for (i = len - 1; i >= 0; i--)
    {
        if (t[i] == '0')
        {
            t[i] = '1';
            break;
        }
        else t[i] = '0';
    }
}

int sall(string t)
{
    bool f0 = 1, f1 = 1;
    for (auto c : t)
    {
        if (c == '0') f1 = 0;
        else f0 = 0;
        if (f1 || f0) continue;
        return -1;
    }
    if (f1) return 1;
    if (f0) return 0;
    return -1;
}

int main()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);

    int i, j, l, r, len;
    cin >> c >> q;

    while (q--)
    {
        bool ok = 0;
        cin >> n >> k;
        cin >> s;
        if (s == "0")
        {
            cout << "Impossible\n";
            continue;
        }
        if (check(s))
        {
            cout << s << '\n';
            continue;
        }
        int sa = sall(s);
        if (sa == 0)
        {
            if (k < (n * n + n - 2) / 2)
            {
                cout << "Impossible\n";
                continue;
            }
        }
        if (sa == 1)
        {
            if (k < (n * n + 3 * n - 4) / 2)
            {
                cout << "Impossible\n";
                continue;
            }
        }
        for (len = 1; len + n <= 15; len++)
        {
            string st;
            for (i = 0; i < len; i++) st += '0';
            for (i = 0; i < (1 << len); i++)
            {
                for (j = 0; j <= len; j++)
                {
                    string lt = scut(st, 0, j - 1);
                    string rt = scut(st, j, len - 1);
                    string t = lt + s + rt;
                    check(t);
                    if (check(t))
                    {
                        ok = 1;
                        cout << t << '\n';
                        break;
                    }
                }
                if (ok) break;
                nxt(st);
            }
            if (ok) break;
        }
        if (!ok) cout << "Impossible\n";
    }

    return 0;
}
