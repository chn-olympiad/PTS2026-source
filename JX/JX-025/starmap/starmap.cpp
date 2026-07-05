#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;

const int N = 505;
struct node{
    int a,b,c;
};
int G[N][N];
set<int> points;
vector<vector<int>> op;

vector<int> ans_op;
int ans;

void check(int n, int &m){
    int cnt = 0;
    for(int u:points){
        for(int v:points){
            if(u <= v) break;
            cnt += G[u][v];
        }
    }

    int res = ((n*(n-1)/2)-2*cnt);
    if(res > ans){
        ans_op.clear();
        ans = res;
        for(int u:points) ans_op.push_back(u);
    }
}

void dfs(int p, int k, int n, int &m){
    // cout << p << '\n';
    if(points.size() >= k){
        check(k,m);
        return;
    }
    if(p > n) return;

    dfs(p+1, k, n, m);
    points.insert(p);
    dfs(p+1, k, n, m);
    points.erase(p);
}

void bl(int n, int k, int p, int &m){
    op.clear();
    points.clear();
    while(p){ 
        ans = 0;
        ans_op.clear();
        // cout << m << '\n';
        dfs(1, k, n, m);
        if(ans){
            m += ans;
            for(int u:ans_op){
                for(int v:ans_op){
                    if(u == v) continue;
                    G[u][v] ^= 1;
                }
            }
            op.push_back(ans_op);

            p--;
            points.clear();
        }else break;
    }
    // cout << m << '\n';
    report(m);
    for(auto t:op) invert(t);
}

void init(int c, int t){

}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v){
    memset(G, 0, sizeof(G));
    for(int i = 0; i < m; i++){ 
        G[u[i]][v[i]] = 1;
        G[v[i]][u[i]] = 1;
    }

    if(k == 3){
        vector<node> opt;
        for(int a = 1; a <= n && p; a++){
            for(int b = a+1; b <= n && p; b++){
                if(G[a][b]) continue;
                for(int c = b+1; c <= n && p; c++){
                    if(G[a][b]) break;
                    if(G[b][c] || G[a][c]) continue;
                    opt.push_back({a, b, c});
                    m += 3;
                    p--;
                    G[a][b] ^= 1;
                    G[a][c] ^= 1;
                    G[b][c] ^= 1;
                }
            }
        }

        int flag = 1;
        while(flag && p){
            flag = 0;
            for(int a = 1; a <= n && p; a++){
                for(int b = a+1; b <= n && p; b++){
                    for(int c = b+1; c <= n && p; c++){
                        if(G[a][b]+G[a][c]+G[b][c] == 1){
                            flag = 1;
                            opt.push_back({a,b,c});
                            m++;
                            p--;
                            G[a][b] ^= 1;
                            G[a][c] ^= 1;
                            G[b][c] ^= 1;
                        }
                    }
                }
            }
        }

        // cout << m << '\n';
        report(m);
        for(auto [a,b,c]:opt){
            // printf("%d %d %d\n", a,b,c);
            invert(vector<int>{a, b, c});
        }
    }

    if(n <= 18){
        bl(n, k, p, m);
    }
}