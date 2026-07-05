#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 200 + 5, K = 15 + 5;

string str;
int c, T, n, k, ans, way[K];

void clear()
{
    ans = 0;
}

bool check(int len)
{
    int cnt = 0;
    bool flag = false;
    for (int st = 1; st + n - 1 <= len; st++)
    {
        bool flg = true;
        int ed = st + n - 1;
        for (int i = st; i <= ed; i++)
            if (way[i] != str[i - st] - '0')
            {
                flg = false;
                break;
            }
        if (flg)    
        {
            flag = true;
            break;
        }
    }
    if (!flag)  
    {
        if (len == 2 && way[1] == 1 && way[2] == 0) cout << "???" << endl;
        return false;
    }
    for (int st = 1; st <= len; st++)
        for (int ed = st; ed <= len; ed++)
        {
            int flg = 0;
            for (int i = st; i <= ed; i++)
            {
                if (way[i] < str[i - st] - '0')    
                {
                    flg = 1;
                    break;
                }
                if (way[i] > str[i - st] - '0')    
                {
                    flg = -1;
                    break;
                }
            }
            if (flg == 1)    cnt++;
            else if (flg == 0 && ed - st + 1 < n)   cnt++;
            if (cnt > k)    return false;
        }
    return cnt == k;
}

void dfs (int step)
{
    if (ans)   return;
    if (step > n)
    {
        if (check(step - 1))    
        {
            ans = step - 1;
            return;
        } 
        if (step > 15)  return;
    }
    way[step] = 0;
    dfs (step + 1);
    if (ans)   return;
    way[step] = 1;
    dfs (step + 1);
}

void solve2()
{
    for (int m = n; m <= 2000; m++)
    {
        int sum = 0;
        for (int pos = 1; pos <= m; pos++)
        {
            if (pos + (n - 1) - 1 <= m)
            {
                int now = n - 1;
                sum += now;
            }
            else
            {
                int lft = m - pos + 1;
                int now = lft;
                sum += now;
            }
        }
        if (sum == k)
        {
            ans = m;
            break;
        }
        if (sum > k)    break;
    }
    if (ans == 0)   cout << "Impossible\n";
    else
    {
        for (int i = 1; i <= ans; i++)
            cout << 0;
        cout << "\n";
    }
}

void solve1()
{
    dfs(1);
    if (ans)  
    {
        for (int i = 1; i <= ans; i++)
            cout << way[i];
        cout << "\n";
    }
    else    cout << "Impossible\n";
}

void solve()
{
    clear();
    cin >> n >> k >> str;
    if (c <= 3)    solve1();
    else if (c <= 6)    solve2();
}

signed main()
{
    freopen ("string.in", "r", stdin);
    freopen ("string.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    cin >> c >> T;
    while (T--) solve();
    return 0;
}