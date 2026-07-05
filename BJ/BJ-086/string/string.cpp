#include <bits/stdc++.h>
using namespace std;
#define int long long

int c, T, n, k, lim, t[20], flag;
string s;

int comp(int l, int r)
{
    for(int i = 0; i < min((int)s.size(), r - l + 1); i++)
        if(s[i] - '0' != t[i + l])
            return (s[i] - '0' < t[i + l] ? 0 : 2);
    return (s.size() > r - l + 1 ? 2 : s.size() == r - l + 1);
}

void dfs(int x)
{
    if(x > lim)
    {
        int cnt1 = 0, cnt2 = 0;
        for(int l = 1; l <= lim; l++)
            for(int r = l; r <= lim; r++)
            {
                int k = comp(l, r);
                if(k == 1)
                    cnt1++;
                if(k == 2)
                    cnt2++;
            }
        if(cnt2 == k && cnt1 > 0)
        {
            for(int i = 1; i <= lim; i++)
                cout << t[i];
            cout << '\n';
            flag = 1;
        }
        return ;
    }
    t[x] = 0;
    dfs(x + 1);
    if(flag)
        return ;
    t[x] = 1;
    dfs(x + 1);
}

void insert()
{
    flag = 0;
    cin >> n >> k >> s;
}

void work()
{
    insert();
    for(lim = n; lim <= 17; lim++)
        dfs(1);
    if(!flag)
        cout << "Impossible\n";
}

signed main()
{
    freopen("string.out", "w", stdout);
    freopen("string.in", "r", stdin);
    ios::sync_with_stdio(0);
    cout.tie(0);
    cin.tie(0);
    cin >> c >> T;
    while(T--)
        work();
}

//旗开得胜，马到成功