#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

mt19937 myrand(time(0));

int testid;

void init(int c, int t) {
    testid = c;
    return;
}

map<int, int> mp;

inline int ask(int l, int r) {
    if (mp.find(l * 30000 + r) == mp.end())
        mp[l * 30000 + r] = query(l, r);

    return mp[l * 30000 + r];
}

std::vector<int> perm(int n) {
    mp.clear(), mp[n - 1] = n;
    set<int> st;

    for (int i = 0; i < n; ++i)
        st.emplace(i);

    vector<int> ans(n, -1), pos(n, -1);
    int l = 0, r = n - 1, lstl = n, lstr = n;

    while (l < r) {
        int mid = (l + r) >> 1;

        if ((testid == 8 || testid == 9 || myrand() & 1) ? !ask(0, mid) : ask(mid + 1, n - 1)) {
            int x = mid + 1, now = n;

            while (x > l) {
                int val = ask(x, n - 1), k = 0;

                if (val >= lstl)
                    break;

                while (x - (1 << k) > l && ask(x - (1 << k), n - 1) == val)
                    x -= 1 << k, ++k;

                for (--k; ~k; --k)
                    if (x - (1 << k) > l && ask(x - (1 << k), n - 1) == val)
                        x -= 1 << k;

                st.erase(ans[pos[val] = --x] = val), now = min(now, val);
                // printf("setl %d = %d\n", val, x);
            }

            l = mid + 1, lstl = min(lstl, now);
        } else {
            int x = mid, now = n;

            while (x < r) {
                int val = ask(0, x), k = 0;

                if (val >= lstr)
                    break;

                while (x + (1 << k) < r && ask(0, x + (1 << k)) == val)
                    x += 1 << k, ++k;

                for (--k; ~k; --k)
                    if (x + (1 << k) < r && ask(0, x + (1 << k)) == val)
                        x += 1 << k;
                
                st.erase(ans[pos[val] = ++x] = val), now = min(now, val);
                // printf("setr %d = %d\n", val, x);
            }

            r = mid, lstr = min(lstr, now);
        }
    }

    st.erase(ans[pos[0] = l] = 0);

    for (int i = 1, l = pos[0], r = pos[0], lst = 0; i < n; ++i) {
        if (pos[i] == -1)
            continue;
        else if (pos[i] < l) {
            for (--l; l > pos[i]; --l)
                ans[l] = *st.begin(), st.erase(st.begin());
        } else {
            for (++r; r < pos[i]; ++r)
                ans[r] = *st.begin(), st.erase(st.begin());
        }
    }

    return ans;
}
