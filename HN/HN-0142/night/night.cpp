#include <bits/stdc++.h>

using namespace std;

const int kMaxN = 255;

int c, T, n, m, a[kMaxN], b[kMaxN], plan[kMaxN], ansplan[kMaxN];
deque<int> dq;
bool flag;

void Dfs(int step) {
    if (flag) return;
    if (step > n - m) {
        deque<int> tmp = dq;
        for (int i = 0; i <= n - m; i++) {
            if (tmp.front() != b[i]) return;
            tmp.pop_front();
        }
        flag = 1;
        for (int i = 1; i <= n - m; i++) {
            ansplan[i] = plan[i];
        }
        return;
    }
    int x = dq.front();
    dq.pop_front();
    int y = dq.front();
    dq.pop_front();
    dq.push_back(x ^ y);
    plan[step] = 1;
    Dfs(step + 1);
    dq.pop_back();
    dq.push_front(y);
    dq.push_front(x);
    
    x = dq.back();
    dq.pop_back();
    y = dq.back();
    dq.pop_back();
    dq.push_front(x ^ y);
    plan[step] = 2;
    Dfs(step + 1);
    dq.pop_front();
    dq.push_back(y);
    dq.push_back(x);
}

int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    // freopen("//home//noilinux//day1//night//night1.in", "r", stdin);
    ios::sync_with_stdio(0), cin.tie(0);
    for (cin >> c >> T; T; T--, dq.clear(), flag = 0) {
        cin >> n >> m;
        int sum = 0;
        for (int i = 1; i <= n; i++) {
            cin >> a[i], sum ^= a[i];
            dq.push_back(a[i]);
        }
        for (int i = 1; i <= m; i++) {
            cin >> b[i];
        }
        if (m == 1) {
            if (sum == b[1]) {
                cout << "Yes\n";
                for (int i = 1; i <= n - m; i++) {
                    cout << "1 ";
                }
                cout << '\n';
            } else {
                cout << "No\n";
            }
        } else {
            Dfs(1);
            if (flag) {
                cout << "Yes\n";
                for (int i = 1; i <= n - m; i++) {
                    cout << ansplan[i] << ' ';
                }
                cout << '\n';
            } else {
                cout << "No\n";
            }
        }
    }
	return 0;
}

// ulimit -s 102400 && g++ -std=c++14 -O2 -static -o night night.cpp && time ./night