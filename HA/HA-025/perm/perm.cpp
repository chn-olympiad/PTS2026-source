// ?!permgame?!

#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

const int N = 3e4 + 5;
int c, t;

void init(int _c, int _t)
{
    c = _c, t = _t;
    return;
}

struct aoao
{
    int l, r, val;

    bool operator < (const aoao &nd) const
    {
        if(val != nd.val) return val < nd.val;
        else if(l != nd.l) return l < nd.l;
        else return r < nd.r;
    }
};

vector<int> vr, vl;
set<int> s;
priority_queue<aoao> strm;

std::vector<int> perm(int n)
{
    vector<int> ans(n, -1);
    int p = 0, ls = n;
    s.clear(); vl.clear(); vr.clear();
    for(int i = 0; i < n; i++) s.insert(i);
    for(int i = n - 1; i >= 1; i--)
    {
        int x = query(0, i - 1);
        if(x != ls) vr.push_back(i), ls = x, ans[i] = x, s.erase(x);
        if(x == 0) {p = i; break;}
    }
    ans[p] = 0;
    vr.push_back(p);
    ls = n;
    for(int i = 0; i < p; i++)
    {
        int x = query(i + 1, n - 1);
        if(x != ls) vl.push_back(i), ls = x, ans[i] = x, s.erase(x);
    }
    vl.push_back(p);
    reverse(vl.begin(), vl.end());
    reverse(vr.begin(), vr.end());

    for(int i = 1; i < vl.size(); i++)
        if(vl[i - 1] - vl[i] > 1) strm.push({vl[i] + 1, vl[i - 1] - 1, ans[vl[i]]});
    for(int i = 1; i < vr.size(); i++)
        if(vr[i] - vr[i - 1] > 1) strm.push({vr[i - 1] + 1, vr[i] - 1, ans[vr[i]]});
    while(!strm.empty())
    {
        aoao u = strm.top(); strm.pop();
        for(int i = u.l; i <= u.r; i++)
        {
            if(*--s.end() < u.val)
            {
                return (vector<int>) {-1};
            }
            ans[i] = *--s.end(), s.erase(--s.end());
        }
    }
    return ans;
}

