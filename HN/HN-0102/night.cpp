#include<bits/stdc++.h>
#define int long long
using namespace std;
int c, q, n, m, flg, a[255], b[255], p[255], t[755];
struct node{
    int x, y;
    bool operator < (const node &w) const{
        return x > w.x;
    }
};
struct nude{
    int p, q, r;
};
void dfs(int step){
    if(flg){
        return;
    }
    if(step > n - m){
        int l = n + 1, r = 2 * n;
        for(int i = l; i <= r; i++){
            t[i] = a[i - n];
        }
        for(int i = 1; i <= n - m; i++){
            if(p[i] == 1){
                t[++r] = t[l] ^ t[l + 1], l += 2;
            }
            else{
                t[--l] = t[r] ^ t[r - 1], r -= 2;
            }
        }
        for(int i = l, j = 1; i <= r; i++, j++){
            if(t[i] != b[j]){
                return;
            }
        }
        flg = 1;
        cout << "Yes\n";
        for(int i = 1; i <= n - m; i++){
            cout << p[i] << " ";
        }
        cout << "\n";
        return;
    }
    p[step] = 1;
    dfs(step + 1);
    p[step] = 2;
    dfs(step + 1);
}
void work(){
    cin >> n >> m;
    for(int i = 1; i <= n; i++){
        cin >> a[i];
    }
    for(int i = 1; i <= m; i++){
        cin >> b[i];
    }
    if(n <= 16){
        flg = 0;
        dfs(1);
        if(!flg){
            cout << "No\n";
        }
        return;
    }
    if(m == 1){
        for(int i = 2; i <= n; i++){
            a[1] ^= a[i];
        }
        if(a[1] == b[1]){
            cout << "Yes\n";
            for(int i = 1; i < n; i++){
                cout << 1 << " ";
            }
            cout << "\n";
        }
        else{
            cout << "No\n";
        }
        return;
    }
    if(m == 2){
        queue<node> qu;
        map<node, nude> mp;
        mp[{1, 0}] = {0, 0, 1}, mp[{0, 1}] = {0, 0, 2};
        qu.push({1, 0}), qu.push({1, 0});
        while(!qu.empty()){
            int x = qu.front().x, y = qu.front().y;
            qu.pop();
            if(x - 1 >= 0 && y + 2 <= n && x + y + 1 <= n && mp.count({x - 1, y + 2}) == 0){
                mp[{x - 1, y + 2}] = {x, y, mp[{x, y}].r};
                qu.push({x - 1, y + 2});
            }
            if(y - 1 >= 0 && x + 2 <= n && x + y + 1 <= n && mp.count({x + 2, y - 1}) == 0){
                mp[{x + 2, y - 1}] = {x, y, mp[{x, y}].r};
                qu.push({x + 2, y - 1});
            }
        }
        for(int i = 1; i <= n; i++){
            int sum = 0;
            for(int j = i; j <= n; j++){
                sum ^= a[j];
                if(mp.count({i - 1, n - j}) && sum == b[3 - mp[{i - 1, n - j}].r]){
                    cout << "Yes\n";
                    int x = i - 1, y = n - j;
                    for(int i = 1; i <= n - m; i++){
                        int p = mp[{x, y}].p, q = mp[{x, y}].q;
                        if(p == x - 2){
                            cout << 1 << " ";
                        }
                        else{
                            cout << 2 << " ";
                        }
                    }
                    cout << "\n";
                    return;
                }
            }
        }
        cout << "No\n";
        return;
    }
}
signed main(){
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    cin >> c >> q;
    while(q--){
        work();
    }
    return 0;
}
