#include <bits/stdc++.h>
using namespace std;
const int N = 255;
int n, m, a[N], b[N], f;
vector<int> sol;
deque<int> q;
bool check() {
    deque<int> q1 = q;
    for (int i = 1; i <= m; i++) {
        if (q1.front() != b[i]) return 0;
        q1.pop_front();
    }
    return 1;
}
void solve(int k) {
//    cout<<k<<' '<<sol.size()<<endl;
    if (k > n - m) {
        if (check() && !f) {
            cout << "Yes" << endl;
            for (int x : sol) cout << x << ' ';
            cout << endl;
            f = 1;
        }
        return;
    }
    int x1 = q.front(); q.pop_front();
    int x2 = q.front(); q.pop_front();
    q.push_back(x1 ^ x2);
    sol.push_back(1);
    solve(k + 1);
//    if (f == 1) return;
    q.pop_back(); sol.pop_back();
    q.push_front(x2); q.push_front(x1);
    x1 = q.back(); q.pop_back();
    x2 = q.back(); q.pop_back();
    q.push_front(x1 ^ x2);
    sol.push_back(2);
    solve(k + 1);
    q.pop_front(); sol.pop_back();
    q.push_back(x2); q.push_back(x1);
}
int main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int C, T;
    cin >> C >> T;
    while (T--) {
        cin >> n >> m;
        q.clear();
        for (int i = 1; i <= n; i++) {
            cin >> a[i];
            q.push_back(a[i]);
        }
        for (int j = 1; j <= m; j++) cin >> b[j];
        if (C <= 2) {
            f = 0; sol.clear();
            solve(1);
            if (!f) cout << "No" << endl;
        } else if (C == 3) {
            int s = a[1];
            for (int i = 2; i <= n; i++) s ^= a[i];
            if (s == b[1]) {
                cout << "Yes" << endl;
                for (int i = 1; i <= n - 1; i++) cout << 1 <<' ';
                cout << endl;
            } else cout << "No" << endl;
        }
    }
    return 0;
}
//0 5
//2 2
//1 2
//1 2
//3 2
//3 4 2
//6 3
//5 3
//2 3 4 5 6
//6 1 1
//6 1
//1 2 3 4 5 6
//0
//7 2
//3 3 5 6 1 2 8
//11 3
