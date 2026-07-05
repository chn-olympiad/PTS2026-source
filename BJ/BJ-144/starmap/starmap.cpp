#include "starmap.h"
#include<iostream>
#include<vector>
#include<queue>
using namespace std;
const int N = 505;

int ccc,deg[N];
bool vis[N][N];
vector<vector<int> > ans;
priority_queue<int> g[N];

void init(int c,int ttt)
{
    ccc = c; return ;
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v)
{
    for(int i=1;i<=n;i++) while(!g[i].empty()) g[i].pop();
    for(int i=1;i<=n;i++) deg[i] = 0;
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++)
            if(i != j) vis[i][j] = 1;
    for(int i=0;i<m;i++)
        vis[u[i]][v[i]] = vis[v[i]][u[i]] = 0;
    for(int i=1;i<=n;i++)
        for(int j=i+1;j<=n;j++)
            if(vis[i][j])
                g[i].push(j), g[j].push(i), deg[i]++, deg[j]++;
    // for(int i=1;i<=n;i++) cout << deg[i] << " "; cout << '\n';
    // int sss = 0; for(int i=1;i<=n;i++) sss += deg[i]; cout << sss / 2 << '\n';
    // return ;
    ans.clear();
    // int cnt = 0;
    while(true)
    {
        // cout << "---" << '\n';
        // cnt++; if(cnt >= 100) break;
        // for(int i=1;i<=n;i++) cout << deg[i] << " "; cout << '\n';
        // int sss = 0; for(int i=1;i<=n;i++) sss += deg[i]; cout << sss / 2 << '\n';
        bool flag = 1;
        for(int i=1;i<=n;i++) if(deg[i] >= 2) {flag = 0; break;}
        if(flag) break;
        for(int i=1;i<=n;i++)
        {
            // cout << i << '\n';
            while(deg[i] >= 2)
            {
                int u = g[i].top(); g[i].pop();
                while(!vis[i][u])
                {
                    // cout << u << " ";
                    // if(g[i].empty()) {cout << "??" << '\n'; exit(1);}
                    u = g[i].top(); g[i].pop();
                }
                int v = g[i].top(); g[i].pop();
                while(!vis[i][v] || u == v)
                {
                    // cout << v << " ";
                    // if(g[i].empty()) {cout << "!!" << '\n'; exit(1);}
                    v = g[i].top(); g[i].pop();
                }
                if(vis[u][v])
                {
                    // if(deg[u] <= 1 || deg[v] <= 1)
                        // cout << i << " " << u << " " << v << " " << deg[i] << " " << deg[u] << " " << deg[v] << " " << vis[u][v] << " " << vis[v][u] << " " << vis[i][u] << " " << vis[u][i] << " " << vis[i][v] << " " << vis[v][i] << '\n';
                    vis[i][u] = vis[i][v] = vis[u][i] = vis[v][i] = 0;
                    vis[u][v] = vis[v][u] = 0;
                    deg[i] -= 2; deg[u] -= 2; deg[v] -= 2;
                }
                else
                {
                    vis[i][u] = vis[i][v] = vis[u][i] = vis[v][i] = 0;
                    vis[u][v] = vis[v][u] = 1;
                    g[u].push(v); g[v].push(u);
                    deg[i] -= 2;
                }
                vector<int> res; res.push_back(i); res.push_back(u); res.push_back(v);
                ans.push_back(res);
            }
        }
    }
    int sum = 0;
    for(int i=1;i<=n;i++) sum += (n - 1 - deg[i]);
    // for(int i=1;i<=n;i++) cout << deg[i] << " "; cout << '\n';
    // cout << sum / 2 << '\n';
    // for(auto i : ans) cout << i[0] << " " << i[1] << " " << i[2] << '\n';
    report(sum/2);
    if(ans.size() <= p) for(auto i : ans) invert(i);
    return ;
}
