#include <bits/stdc++.h>
using namespace std;

int n, m, a[17], b[17];

bool check(int x){
    deque<int> q;
    for (int i = 1; i <= n; i++)
        q.push_back(a[i]);
    for (int i = 0; i < n - m; i++){
        if (x & (1 << i)){
            int x1 = q.front();
            q.pop_front();
            int x2 = q.front();
            q.pop_front();
            q.push_back(x1 ^ x2);
        }
        else {
            int x1 = q.back();
            q.pop_back();
            int x2 = q.back();
            q.pop_back();
            q.push_front(x1 ^ x2);
        }
    }
    for (int i = 1; i <= m; i++){
        if (q.front() != b[i])
            return false;
        q.pop_front();
    }
    return true;
}

void solve(){
    cin >> n >> m;
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    for (int i = 1; i <= m; i++)
        cin >> b[i];
    int ans = -1;
    for (int i = 0; i < (1 << (n - m)); i++)
        if (check(i)){
            ans = i;
            break;
        }
    if (n == m){
        bool flag = true;
        for (int i = 1; i <= n; i++)
            if (a[i] != b[i]){
                flag =  false;
                break;
            }
        cout << (flag ? "Yes\n" : "No") << endl;
    }
    else {
        cout << (ans != -1 ? "Yes" : "No") << endl;
        if (ans != -1){
            for (int i = 0; i < n - m; i++){
                if (ans & (1 << i))
                    cout << 1 << " ";
                else
                    cout << 2 << " ";
            }
            cout << endl;
        }
    }
}

void solve2(){
    cin >> n >> m;
    int x = 0;
    for (int i = 1; i <= n; i++)
        cin >> a[i], x ^= a[i];
    for (int i = 1; i <= m; i++)
        cin >> b[i];
    if (x != b[1])
        cout << "No" << endl;
    else {
        cout << "Yes" << endl;
        for (int i = 1; i <= n - m; i++)
            cout << 1 << " ";
        cout << endl;
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int c, t;
    cin >> c >> t;
    if (c == 3){
        while (t--)
            solve2();
        return 0;
    }
    while (t--)
        solve();
    return 0;
}
