#include "perm.h"
#include <bits/stdc++.h>
using std :: cerr ;
#define fro(i,a,b) for (int i = (a); i <= (b); i++)
const int N = 3e4 + 5;
inline void chkmin (int& x , int y) { (x > y) && (x = y); }
inline void chkmax (int& x , int y) { (x < y) && (x = y); }

void init (int c , int t)
{
    return ;
}

int L , R;

std :: vector <int> perm (int n)
{
    std :: vector <int> ans;
    ans.resize (n);
    for (int& i : ans) i = -1;

    std :: vector <int> er;
    static bool vis[N];
    fro (i , 0 , n) vis[i] = 0;
    
    ans[0] = query (1 , n - 1);
    ans[n - 1] = query (0 , n - 2);
    L = 0 , R = n - 1;
    int l = 1 , r = n - 2;
    while (l <= r)
    {
        if (ans[L] < ans[R])
        {
            int x = query (0 , r - 1);
            if (x == ans[R]) er.push_back (r);
            else ans[r] = x , R = r;
            r--;
        }
        else 
        {
            int x = query (l + 1 , n - 1);
            if (x == ans[L]) er.push_back (l);
            else ans[l] = x , L = l;
            l++;
        }
    }
    fro (i , 0 , n - 1) if (ans[i] != -1) vis[ans[i]] = 1;
    int now = n - 1;
    for (auto i : er) 
    {
        while (vis[now]) now--;
        ans[i] = now;
        vis[now] = 1;
    }
    return ans;
}
