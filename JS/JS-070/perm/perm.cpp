#include <bits/stdc++.h>
#include "perm.h"
// #define int long long
using namespace std;
#define F(i, a, b) for (int i = (a); i <= (b); i ++ )
#define DF(i, a, b) for (int i = (a); i >= (b); i -- )
inline void chkmin(int& a, int b) { if (a > b) a = b; }
inline void chkmax(int& a, int b) { if (a < b) a = b; }
typedef pair<int, int> PII;

const int N = 100010;

int n, p[N], getres[N], global_pos;
vector<PII> lim[N];
// int cnt = 0, fff = 0;
/*
int query(int l,int r){
    cout<<"? "<<l<<" "<<r<<endl; int res;cin>>res;return res;
}*/

void init(int c, int t)
{
    return;
}

unordered_map<long long, int> mp;

inline int qry(int l, int r)
{
    if (global_pos != -1) {
        if (l == r) {
            if (l == global_pos) return 1;
            return 0;
        }
    }
    if (l == 1 && r == n) return n;
    if (global_pos != -1 && l == 1 && r < global_pos) return 0;
    if (global_pos != -1 && r == n && l > global_pos) return 0;
    long long hsh = 1LL * l * (n + 5) + r;
    if (mp.count(hsh)) return mp[hsh];
    // cnt ++ ;
    // if (cnt > 30000) { fff = 1; return -1; }
    //assert(l-1!=-1);
    return mp[hsh] = query(l - 1, r - 1);
}

inline int findfirst(int askx, int x, int R, int target)
{
    int res = 0, l = x, r = R;
    while (l <= r)
    {
        int mid = l + r >> 1;
        if (qry(askx, mid) > target) res = mid, r = mid - 1;
        else l = mid + 1;
    }
    return res;
}

inline int findlast(int askx, int L, int x, int target)
{
    int res = 0, l = L, r = x;
    while (l <= r)
    {
        int mid = l + r >> 1;
        if (qry(mid, askx) > target) l = mid + 1, res = mid;
        else r = mid - 1;
    }
    return res;
}

vector<int> perm(int ntmp)
{
    // cnt = fff = 0;
    global_pos = -1;
    mp.clear();
    n = ntmp;
    F(i, 1, n) p[i] = -1, lim[i].clear();
    int l = findfirst(1, 1, n, 0), r = l; global_pos = l; p[l] = 0;
    // if (fff) { vector<int> res; DF(i, n, 1) res.push_back(i - 1); return res; }
    //assert(l>=1);
    F(i, 1, n - 1)
    {

        int q = qry(l, r);
        // if (fff) { vector<int> res; DF(i, n, 1) res.push_back(i - 1); return res; }
        if (q > i) lim[l].emplace_back(r, i);
        else {
            int pos = -1;
            if (qry(1, r) > i) pos = findlast(r, 1, l - 1, i);
            else pos = findfirst(l, r + 1, n, i);
            // if (fff) { vector<int> res; DF(i, n, 1) res.push_back(i - 1); return res; }
            p[pos] = i;
            chkmin(l, pos);
            chkmax(r, pos);
        }
    }
    set<PII> s;
    F(i, 1, n) {
        for (auto j : lim[i]) s.insert(j);
        if (p[i] != -1) continue;
        if (!s.size()) continue;
        int t = s.begin() -> second; s.erase(s.begin());
        p[i] = t;
    }
    vector<int> res;
    F(i, 1, n) res.push_back(p[i]);
    return res;
}
/*

signed main(){
    int n;cin>>n;
    auto x=perm(n);
    for(auto i:x)cout<<i<<" ";cout<<endl;
    return 0;
}
*/
// 6, yesterday is Pihua, today I really AFO.
// Again, DanielDingDang, luogu 479448. Best wishes for everyone.
