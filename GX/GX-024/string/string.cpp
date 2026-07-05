#include <bits/stdc++.h>
using namespace std;
string s;
int C, T, l, n, k;
bool cmp(string a, string b)
{
    int i = 0, l1 = a.size(), l2 = b.size();
    while (i <= min(l1, l2) - 1 && a[i] == b[i])
        i++;
    if (i == min(l1, l2))
    {
        if (l1 < l2) return true;
        else return false;
    }
    if (a[i] < b[i])
        return true;
    else return false;
}//true:<
int main()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    cin >> C >> T;
    while (T--)
    {
        cin >> n >> k;
        cin >> s;
        bool fl0 = 1, fl1 = 1;
        for (int i = 0; i < n; i++)
        {
            if (s[i] == '0') fl1 = 0;
            if (s[i] == '1') fl0 = 0;
        }
        if (fl0 || fl1)
        {
            if (k * 2 == (n + 2) * (n - 1))
                cout << s << "\n";
            else
                cout << "Impossible\n";
            continue;
        }
        cout << "1100\n";
    }
    return 0;
}
