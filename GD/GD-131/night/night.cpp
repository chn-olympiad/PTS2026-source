#include <bits/stdc++.h>
#define int long long
#define pii pair <int, int>
#define pb emplace_back
using namespace std;
const int N = 250 + 5;
int n, m, a[N], b[N], flag = 0;
vector <int> ans;
deque <int> que;
void dfs(){
    if (flag) return;
    if (n == m){
        vector <int> tmp;
        while (!que.empty()) tmp.pb(que.front()), que.pop_front();
        for (auto it : tmp) que.push_back(it);//, cout << it << ' ';
        // cout << endl;
        // cout << "K" << endl;
        for (int i = 1; i <= n; i ++) if (tmp[i - 1] != b[i]) return;
        flag = 1;
        return ;
    }
    n --;

    int f1 = que.front(); que.pop_front();
    int f2 = que.front(); que.pop_front();
    que.push_back(f1 ^ f2);
    if (!flag) ans.pb(1);
    dfs();
    que.pop_back();
    que.push_front(f2), que.push_front(f1);
    if (!flag) ans.pop_back();

    f1 = que.back(); que.pop_back();
    f2 = que.back(); que.pop_back();
    que.push_front(f1 ^ f2);
    if (!flag) ans.pb(2);
    dfs();
    que.pop_front();
    que.push_back(f2), que.push_back(f1);
    if (!flag) ans.pop_back();

    n ++;
}
void solve1(){
    que.clear();
    for (int i = 1; i <= n; i ++) que.push_back(a[i]);
    dfs();
}
signed main(){
    cin.tie(0)->sync_with_stdio(0);
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int c, _;
    cin >> c >> _;
    while (_ --){
        cin >> n >> m;
        flag = 0, ans.clear();
        for (int i = 1; i <= n; i ++) cin >> a[i];
        for (int i = 1; i <= m; i ++) cin >> b[i];
        if (m == 1){
            int sum = 0;
            for (int i = 1; i <= n; i ++) sum ^= a[i];
            if (sum == b[1]){
                cout << "Yes\n";
                for (int i = 1; i <= n - 1; i ++) cout << 1 << ' ';
                cout << '\n';
            }else{
                cout << "No\n";
            }
            continue;
        }
        if (n <= 16){
            solve1();
            if (flag){
                cout << "Yes\n";
                for (auto it : ans) cout << it << ' ';
                cout << '\n';
            }else
                cout << "No\n";
            continue;
        }
    }
    return 0;
}