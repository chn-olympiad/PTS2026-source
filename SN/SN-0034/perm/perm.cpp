#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
struct Node {
    int id, pl, pr;
    bool operator<(const Node &rhs) const {
        return pr - pl < rhs.pr - rhs.pl;
    }
};
void init(int c, int t) {
    return;
}
int pos[30010], apo[30010], cl, cr;
set<int> st;
int getf0(int n) {
    int lgn = log2(n), p = 0;
    for (int i = (1 << lgn); i; i >>= 1) {
        if (p + i > n) continue;
        int x = query(0, p + i - 1);
        if (x == 0) p += i;
    }
    return p + 1;
}
int getf1(int n) {
    int op;
    if (query(0, pos[0] - 1) > 1) op = 0;
    else op = 1;
    int lgn = log2(n);
    if (op == 0) {
        int p = pos[0];
        for (int i = (1 << lgn); i; i >>= 1) {
            if (p - i < 1) continue;
            int x = query(p - i - 1, pos[0] - 1);
            if (x <= 1) p -= i;
        }
        return p - 1;
    } else {
        int p = pos[0];
        for (int i = (1 << lgn); i; i >>= 1) {
            if (p + i > n) continue;
            int x = query(pos[0] - 1, p + i - 1);
            if (x <= 1) p += i;
        }
        return p + 1;
    }
}
vector<int> perm(int n) {
    if (n == 1) return (vector<int>){0};
    else if (n == 2) {
        int x = query(1, 1);
        if (x == 0) return (vector<int>){1, 0};
        else return (vector<int>){0, 1};
    }
    st.clear();
    for (int i = 0; i <= n; i++) pos[i] = apo[i] = -1; 
    // now 1-index for position, but original query is 0-index
    pos[0] = getf0(n); pos[1] = getf1(n);
    cl = min(pos[0], pos[1]), cr = max(pos[0], pos[1]);
    int lgn = log2(n);
    vector<Node> nd;
    for (int cx = 2; cx < n; cx++) {
        if (query(cl - 1, cr - 1) > cx) {
            nd.push_back((Node){cx, cl, cr});
            continue; 
        }
        if (cl > 1 && query(0, cr - 1) > cx) {
            int p = cl;
            for (int i = (1 << lgn); i; i >>= 1) {
                if (p - i < 1) continue;
                int x = query(p - i - 1, cr - 1);
                if (x <= cx) p -= i;
            }
            pos[cx] = p - 1; cl = min(cl, pos[cx]);
        } else if (cr < n && query(cl - 1, n - 1) > cx) {
            int p = cr;
            for (int i = (1 << lgn); i; i >>= 1) {
                if (p + i > n) continue;
                int x = query(cl - 1, p + i - 1);
                if (x <= cx) p += i;
            }
            pos[cx] = p + 1; cr = max(cr, pos[cx]);
        }
    }
    for (int i = 0; i < n; i++)
        if (pos[i] != -1) apo[pos[i]] = i;
    for (int i = 1; i <= n; i++) if (apo[i] == -1) st.insert(i);
    sort(nd.begin(), nd.end());
    for (Node x : nd) {
        auto it = st.lower_bound(x.pl);
        int pp = *it;
        apo[pp] = x.id;
        st.erase(pp);
    }
    vector<int> ans;
    for (int i = 1; i <= n; i++) ans.push_back(apo[i]);
//    for (int i = 0; i < n; i++) cout << pos[i] << " ";
//    cout << endl;
//    for (int x : ans) cout << x << ' ';
    return ans;
}
