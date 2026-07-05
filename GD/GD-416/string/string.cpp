#include <bits/stdc++.h>
using namespace std;

const int N = 205;

int sub, T;
int n, m; char a[N];

int tot;
string crt;
string str[1 << 20];

bool comp(const string& a, const string& b)
{
    return a.length() < b.length();
}

void dfs(int i, int ed)
{
    if (i == ed)
    {
        bool able;
        for (int i = 0; i + n <= ed; ++i)
        {
            able = true;
            for (int j = 0; j < n; ++j)
                if (crt[i + j] != a[j])
                    able = false;
            if (able)
            {
                str[++tot] = crt;
                return;
            }
        }
        return;
    }
    crt[i] = '0';
    dfs(i + 1, ed);
    crt[i] = '1';
    dfs(i + 1, ed);
}

bool lessthan(const string& a, int offset, char* b)
{
    int lth = min((size_t)n, a.length() - offset);
    for (int i = 0; i < lth; ++i)
        if (a[i + offset] != b[i])
            return a[i + offset] < b[i];
    //return a.length() - offset < n;
    return false;
}

bool check(const string& cur)
{
    int cnt = 0, n = cur.length();
    for (int i = 0; i < n; ++i)
        for (int j = i; j < n; ++j)
            if (lessthan(cur, i, a))
                if (++cnt > m)
                    return false;
    return cnt == m;
}

void solve()
{
    tot = 0;
    scanf("%d%d%s", &n, &m, a);
    for (int i = n; i <= 15; ++i)
    {
        crt.resize(i);
        dfs(0, i);
    }
    int cur;
    sort(str + 1, str + 1 + tot, comp);
    for (int i = 1; i <= tot; ++i)
    {
        if (check(str[i]))
        {
            printf("%s\n", str[i].c_str());
            return;
        }
    }
    printf("Impossible\n");
}

int main()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    scanf("%d%d", &sub, &T);
    while (T--) solve();
    return 0;
}