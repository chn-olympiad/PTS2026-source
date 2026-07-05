#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
bool vis[30005];
int opt;
map<pair<int,int>,int> mp;
void init(int c,int t)
{
    opt = c;
    return;
}
vector<int> solveA(int n)
{
    int lst = 1;
    memset(vis,0,sizeof(vis));
    vector<int> ans(n);
    ans[0] = 0;
    vis[0] = 1;
    for(int i = 1;i <= n-1;i++)
    {
        int x = query(0,i);
        if(x != lst)
        {
            ans[i] = lst;
            vis[lst] = 1;
            lst = x;
        }
    }
    lst = 0;
    for(int i = 1;i <= n-1;i++)
    {
        if(!ans[i])
        {
            while(vis[lst++]);
            ans[i] = --lst;
            vis[lst] = 1;
        }
    }
    return ans;
}
bool check(vector<int> ans,int n)
{
    for(auto i:mp)
    {
        for(int k = 0;k < n;k++) vis[k] = 0;
        for(int k = i.first.first;k <= i.first.second;k++) vis[ans[k]] = 1;
        int num = 0;
        while(vis[num]) num++;
        if(i.second != num) return false;
    }
    return true;
}
vector<int> solveB(int n)
{
    vector<int> ans(n);
    int id;
    for(int i = 0;i < n;i++)
    {
        for(int j = i;j < n;j++) mp[{i,j}] = query(i,j);
        ans[i] = i;
        if(mp[{i,i}] == 1) id = i;
    }
    do{
        if(ans[id] != 0 || ans[0] != mp[{1,n-1}] || ans[n-1] != mp[{0,n-2}]) continue;
        if(check(ans,n)) return ans;
    }while(next_permutation(ans.begin(),ans.end()));
    return ans;
}
vector<int> solveC(int n)
{
    vector<int> ans(n);
    int l = 0,r = n-1;
    while(l < r)
    {
        int mid = (l+r) >> 1;
        if(query(0,mid) > 0) r = mid;
        else l = mid+1;
    }
    ans[l] = 0;
    r = l;
    for(int i = 1;i <= n-1;i++)
    {
        if(l > 0)
        {
            int x = query(l-1,r);
            if(x > i) ans[--l] = i;
            else ans[++r] = i;
        }
        else
        {
            int x = query(l,r+1);
            if(x > i) ans[++r] = i;
            else ans[--l] = i;
        }
    }
    return ans;
}
vector<int> solveD(int n)
{
    int ans[30005];
    for(int i = 0;i < n;i++) ans[i] = i;
    int p = n;
    for(int i = 1;i <= n;i++)
    {
        int l = rand()%n,r = rand()%n;
        if(l > r) swap(l,r);
        mp[{l,r}] = query(l,r);
    }
    while(1)
    {
        random_shuffle(ans,ans+n);
        vector<int> x;
        for(int i = 0;i < n;i++) x.push_back(ans[i]);
        if(check(x,n)) return x;
    }
    return vector<int>{0,1,2,3,4,5};
}
vector<int> perm(int n)
{
    if(opt == 9 || opt == 10) return solveA(n);
    else if(opt <= 3) return solveB(n);
    else if(opt == 11 || opt == 12) return solveC(n);
    else return solveD(n);
}