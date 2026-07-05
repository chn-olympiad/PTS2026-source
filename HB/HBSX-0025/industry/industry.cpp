#include<bits/stdc++.h>
using namespace std;
vector<int>g[100001];
#define ans0 cout << "0\n";continue
#define ans1 cout << "1\n";continue
int dep[100001], sondep[100001];
bool vis[100001];
void dfs(int x){
    sondep[x] = 1;
    vis[x] = true;
    for(int i = 0; i < g[x].size(); i++){
        if(!vis[g[x][i]]){
            dep[g[x][i]] = dep[x] + 1;
            dfs(g[x][i]);
            sondep[x] = max(sondep[x], sondep[g[x][i]] + 1);
        }
    }
}
int compare(int x, int y);
bool cmp(int x, int y){return compare(x, y) == 1;}
int compare(int x, int y){
    if(sondep[x] > sondep[y])return 1;
    if(sondep[x] < sondep[y])return -1;
    vector<int>cx, cy;
    for(int i = 0; i < g[x].size(); i++)if(dep[g[x][i]] > dep[x])cx.push_back(g[x][i]);
    for(int i = 0; i < g[y].size(); i++)if(dep[g[y][i]] > dep[y])cy.push_back(g[y][i]);
    sort(cx.begin(), cx.end(), cmp);
    sort(cy.begin(), cy.end(), cmp);
    int t;
    for(int i = 0; i < min(cx.size(), cy.size()); i++){
        t = compare(cx[i], cy[i]);
        if(t != 0)return t;
    }
    if(cx.size() > cy.size())return 1;
    if(cx.size() < cy.size())return -1;
    return 0;
}
int main(){
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    int c, n, m, u, v, ox, oy, r, rk;
    cin >> c >> n;
    for(int i = 1; i < n; i++){
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    for(int i = 1; i <= n; i++)sort(g[u].begin(), g[u].end());
    cin >> m;
    while(m--){
        cin >> u >> v >> ox >> oy >> r;
        if(u == v){ans1;}
        if(r == 2 && lower_bound(g[u].begin(), g[u].end(), v) == g[u].end()){ans0;}
        if(c == 1){
            if(g[u].size() > 1 || g[v].size() > 1){
                if(ox == 0)cout << min(r, 2) - 1 + oy;
                else cout << min(r, 2) * (oy + 1);
            }else{
                if(ox == 0 && oy == 0)cout << max(0, min(r, 3) - 2);
                else if(ox == 1 && oy == 1){
                    if(r == 1)cout << 3;
                    else if(r == 2)cout << 8;
                    else cout << 9;
                }else cout << min(r, 3);
            }
            cout << "\n";
        }
        if(c == 2){
            if(ox == 0 || oy == 0){ans1;}
            //lca shit
        }
        for(int i = 1; i <= n; i++)vis[i] = 0;
        dep[u] = 1;
        dfs(u);
        rk = 1;
        for(int i = 1; i <= n; i++){
            if(compare(v, i) == -1){
                rk++;
                if(rk > r)break;
            }
        }
        if(rk <= r){ans1;}
        ans0;
    }
    return 0;
}
