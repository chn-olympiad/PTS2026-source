#include <bits/stdc++.h>

using namespace std;

const int N = 300;

int c, t, n, m, isr;
int a[N], b[N], C[N], ans[N];

void dfs (int x) {
    if (isr)
        return ;
    if (x == n - m + 1) {
        deque<int> q;
        for (int i = 1; i <= n; i++)
            q.push_back(a[i]);
        for (int i = 1; i < x; i++)
            if (C[i] == 1) {
                int tmp = q.front();
                q.pop_front();
                q.push_back(tmp ^ q.front());
                q.pop_front();
            }
            else {
                int tmp = q.back();
                q.pop_back();
                q.push_front(tmp ^ q.back());
                q.pop_back();
            }
        for (int i = 1; i <= m; i++) {
            if (q.front() != b[i])
                return ;
            q.pop_front();
        }
        isr = 1;
        for (int i = 1; i <= n - m; i++)
            ans[i] = C[i];
        return ;
    }
    C[x] = 1;
    dfs(x + 1);
    C[x] = 2;
    dfs(x + 1);
}

int main (void) {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    freopen ("night.in", "r", stdin);
    freopen ("night.out", "w", stdout);
    cin >> c >> t;
    while (t--) {
        cin >> n >> m;
        for (int i = 1; i <= n; i++)
            cin >> a[i];
        for (int i = 1; i <= m; i++)
            cin >> b[i];
        if (c == 3) {
            int sum = 0;
            for (int i = 1; i <= n; i++)
                sum ^= a[i];
            if (sum == b[1]) {
                cout << "Yes\n";
                for (int i = 1; i <= n - m; i++)
                    cout << "1 ";
                cout << '\n';
            }
            else
                cout << "No\n";
            continue;
        }
        isr = 0;
        dfs(1);
        if (isr) {
            cout << "Yes\n";
            for (int i = 1; i <= n - m; i++)
                cout << ans[i] << ' ';
            cout << '\n';
        }
        else
            cout << "No\n";
    }
    return 0;
}
//g++ ./night.cpp -o ./a