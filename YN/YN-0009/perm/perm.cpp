/*
    We have been invited to a life-long party, It's rude to overstay.  —— Mili TIAN TIAN

    Face the fear. Build the future. —— Lobotomy Company
*/

#include <bits/stdc++.h>
#include "perm.h"
#define ll long long
using namespace std;
const int N = 3e4 + 10;

int nn;
int C,T;

map<pair<int, int>, int> qc;

int query2(int l, int r) {
    if(qc.count({l, r}))
        return qc[{l, r}];

    qc[{l, r}] = query(l, r);
    return qc[{l, r}];
}

void init(int c, int t) {
    C = c;
    T = t;
}

struct state {
    vector<int> res;
    bitset<128> used;

    state(vector<int> RES) {
        res = RES;
        for(auto x:RES)
            used[x] = true;
    }
};

vector<int> bfs() {
    deque<state> dq;
    dq.push_back(state(vector<int>{}));

    while(!dq.empty()) {
        auto tmp = dq.front();
        dq.pop_front();

        bool flag = true;
        for(int l=0;l<tmp.res.size();l++) {
            if(flag == false) {
                break;
            }

            unordered_map<int, bool> vis;

            int last = 0;
            for(int r=l;r<tmp.res.size();r++) {
                vis[tmp.res[r]] = true;

                for(int j=last;j<=query2(l, r) - 1;j++) {
                    if(vis.count(j) == 0 || vis[j] == false) {
                        flag = false;
                        break;
                    }
                    
                    last = max(last, query2(l, r) - 1);
                }
            }
        }

        if(flag == false)
            continue;

        if(tmp.res.size() == nn && flag == true) {
            return tmp.res;
        }

        if(tmp.res.size() < nn && flag == true) {
            for(int i=0;i<nn;i++) {
                if(tmp.used[i])
                    continue;

                state st = tmp;
                st.used[i] = true;
                st.res.push_back(i);

                dq.push_back(st);
            }
        }
    }

    return {};
}

vector<int> perm(int n) {
    qc.clear();
    nn = n;

    int pos0 = 0;

    if(C != 9 && C != 10) {
        for(int i=0;i<n;i++) {
            if(query2(i, i) == 1) {
                pos0 = i;
                break;
            }
        }
    }

    vector<int> res(n, -1);
    res[pos0] = 0;

    // special A
    if(pos0 == 0) {
        int last = 1;
        for(int i=1;i<n;i++) {
            int q = query2(0, i);
            if(q != last) {
                res[i] = last;
                last = q;
            }
        }

        unordered_map<int, bool> used;
        for(int i=0;i<n;i++) {
            used[res[i]] = true;
        }

        set<int> unused;
        for(int i=0;i<n;i++) {
            if(used[i] == false) {
                unused.insert(i);
            }
        }

        vector<int> lmax(n, -1), rmax(n, -1);
        stack<int> stk;

        for(int i=0;i<n;i++) {
            while(!stk.empty() && res[stk.top()] < res[i]) {
                stk.pop();
            }

            if(!stk.empty())
                lmax[i] = res[stk.top()];
            
            stk.push(i);
        }

        while(!stk.empty())
            stk.pop();

        for(int i=n - 1;i >= 0;i--) {
            while(!stk.empty() && res[stk.top()] < res[i]) {
                stk.pop();
            }

            if(!stk.empty())
                rmax[i] = res[stk.top()];
            
            stk.push(i);
        }

        cerr<<"fill "<< clock() * 1.0 / CLOCKS_PER_SEC<<"\n";
        for(int i=1;i<n;i++) {
            int maxx = -1;

            if(res[i] != -1)
                continue;

            // for(int j=i-1;j>=0;j--) {
            //     maxx = max(maxx, res[j]);
            //     if(res[j] != -1)
            //         break;
            // }

            // cerr<<maxx<<" "<<lmax[i]<<"\n";
            maxx = max(lmax[i], rmax[i]);

            // for(int j=i+1;j<n;j++) {
            //     maxx = max(maxx, res[j]);
            //     if(res[j] != -1)
            //         break;
            // }

            // cerr<<"fillmore "<<i<<" "<< clock() * 1.0 / CLOCKS_PER_SEC<<"\n";

            auto val = unused.lower_bound(maxx);
            res[i] = *val;
            unused.erase(val);
        }
    } else if(C == 11 || C == 12) { //special B
        int l=pos0, r=pos0;
        int last = 1;

        set<int> st;
        for(int i=1;i<n;i++) {
            st.insert(i);
        }

        while(l != 0 && r != n) {
            for(int j=r+1; j < n; j++) {
                int q = query2(l, j);
                if(q != last) {
                    res[j] = last;
                    st.erase(last);
                    last = q;
                    r = j;
                    break;
                }
            }

            for(int j=l-1;j>=0;j--) {
                int q = query2(j, r);
                if(q != last) {
                    res[j] = last;
                    st.erase(last);
                    last = q;
                    l = j;
                    break;
                }
            }
        }

        for(int i=0;i<n;i++) {
            if(res[i] == -1) {
                if(i < pos0) {
                    auto it = prev(st.end());
                    res[i] = *it;
                    st.erase(it);
                } else if(i > pos0) {
                    auto it = st.begin();
                    res[i] = *it;
                    st.erase(it);
                }
            }
        }
    } else if(n <= 10) {
        res = bfs();
    } else {
        int l=pos0, r=pos0;
        int last = 1;

        set<int> st;
        for(int i=1;i<n;i++) {
            st.insert(i);
        }

        while(l != 0 && r != n) {
            for(int j=r+1; j < n; j++) {
                int q = query2(l, j);
                if(q != last) {
                    res[j] = last;
                    st.erase(last);
                    last = q;
                    r = j;
                    break;
                }
            }

            for(int j=l-1;j>=0;j--) {
                int q = query2(j, r);
                if(q != last) {
                    res[j] = last;
                    st.erase(last);
                    last = q;
                    l = j;
                    break;
                }
            }
        }

        for(int i=0;i<n;i++) {
            if(res[i] == -1) {
                if(i < pos0) {
                    auto it = prev(st.end());
                    res[i] = *it;
                    st.erase(it);
                } else if(i > pos0) {
                    auto it = st.begin();
                    res[i] = *it;
                    st.erase(it);
                }
            }
        }
    }

    cerr<<"our program end "<< clock() * 1.0 / CLOCKS_PER_SEC<<"\n";

    return res;
}