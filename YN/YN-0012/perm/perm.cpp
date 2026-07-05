#include <bits/stdc++.h>
#include "perm.h"

using namespace std;

int timer, C;

void init(int c, int t) {
//    cerr << time(0) << '\n';
    C = c;
    timer = time(0);
    return;
}

//vector<unordered_map<int, int>> ret;

int qq(int l, int r) {
//    if (ret[l].find(r) != ret[l].end()) {
//        return ret[l].at(r);
//    } else {
//        return ret[l][r] = query(l, r);
//    }
    return query(l, r);
}

vector<int> solve1(int n) {
//    ret.assign(30010, {});
    vector<int> res(n, -1);
    stack<int> stk;
//    set<int> empty_pos;
//    for (int i = 0; i < n; ++i) {
//        empty_pos.insert(i);
//    }
    int l = 0, r = n - 1, pos = -1, lst = -1;
    while (l <= r) {
        int mid = l + (r - l) / 2;
        int val = qq(0, mid);
        if (val > 0) {
            pos = mid;
            r = mid - 1;
            lst = val;
        } else {
            l = mid + 1;
        }
    }
    res[pos] = 0;
//    vis[0] = 1;
    l = r = pos;
//    empty_pos.erase(pos);
    int curval = 1;
    int way = (lst == 1 ? 1 : -1);
    for (int i = 1; i < n; ++i) {
        int val, newpos;
        if (l == 0) {
            way = 1;
        }
        if (r == n - 1) {
            way = -1;
        }
        if (way == -1) {
            val = qq(--l, r);
            newpos = l;
        } else {
            val = qq(l, ++r);
            newpos = r;
        }
//        cerr << "get: " << val << "\n";
        if (val == curval) {
            stk.push(newpos);
            continue;
        }
        int delta = val - curval;
        --delta;
//        vis[curval] = 1;
        res[newpos] = curval;
//        empty_pos.erase(newpos);
        for (int j = curval + 1; delta > 0 && j < val; --delta, ++j) {
            res[stk.top()] = j;
            stk.pop();
        }
//        for (int j : empty_pos) {
//            cerr << j << ' ';
//        }
//        cerr << "\n\n";
        curval = val;
        int tmp = qq(0, r);
        if (tmp > val) {
            way = -1;
        } else {
            way = 1;
        }
    }
//    for (int i = 0; i < n; ++i) {
//        cerr << vis[i] << ' ';
//    }
//    cerr << '\n';
//    for (int i = 0, j = 0; i < n; ++i) {
//        if (res[i] == -1) {
//            while (vis[j]) {
//                ++j;
//            }
//            res[i] = j;
//            vis[j] = 1;
//        }
//    }
//    for (int i = 0; i < n; ++i) {
//        cerr << res[i] << ' ';
//    }
//    cerr << '\n';
//    for (int j = 0; j < n; ++j) {
//        cerr << res[j] << ' ';
//    }
//    cerr << '\n';
//    cerr << time(0) - timer << '\n';
    return res;
}

vector<int> solveA(int n) {
//    ret.assign(30010, {});
    vector<int> res(n, -1);
    stack<int> stk;
//    set<int> empty_pos;
//    for (int i = 0; i < n; ++i) {
//        empty_pos.insert(i);
//    }
    int l = 0, r = n - 1, pos = 0, lst = 1;
    res[pos] = 0;
//    vis[0] = 1;
    l = r = pos;
//    empty_pos.erase(pos);
    int curval = 1;
    int way = (lst == 1 ? 1 : -1);
    for (int i = 1; i < n; ++i) {
        int val, newpos;
        if (l == 0) {
            way = 1;
        }
        if (r == n - 1) {
            way = -1;
        }
        if (way == -1) {
            val = qq(--l, r);
            newpos = l;
        } else {
            val = qq(l, ++r);
            newpos = r;
        }
//        cerr << "get: " << val << "\n";
        if (val == curval) {
            stk.push(newpos);
            continue;
        }
        int delta = val - curval;
        --delta;
//        vis[curval] = 1;
        res[newpos] = curval;
//        empty_pos.erase(newpos);
        for (int j = curval + 1; delta > 0 && j < val; --delta, ++j) {
            res[stk.top()] = j;
            stk.pop();
        }
//        for (int j : empty_pos) {
//            cerr << j << ' ';
//        }
//        cerr << "\n\n";
        curval = val;
        way = 1;
    }
//    for (int i = 0; i < n; ++i) {
//        cerr << vis[i] << ' ';
//    }
//    cerr << '\n';
//    for (int i = 0, j = 0; i < n; ++i) {
//        if (res[i] == -1) {
//            while (vis[j]) {
//                ++j;
//            }
//            res[i] = j;
//            vis[j] = 1;
//        }
//    }
//    for (int i = 0; i < n; ++i) {
//        cerr << res[i] << ' ';
//    }
//    cerr << '\n';
//    for (int j = 0; j < n; ++j) {
//        cerr << res[j] << ' ';
//    }
//    cerr << '\n';
//    cerr << time(0) - timer << '\n';
    return res;
}

vector<int> perm(int n) {
//    cerr << "start\n";
    return (C == 9 || C == 10 ? solveA(n) : solve1(n));
}
