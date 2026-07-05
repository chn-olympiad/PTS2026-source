#include <bits/stdc++.h>

using namespace std;

string str, sym, ans, d;
int c, t, n, k, f;

int check(string stri)
{
    string sub = "";
    int cnt = 0, leni = stri.size();
    for(int len = 1;len <= leni;++ len)
    {
        for(int j = 0;j < leni - len + 1;++ j)
        {
            sub = stri.substr(j, len);
            if(sym > sub)
            {
                cnt ++;
            }
        }
    }
    return cnt;
}

void dfs(string stri, int sumi)
{
    if(f) return;
    int temp = check(stri);
    if(temp == k)
    {
        f = 1;
        ans = stri;
        return;
    }
    if(temp > k)
    {
        return;
    }
    if(temp == sumi)
    {
        return;
    }
    if(stri.size() >= 15)
    {
        return;
    }
    dfs("0" + stri, temp);
    dfs("1" + stri, temp);
    dfs(stri + "0", temp);
    dfs(stri + "1", temp);
}

int main()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);

    cin >> c >> t;

    while(t --)
    {
        cin >> n >> k >> str;

        sym = str;

        f = 0;
        ans = "";

        dfs(str, -1);

        if(ans == "") cout << "Impossible\n";
        else cout << ans << '\n';
    }

    return 0;
}
