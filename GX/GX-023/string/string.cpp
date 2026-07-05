
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int c, T, n, k;
int got[520];
string t;

bool solve1(string ss, int limi, int len, int k)
{
    int mi = 0, ma = 0;
    mi = limi - 1;
    ma = limi;
    if(k < mi) return false;
    if(mi == k)
    {
        t += '1';
        return true;
    }
    if(ma == k)
    {
        t += '0';
        return true;
    }
    if(k > ma) return solve1(ss, limi, len + 1, k - ma);
    for(int i = 1; i <= k; ++i)  t += '0';
    return true;
}

bool extra(string ss, int len, int k)
{
    len++;
    k -= len;

}
int main()
{
    for(int i = 2; i <= 200; ++i)
    {
        for(int j = 1; j < i; ++j)
            got[i] += (i - j + 1);
    }
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    cin >> c >> T;
    while(T--)
    {
        bool f1 = true, f0 = true;
        string s;
        t = "";
        cin >> n >> k;
        cin >> s;
        if(n == 1)
        {
            if(k == 1)
            {
                if(s == "1") cout << "10\n";
                if(s == "0") cout << "Impossible\n";
            }
            else if(k == 0)
            {
                if(s == "1") cout << "1\n";
                if(s == "0") cout << "0\n";
            }
            else
            {
                cout << "Impossible\n";
                continue;
            }
        }
        else
        {
            if(k < got[n])
            {
                cout << "Impossible\n";
                continue;
            }
            if(k == got[n])
            {
                cout << s << "\n";
                continue;
            }

            for(int i = 0; i < n; ++i)
            {
                if(s[i] == '1') f0 = false;
                if(s[i] == '0') f1 = false;
            }
            t = s;
            k -= got[n];
            if(f1 == true)
            {
                if(solve1(s, n, n + 1, k)) cout << t << '\n';
                else cout << "Impossible\n";
                continue;
            }
            if(f0 == true)
            {
                //if(solve0())
                cout << "Impossible\n";
                continue;
            }
            //if(extra(s, n, k)) cout << t << '\n';
            else cout << "Impossible\n";
        }
    }
    return 0;
}
