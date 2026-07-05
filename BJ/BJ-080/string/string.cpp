#include <bits/stdc++.h>
using namespace std;
const int maxn = 210;
const int maxk = 3e3 + 10;
int n, k, pw[20], a[maxk], dp[maxk];
string s, c[maxk], zr[maxk];
int get(string l)
{
    int res = 0;
    for (int i = 0; i < l.size(); i++)
    {
        string t = "";
        for (int j = i; j >= 0; j--)
        {
            t = l[j] + t;
            if (t < s) res++;
        }
    }
    return res;
}
int main ()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int C, T;
    cin >> C >> T;
    pw[0] = 1;
    for (int i = 1; i <= 15; i++) pw[i] = pw[i - 1] * 2;
    for (int i = 1; i <= 2000; i++)
    {
         for (int j = 1; j <= i; j++) zr[i] += '0';
    }
    while (T--)
    {
        cin >> n >> k >> s;
        int t = get(s);
        if (t > k || s == "0" && k > 0)
        {
            cout << "Impossible" << endl;
            continue;
        }
        else if (t == k)
        {
            cout << s << endl;
            continue;
        }
        if (C <= 3)
        {
            string ans;
            for (int i = 0; i <= 15 - n; i++)
            {
                for (int j = 0; j <= 15 - n - i; j++)
                {
                    for (int p = 0; p < (1 << i); p++)
                    {
                        for (int q = 0; q < (1 << j); q++)
                        {
                            if (i == 0 && j == 0) continue;
                            if (ans.size() != 0 && i + j + n >= ans.size()) break;
                            string t = s;
                            for (int l = 1; l <= i; l++) t = char(((p & pw[l - 1]) != 0) + '0') + t;
                            for (int l = 1; l <= j; l++) t += ((q & pw[j - l]) != 0) + '0';
                            if (get(t) == k)
                            {
                                ans = t;
                                break;
                            }
                            else if (get(t) > k) break;
                        }
                    }
                }
            }
            if (ans.size() == 0) cout << "Impossible" << endl;
            else cout << ans << endl;
        }
        else if (C <= 6)
        {
            for (int i = 1; i <= k; i++) a[i] = (2 * i - min(n - 1, i) + 1) * min(n - 1, i) / 2;
            for (int i = 0; i <= k; i++)
            {
                dp[i] = 0x3f3f3f3f;
                c[i] = "";
            }
            for (int i = n; i <= k; i++)
            {
                if (a[i] > k) break;
                dp[a[i]] = i;
                c[a[i]] = zr[i];
            }
            for (int i = k; i >= 1; i--)
            {
                for (int j = a[i] + a[n]; j <= k; j++)
                {
                    if (dp[j] > dp[j - a[i]] + 1 + i)
                    {
                        dp[j] = dp[j - a[i]] + 1 + i;
                        c[j] = c[j - a[i]] + '1';
                        c[j] += zr[i];
                    }
                }
            }
            if (dp[k] == 0x3f3f3f3f) cout << "Impossible" << endl;
            else cout << c[k] << endl;
        }
    }
    return 0;
}
