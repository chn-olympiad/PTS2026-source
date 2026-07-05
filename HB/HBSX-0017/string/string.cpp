#include <iostream>
#include <vector>
#define ll long long
#define mod 998244353
using namespace std;

int C, T;
string s;
int n, k;

bool check(int len)
{
    for (int i = 0; i < (1<<len); i++)
    {
        string ts = s;
        string t = "";
        for (int j = 0; j < len; j++) t += '0' + ((i>>j)&1);
        bool _ = 0;
        for (int j = 0; j+n-1 < len; j++) if (t.substr(j, n) == s) _ = 1;
        if (!_) continue;
        int cnt = 0;
        for (int j = 0; j < len; j++)
        {
            for (int k = j; k < len; k++)
            {
                string ss = t.substr(j, k-j+1);
                while (ss.size() < ts.size()) ss = ss + (char)47;
                while (ss.size() > ts.size()) ts = ts + (char)47;
                cnt += (ss < ts);
            }
        }
        // cout << t << " " << cnt << '\n';
        if (cnt == k) { cout << t << '\n'; return 1; }
    }
    return 0;
}

int main()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    cin >> C >> T;
    while (T--)
    {
        cin >> n >> k;
        cin >> s;
        bool _ = 0;
        for (int i = n; i <= 15; i++) if (check(i)) { _ = 1; break; }
        if (!_) puts("Impossible");   
    }
    // for (auto i : s) cout << "(" << i << ")";
    return 0;
}
//g++ string.cpp -Wall -O2 -std=c++14 -o string ; time ./string
/*
0 1
4 17 
1100
*/