#include <bits/stdc++.h>

using namespace std;

const int N = 1005;

int n, m, c, t, F, Left, Right;
int a[N], b[N];
vector<int> op;

void dfs(int cnt)
{
    if(cnt == n - m)
    {
        int j = Left, f = 1;
        for(int i = 1;i <= m;++ i)
        {
            if(b[i] != a[++ j])
            {
                f = 0;
                break;
            }
        }
        if(f)
        {
            cout << "Yes\n";
            for(int i = 0;i < op.size();++ i)
            {
                cout << op[i] << ' ';
            }
            cout << '\n';
            F = 1;
            return;
        }
        return;
    }
    if(F) return;
    op.push_back(1);
    int c1 = a[Left + 1];
    int c2 = a[Left + 2];
    a[Left + 1] = 0;
    a[Left + 2] = 0;
    a[Right] = c1 ^ c2;
    Left += 2;
    Right += 1;
    dfs(cnt + 1);
    Left -= 2;
    Right -= 1;
    a[Right] = 0;
    a[Left + 1] = c1;
    a[Left + 2] = c2;
    op.pop_back();
    if(F) return;
    op.push_back(2);
    int c3 = a[Right - 1];
    int c4 = a[Right - 2];
    a[Left] = c3 ^ c4;
    a[Right - 1] = 0;
    a[Right - 2] = 0;
    Right -= 2;
    Left -= 1;
    dfs(cnt + 1);
    Left += 1;
    Right += 2;
    a[Right - 1] = c3;
    a[Right - 2] = c4;
    a[Left] = 0;
    op.pop_back();
}

int main()
{
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);

    cin >> c >> t;

    while(t --)
    {
        cin >> n >> m;
        for(int i = 1;i <= n;++ i)
        {
            cin >> a[250 + i];
        }
        for(int i = 1;i <= m;++ i)
        {
            cin >> b[i];
        }
        F = 0;
        Left = 250;
        Right = 251 + n;
        dfs(0);
        if(!F) cout << "No\n";
    }

    return 0;
}
