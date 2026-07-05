#include<bits/stdc++.h>
#define int unsigned long long
using namespace std;
int c, ttt;
const int N = 255;
int a[N], b[N];
int t[N];
int tmp[1000];
int n, m;
bool ok;
void dfs(int dep) {
    if(ok)
        return ;
    if(dep == n - m + 1) {
        for(int i = 1; i <= n; i++) {
            tmp[i + 300] = a[i];
        }
        int lft = 301, rgt = n + 300;
        for(int i = 1; i <= n - m; i++) {
            if(t[i] == 1)
                tmp[++rgt] = (tmp[lft++] ^ tmp[lft++]);
            if(t[i] == 2)
                tmp[--lft] = (tmp[rgt--] ^ tmp[rgt--]);
        }
        bool flag = 0;
        for(int i = lft; i <= rgt; i++) {
            if(tmp[i] != b[i - lft + 1])
                flag = 1;
        }
        if(flag == 0){
            ok = 1;
            cout << "Yes\n";
            for(int i = 1; i <= n - m; i++)
                cout << t[i] << ' ';
            cout << '\n';
        }
        return ;
    }
    t[dep] = 1;
    dfs(dep + 1);
    t[dep] = 2;
    dfs(dep + 1);
}
signed main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> c >> ttt;
    while(ttt--) {
        cin >> n >> m;
        for(int i = 1; i <= n; i++)
            cin >> a[i];
        for(int i = 1; i <= m; i++)
            cin >> b[i];
        if(n == m) {
            bool f = 1;
            for(int i = 1; i <= n; i++)
                if(a[i] != b[i]) {
                    f = 0; break;
                }
            if(f)
                cout << "Yes\n\n";
            else 
                cout << "No\n"; 
        } else {
            dfs(1);
            if(ok == 0)
                cout << "No\n";
            ok = 0;
        }
    }          
    return 0;
}
