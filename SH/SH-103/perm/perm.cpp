#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int tmp; map<pair<int, int>, int> mp;
void init(int c, int t)
{
    tmp = c;
}
int qq(int l, int r) { auto tmp = make_pair(l, r); return (!mp.count(tmp) ? mp[tmp] = query(l, r) : mp[tmp]); }
vector<int> perm(int n)
{
    mp.clear();
    vector<int> ret; set<int> st;
    for (int i = 0; i < n; i++) st.insert(i), ret.push_back(-1);
    int l = 0, r = ((tmp == 9 || tmp == 10) ? 0 : n-1), flag = 0;
    while (l < r)
    {
        int mid = (l + r) >> 1;
        if (qq(0, mid)) r = mid;
        else l = mid+1;
    }
    st.erase(st.find(l)), ret[l] = 0;
    for (int i = 1; i < n; i++)
    {
        if (qq(0, r) > i)
        {
            while (l && qq(l, r) <= i) l--;
            ret[l] = i, st.erase(st.find(l));
        }
        else
        {
            while (r < n-1 && qq(l, r) <= i) r++;
            ret[r] = i, st.erase(st.find(r));
        }
        int tmp = qq(l, r);
        for (int j = tmp-1; j > i; j--)
        {
            int pos = *st.lower_bound(l);
            ret[pos] = j, st.erase(st.find(pos));
        } i = tmp-1;
    }
    return ret;
}
