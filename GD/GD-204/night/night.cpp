#include <bits/stdc++.h>
using namespace std;

int ID, T;
int n, m;
long long a[255], b[255];
bool flag = false;
deque<int> tmp;
vector<bool> opt;

void dfs(int t)
{
    if (flag)
        return ;
    if (t > n - m)
    {
        for (int i = 1; i <= m; i++)
        {
            int k = tmp.front();
            tmp.pop_front();
            if (b[i] != k)
                return ;
        }
        flag = true;
        return ;
    }
    int x, y, z;
    opt.push_back(1);
    x = tmp.front();
    tmp.pop_front();
    y = tmp.front();
    tmp.pop_front();
    tmp.push_back(x ^ y);
    dfs(t + 1);

    opt.pop_back();
    tmp.push_front(y);
    tmp.push_front(x);
    tmp.pop_back();

    opt.push_back(2);
    x = tmp.back();
    tmp.pop_back();
    y = tmp.back();
    tmp.pop_back();
    tmp.push_front(x ^ y);
    dfs(t + 1);
}

int main()
{
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);

    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    
    cin >> ID >> T;
    while (T--)
    {
        flag = false;
        tmp.clear();
        opt.clear();
        cin >> n >> m;
        for (int i = 1; i <= n; i++)
            cin >> a[i], tmp.push_back(a[i]);
        for (int i = 1; i <= m; i++)
            cin >> b[i];
        if (n == m)
        {
            bool flag = true;
            for (int i = 1; flag and i <= n; i++)
                flag = flag and (a[i] == b[i]);
            if (flag)
                cout << "Yes\n\n";
            else
                cout << "No\n";
            continue;
        }
        else if (n < m)
        {
            cout << "No\n";
            continue;
        }
        // dfs(1);
        if (!flag)
            cout << "No\n";
        else
        {
            cout << "Yes\n";
            for (auto i : opt)
                cout << i << " ";
            cout << "\n";
        }
    }
}