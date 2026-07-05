#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
#define DEBUG //printf("Reached line %d with no error\n", __LINE__);
int C;
void init(int c, int t)
{ C = c; }
typedef unsigned long long ll;
ll frompair(pair<int, int> p) { return (((ll) p.first) << 32) + p.second; }
unordered_map<ll, int> qs;
int wquery(int l, int r)
{
    auto fp = frompair({l, r});
    if (qs.count(fp)) return qs[fp];
    else return qs[fp] = query(l, r);
}
const int maxn = 3e4+5;
int ps[maxn], pe[maxn];
struct sbr { int k; };
bool operator<(const sbr &a, const sbr &b)
{ return pe[a.k] > pe[b.k]; }
bool cmp(int x, int y)
{ return ps[x] < ps[y]; }
vector<int> perm(int n)
{
    qs.clear(); qs[frompair({0, n-1})] = n;
    int i, j, zp;
    for (i=n-1; i>=0; i--)
    if (wquery(0, i) == 0)
    { zp = i+1; break; }
    vector<int> ans, uf; ans.resize(n);
    fill(ps, ps+maxn, 0); fill(pe, pe+maxn, n-1);
    // printf("Zero@%d\n", zp);
    unordered_set<int> ansd, fr;
    int prev = wquery(0, zp);
    for (i=1; i<prev; i++) pe[i] = zp;
    for (i=zp+1; i<n; i++)
    {
        int k = wquery(0, i);
        if (k > prev)
        {
            ans[i] = prev;
            ansd.insert(prev);
            for (j=prev+1; j<k; j++) pe[j] = i;
        }
        else fr.insert(i);
        prev = k;
    }
    DEBUG;
    prev = wquery(zp, n-1);
    for (i=1; i<prev; i++) ps[i] = zp;
    for (i=zp-1; i>=0; i--)
    {
        int k = wquery(i, n-1);
        if (k > prev)
        {
            ans[i] = prev;
            ansd.insert(prev);
            for (j=prev+1; j<k; j++) ps[j] = i;
        }
        else fr.insert(i);
        prev = k;
    }
    DEBUG;
    for (i=1; i<n; i++)
    if (ansd.count(i) == 0) uf.push_back(i);
    sort(uf.begin(), uf.end(), cmp);
    DEBUG;
    int ptr = 0;
    priority_queue<sbr> pq;
    for (i=0; i<n; i++)
    {
        DEBUG;
        while (ptr < uf.size() && ps[uf[ptr]] <= i)
        pq.push({uf[ptr]}), ptr++;
        DEBUG;
        if (fr.count(i))
        {
            auto z = pq.top().k; pq.pop();
            ans[i] = z; ansd.insert(z);
        }
    }
    // printf("Answerd one query\n");
    return ans;
}
