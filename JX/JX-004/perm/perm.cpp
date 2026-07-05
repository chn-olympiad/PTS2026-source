#include <bits/stdc++.h>
#include "perm.h"

const int N = 3e4 + 10;
int st[N];
int cid;

void init(int c, int t) {
    cid = c;
    return;
}

// subtask1 1 - 3 15pts
std::vector<int> solve1(int n) {
    std::vector<int> ans;
    for (int i = 0; i < n; i ++) ans.push_back(-1);
    
    int l, r;
    for (int i = 0; i < n; i ++) {
        int res = query(i, i);
        if (res) {
            ans[i] = 0;
            l = r = i; break;
        }
    }

    int mex = 1;
    std::deque<int> pos; // empty position
    for (int i = 1; i < n; i ++) {
        while (i < mex && pos.size()) {
            int hh = pos.front(); 
            pos.pop_front();
            ans[hh] = i, i ++;
        }
        bool flag = false;
        for (int j = l - 1; j >= 0; j --) {
            int res = query(j, r);
            if (res != mex) {
                ans[j] = i;
                for (int k = j + 1; k < l; k ++) pos.push_back(k);
                l = j, mex = res; 
                flag = true; break;
            }
        }
        if (flag) continue;
        for (int j = r + 1; j < n; j ++) {
            int res = query(l, j);
            if (res != mex) {
                ans[j] = i;
                for (int k = r + 1; k < j; k ++) pos.push_back(k);
                r = j, mex = res;
                flag = true; break;
            }
        }
    }

    return ans;
}

// subtask2 11 - 12 10pts
std::vector<int> solve2(int n) {
    std::vector<int> pre, nxt; 
    for (int i = 0; i < n; i ++) st[i] = false;

    int last = n, t = 0;
    for (int l = 0, r = n - 2; l <= r; r --) {
        int now = query(l, r);
        if (now != last) {
            nxt.push_back(now);
            st[now] = true;
        }
        else nxt.push_back(-1);
        last = now;
        if (!now) {t = r + 1; break;}
    }

    last = n;
    for (int l = 1, r = n - 1; l <= t; l ++) {
        int now = query(l, r);
        if (now != last) {
            pre.push_back(now);
            st[now] = true;
        }
        else pre.push_back(-1);
        last = now;
    }

    std::vector<int> ans;
    int num = n - 1;
    for (auto it : pre) {
        if (it == -1) {
            while (st[num]) num --;
            ans.push_back(num --);
        }
        else ans.push_back(it);
    }
    for (auto &it : nxt) {
        if (it == -1) {
            while (st[num]) num --;
            it = num --;
        }
    }
    reverse(nxt.begin(), nxt.end());
    for (auto it : nxt) ans.push_back(it);

    return ans;
}

// subtask3 9 - 10 10pts
std::vector<int> solve3(int n) {
    std::vector<int> ans;
    for (int i = 0; i < n; i ++) ans.push_back(-1);

    ans[0] = 0;
    int mex = 1;
    std::deque<int> pos;
    for (int i = 1; i < n; i ++) {
        int res = query(0, i);
        if (res != mex) {
            ans[i] = mex;
            mex ++;
            while (mex < res && pos.size()) {
                int hh = pos.front();
                pos.pop_front();
                ans[hh] = mex, mex ++;
            }
        }
        else pos.push_back(i);
    }

    return ans;
}

std::vector<int> perm(int n) {
    if (n <= 100) return solve1(n);
    else if (9 <= cid && cid <= 10) return solve3(n);
    return solve2(n);
}
