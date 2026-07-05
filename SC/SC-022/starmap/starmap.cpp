#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;

int sid;

void init(int c, int t){
    sid = c;
}

namespace solve1{
    const int N = 5e2 + 3;
    bool bian[N][N];
    int stk[N], ps;
    void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v){
        ps = 0;
        memset(bian, 0, sizeof bian);
        for(int i = 0; i < m; i++)
            bian[u[i]][v[i]] = 1;
        int U = (1 << n) - 1;
        for(int i = 1; i <= p; i++){
            int mx = 0, id = 0;
            for(int S = 0; S <= U; S++){
                if(__builtin_popcount(S) != k)continue;
                int cnt = 0;
                for(int u = 1; u <= n; u++)
                    if(((S >> (u - 1)) & 1))
                    for(int v = u + 1; v <= n; v++)
                        if(((S >> (v - 1))) & 1){
                            if(bian[u][v])cnt--;
                            else cnt++;
                        }
                // cerr<<S<<' '<<cnt<<endl;
                if(cnt >= mx){
                    mx = cnt, id = S;
                }
            }
            if(id){
                stk[++ps] = id;
                for(int u = 1; u <= n; u++)
                    if(((id >> (u - 1)) & 1))
                    for(int v = u + 1; v <= n; v++)
                        if(((id >> (v - 1))) & 1)bian[u][v] ^= 1;
            }
            else break;
        }
        int cnt = 0;
        for(int i = 1; i <= n; i++)
            for(int j = i + 1; j <= n; j++)
                cnt += bian[i][j];
        report(cnt);
        for(int i = 1; i <= ps; i++){
            vector<int> S;
            for(int u = 1; u <= n; u++)
                if(((stk[i] >> (u - 1))) & 1)S.push_back(u);
            // cerr<<stk[i]<<endl;
            invert(S);
        }
    }
}

namespace solve567{
    const int N = 5e2 + 3;
    bool bian[N][N];

    struct Op{
        int v1, v2, v3;
    };vector<Op> ans;

    void addbian(int u, int v, int w){
        bian[u][v] ^= 1, bian[u][w] ^= 1, bian[v][w] ^= 1;
        ans.push_back({u, v, w});
    }

    void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v){
        ans.clear();
        memset(bian, 0, sizeof bian);
        for(int i = 0; i < m; i++)
            bian[u[i]][v[i]] = 1;
        for(int i = 2; i < n; i++)
            for(int j = 1; j < i; j++)
                if(!bian[j][i])addbian(j, i, n);
        vector<int> tmp;
        for(int i = 1; i < n; i++)
            if(!bian[i][n])tmp.push_back(i);
        int siz = tmp.size();
        for(int i = 0; i + 1 < siz; i += 2)
            addbian(tmp[i], tmp[i + 1], n);
        int cnt = 0;
        for(int i = 1; i <= n; i++)
            for(int j = i + 1; j <= n; j++)
                cnt += bian[i][j];
        report(cnt);
        for(auto &[u, v, w]: ans)
            invert({u, v, w});
    }
}



void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v){
    if(sid >= 5 && sid <= 7)return solve567::starmap(n, m, k, p, u, v);
    return solve1::starmap(n, m, k, p, u, v);
}