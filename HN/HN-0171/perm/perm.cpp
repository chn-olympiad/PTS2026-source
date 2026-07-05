#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
void init(int c, int t)
{
    return;
}
std::vector<int> perm(int n)
{
    set<int> k;
    bool vis[n + 5];
    int x = 0, ans[n + 5], quea[n + 5], low[n + 5];
    for(int i = 0; i < n; i++) k.insert(i), ans[i] = low[i] = -1, vis[i] = 0;
    k.erase(0);
    ans[0] = query(1, n - 1), vis[ans[0]] = 1;
    for(int i = 1; i < n; i++) quea[i] = query(0, i);
    for(int lst = 1, now = 0; lst < n; lst++)
    {
        if(now == ans[0]) now++;
        if(quea[lst] > now)
        {
            vis[now] = 1;
            k.erase(lst);
            ans[lst] = now;
            vector<int> er;
            for(auto i : k)
            {
                if(i > lst) break;
                while(vis[x]) x++;
                if(x < quea[lst] && (low[i] == -1 || low[i] != -1 && x > low[i])) er.push_back(i), vis[x] = 1, ans[i] = x++;
                else low[i] = quea[lst];
            }
            for(auto i : er) k.erase(i);
            now = max(now + 1, x);
        }
    }
    x = n - 1;
    for(auto i : k) 
    {
        while(vis[x]) x--;
        ans[i] = x--;
    }
    vector<int> re;
    for(int i = 0; i < n; i++) re.push_back(ans[i]);
    return re;
}
/*
6
4 2 3 5 0 1
0 0 0 0 1 6
*/