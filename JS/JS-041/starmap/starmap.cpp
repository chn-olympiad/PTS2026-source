#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
bool is3;
void init(int c, int t) {
    if(c >= 5 && c <= 7) is3 = 1;
    return;
}
vector<vector<int> > op;
int n, m, k, p, tot, mp[20][20];
vector<int> seq[100005];
pair<int, vector<int> > calc()
{
    pair<int, vector<int> > res = {-1, vector<int>(1, 0)};
    for(int i = 1; i <= tot; i++)
    {
        int w = 0;
        for(int j = 0; j < seq[i].size(); j++) for(int k = j + 1; k < seq[i].size(); k++)
        {
            //cout << seq[i][j] << ' ' << seq[i][k] << ' ' << mp[seq[i][j]][seq[i][k]] << '\n';
            if(mp[seq[i][j]][seq[i][k]]) w--;
            else w++;
        }
        //cout << i << ' ' << w << '\n';
        res = max(res, {w, seq[i]});
    }
    return res;
}
void mk(vector<int> v)
{
    for(int j = 0; j < v.size(); j++) for(int k = j + 1; k < v.size(); k++) mp[v[j]][v[k]] ^= 1;
}
int deg[505], cnt[1 << 18], dp[1 << 18], st[505];
set<int> S[505];
vector<int> G[505];
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    //cout << n << ' ' << m << endl;
    //report(0);
    //return;
    //cout << is3 << endl;
    if(is3)
    {
        memset(deg, 0, sizeof(deg));
        for(int i = 0; i < m; i++) deg[u[i]]++, deg[v[i]]++;
        for(int i = 1; i <= n; i++) S[i].clear();
        for(int i = 1; i <= n; i++) for(int j = 1; j <= n; j++) if(i != j) S[i].insert(j);
        for(int i = 0; i < m; i++) S[u[i]].erase(v[i]), S[v[i]].erase(u[i]);
        //report(0);
        //return;
        int cnt = n * (n - 1) / 2, w = 0;
        //cout << cnt << endl;
        for(int i = 1; i <= n; i++) if((deg[i] & 1) != ((n - 1) & 1)) w++;//cout << i << ' ' << deg[i] << '\n', cnt--;
        report(cnt - w / 2);
        while(1)
        {
            bool fl = 0;
            for(int i = 1; i <= n; i++) if(S[i].size() >= 2)
            {
                fl = 1;
                int x = *S[i].begin();
                S[i].erase(x);
                int y = *S[i].begin();
                S[i].erase(y);
                invert({i, x, y});
                S[x].erase(i);
                S[y].erase(i);
                if(S[x].find(y) != S[x].end()) S[x].erase(y), S[y].erase(x);
                else S[x].insert(y), S[y].insert(x);
                break;
            }
            if(!fl) break;
        }
        //cout << cnt << endl;
        return;
    }
    if(n > 8)
    {
        int res = n * (n - 1) / 2;
        if(k & 1)
        {
            memset(deg, 0, sizeof(deg));
            for(int i = 0; i < m; i++) deg[u[i]]++, deg[v[i]]++;
            int cnt = n * (n - 1) / 2, w = 0;
            //cout << cnt << endl;
            for(int i = 1; i <= n; i++) if((deg[i] & 1) != ((n - 1) & 1)) w++;//cout << i << ' ' << deg[i] << '\n', cnt--;
            res = min(res, cnt - w / 2);
            /*
            memset(deg, 0, sizeof(deg));
            for(int i = 1; i <= n; i++) st[i] = 1, G[i].clear();
            for(int i = 0; i < m; i++) G[u[i]].push_back(v[i]), G[v[i]].push_back(u[i]), deg[u[i]]++, deg[v[i]]++;
            int cnt = n * (n - 1) / 2, nn = n;
            while(1)
            {
                auto del = [&](int i){
                    st[i] = 0;
                    for(auto t : G[i]) deg[t]--;
                    for(auto t : G[i])
                    cnt--;
                    nn--;
                };
                bool fl = 0;
                for(int i = 1; i <= n; i++) if(st[i] && ((deg[i] & 1) != ((nn - 1) & 1)))
                {
                    fl = 1;
                    del(i);
                    break;
                }
                if(fl == 1) continue;
                if(nn & 1) break;
                int f1 = -1, f2 = -1;
                for(int i = 1; i <= n; i++) if(st[i] && deg[i] % 2 == 1)
                {
                    f1 = i;
                    break;
                }
                for(int i = 1; i <= n; i++) if(st[i] && deg[i] % 2 == 0)
                {
                    f2 = i;
                    break;
                }
                if(~f1 && ~f2) del(f1), del(f2);
                else break;
            }
            res = min(res, cnt);
            //return;
            /*
            memset(deg, 0, sizeof(deg));
            for(int i = 0; i < (1 << n); i++)
            {
                cnt[i] = 0;
                for(int j = 0; j < m; j++)
                {
                    int cc = ((i >> (u[j] - 1)) & 1) + ((i >> (v[j] - 1)) & 1);
                    if(cc) cnt[i]++;
                }
                if((cnt[i] & 1) != ((__builtin_popcount(i) * (n - __builtin_popcount(i))) & 1)) dp[i] = 1;
                else dp[i] = 0;
            }
            dp[0] = 0;
            int ans = 0;
            for(int i = 0; i < (1 << n); i++) for(int S = (i & (i - 1)); S; S = (S - 1) & i)
            {
                dp[i] = max(dp[i], dp[i ^ S] + dp[S]);
                ans = max(ans, dp[i]);
            }
            report(n * (n - 1) / 2 - ans / 2);
            return;*/
        }
        if((k * (k - 1) / 2) % 2 == 0)
        {
            if(((n * (n - 1) / 2) & 1) != (m & 1)) res = min(res, n * (n - 1) / 2 - 1);
            //else report(n * (n - 1) / 2);
            //return;
        }
        report(res);
        return;
    }
    ::n = n, ::m = m, ::k = k, ::p = p;
    tot = 0;
    memset(mp, 0, sizeof(mp));
    for(int i = 0; i < (1 << n); i++) if(__builtin_popcount(i) == k)
    {
        vector<int> v;
        for(int j = 0; j < n; j++) if(i & (1 << j)) v.push_back(j + 1);
        seq[++tot] = v;
    }
    //cout << tot << '\n';
    op.clear();
    for(int i = 0; i < m; i++) mp[min(u[i], v[i])][max(u[i], v[i])] = 1;
    int sum = m;
    while(1)
    {
        pair<int, vector<int> > res = calc();
        //cout << res.first << ' ' << res.second.size() << endl;
        if(res.first <= 0) break;
        op.push_back(res.second);
        sum += res.first;
        mk(res.second);
    }
    report(sum);
    for(auto t : op) invert(t);
}
