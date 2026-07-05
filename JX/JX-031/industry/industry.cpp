#include<bits/stdc++.h>
using namespace std;
#define rep(i, l, r) for(int i = (l); i <= (r); i ++)
#define per(i, r, l) for(int i = (r); i >= (l); i --)
const int N = 2010;
int n, m, a[N], c, f[N][N];
vector<int> G[N];
string s[N];
vector<string> v;
void dfs(int x, int fa){
    if(G[x].size() == 1 && fa != 0){
        s[x] = "10";
        return;
    }
    vector<string> ss;
    for(auto i : G[x]){
        if(i == fa)continue;
        dfs(i, x);
        ss.push_back(s[i]);
    }
    sort(ss.begin(), ss.end(), greater<string>());
    s[x] = "1";
    for(auto i : ss)s[x] += i;
    s[x] += '0';
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    cin >> c >> n;
    rep(i, 2, n){
        int u, v;
        cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    if(c != 1){
        rep(i, 1, n){
            v.clear();
            rep(i, 1, n)s[i] = "";
            dfs(i, 0);
            rep(i, 1, n)v.push_back(s[i]);
            sort(v.begin(), v.end());
            rep(j, 1, n)f[i][j] = n - (upper_bound(v.begin(), v.end(), s[j]) - v.begin()) + 1;
        }
        cin >> m;
        while(m --){
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            cout << (f[s][t] <= r) << '\n';
        }
    }else{
        int rt = 0;
        rep(i, 1, n){
            if(G[i].size() == n - 1){
                rt = i;
                break;
            }
        }
        cin >> m;
        while(m --){
            int s, t, ox, oy, r, a1 = 0, a2 = 0, a3 = 0;
            cin >> s >> t >> ox >> oy >> r;
            if(ox && oy){
                if(s == t)a1 = 1;
                else{
                    if(s == rt || t == rt)a1 = 2, a2 = 2;
                    else a1 = 3, a2 = 4, a3 = 2;
                }
            }else if(!ox && !oy){
                if(s == t)a1 = 1;
                else{
                    if(s == rt || t == rt)a2 = 1;
                    else a3 = 1;
                }
            }else{
                if(s == t)a1 = 1;
                else{
                    if(s == rt || t == rt)a1 = 1, a2 = 1;
                    else a1 = 1, a2 = 1, a3 = 1;
                }
            }
            if(r == 1)cout << a1 << '\n';
            else if(r == 2)cout << a1 + a2 << '\n';
            else cout << a1 + a2 + a3 << '\n';
        }
    }
    return 0;
}