#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c, int t) 
{
    return;
}
vector <int> ans;
set <int> st;
vector <int> perm(int n) 
{
    ans.assign(n, 0); st.clear(); for (int i = 0; i < n; i++) st.insert(i);
    ans[n-1] = query(0, n - 2); ans[0] = query(1, n - 1); st.erase(ans[0]); st.erase(ans[n-1]);
    int l = 1, r = n - 2, vl = ans[0], vr = ans[n-1];
    while (l <= r)
    {
        if (vl < vr)
        {
            int x = query(0, r - 1);
            if (x < vr) ans[r] = x;
            else ans[r] = *prev(st.end());
            st.erase(ans[r]); vr = min(vr, ans[r]); r--;
        }
        else
        {
            int x = query(l + 1, n - 1);
            if (x < vl) ans[l] = x;
            else ans[l] = *prev(st.end());
            st.erase(ans[l]); vl = min(vl, ans[l]); l++;
        }
    }
    return ans; 
}
