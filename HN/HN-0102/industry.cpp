#include<bits/stdc++.h>
using namespace std;
int c, n, m, x, y, s, t, r, ox, oy, fa[100005];
vector<int> X, Y, v[100005], a[100005];
void dfs(int cur, int f){
    fa[cur] = f;
    for(auto i : v[cur]){
        if(i != f){
            dfs(i, cur);
        }
    }
}
void bfs(int cur, int f){
    if(v[cur].size() == 1 && v[cur][0] == f){
        a[cur].push_back(0);
    }
    for(auto i : v[cur]){
        if(i != f){
            bfs(i, cur);
            if(a[i].size() == 1 && a[i][0] == 0){
                a[cur].push_back(1);
            }
            else{
                for(auto j : a[i]){
                    a[cur].push_back(j), a[cur].push_back(j + 1);
                }
            }
        }
    }
}
bool cmp(int x, int y){
    return x > y;
}
bool chkmax(vector<int> x, vector<int> y){
    int p = x.size(), q = y.size();
    for(int i = 0, j = 0; i < x.size() && j < y.size(); i++, j++){
        if(x[i] != y[j]){
            p = x[i], q = y[j];
            break;
        }
    }
    return p > q;
}
vector<int> ch(int s, int t){
    vector<int> ans;
    for(int i = 0; i <= n; i++){
        fa[i] = 0;
    }
    dfs(s, 0);
    while(t){
        ans.push_back(t), t = fa[t];
    }
    return ans;
}
signed main(){
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    cin >> c >> n;
    for(int i = 1; i < n; i++){
        cin >> x >> y;
        v[x].push_back(y), v[y].push_back(x);
    }
    cin >> m;
    while(m--){
        cin >> s >> t >> ox >> oy >> r;
        X.clear(), Y.clear();
        if(!ox){
            X.push_back(s);
        }
        else{
            X = ch(s, t);
        }
        if(!oy){
            Y.push_back(t);
        }
        else{
            Y = ch(s, t);
        }
        int cnt = 0;
        for(auto x : X){
            for(int y = 1; y <= n; y++){
                a[y].clear();
            }
            bfs(x, 0);
            for(int y = 1; y <= n; y++){
                sort(a[y].begin(), a[y].end(), cmp);
            }
            for(auto y : Y){
                int pos = 1;
                for(int i = 1; i <= n; i++){
                    pos += chkmax(a[i], a[y]);
                }
                cnt += (pos <= r);
            }
        }
        cout << cnt << "\n";
    }
    return 0;
}
