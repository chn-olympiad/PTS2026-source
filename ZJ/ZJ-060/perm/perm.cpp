#include "perm.h"
#include<bits/stdc++.h>
#define rep(i, l, r) for(int i(l);i<=(r);++i)
#define per(i, r, l) for(int i(r);i>=(l);--i)
using namespace std;

mt19937 rnd(random_device{}());
inline int rand(int l,int r){ return rnd() % (r-l+1) + l; }

int C, T;
void init(int c, int t) { C = c, T = t; }
const int N = 3e4 + 10;
int a[110][110];
int R[N], head;
int nn;
map<int,int> mp[N];

inline int Q(int l,int r){
    if(mp[l].count(r))return mp[l][r];
    return mp[l][r] = query(l, r);
}
int solve(int l,int r,int goal){
    if(l == 0 || Q(0, r) == goal){
        int L = r+1, R = nn-1, res = nn-1;
        while(L <= R){
            int mid = (L + R) >> 1;
            if(Q(l, mid) > goal)res = mid, R = mid - 1;
            else L = mid + 1;
        }
        return res;
    }else{
        int L = 0, R = l-1, res = 0;
        while(L <= R){
            int mid = (L + R) >> 1;
            if(Q(mid, r) > goal)res = mid, L = mid + 1;
            else R = mid - 1;
        }
        return res;
    }
}

std::vector<int> perm(int n) {
    nn = n;
    rep(i, 0, n-1)mp[i].clear();
    vector<int> ans(n, 1e5);
    vector<bool> mark(n, false);
//    if(C <= 3){
//        rep(i, 0, n-1)rep(j, i, n-1)
//            a[i][j] = query(i, j);
//        rep(i, 0, n-1){
//            rep(j, i, n-1){
//                if(i == j && a[i][j])ans[i] = 0;
//                else if(i < j && a[i][j] != a[i][j-1])ans[j] = a[i][j-1];
//            }
//            per(j, i-1, 0){
//                if(a[j][i] != a[j+1][i])ans[j] = a[j+1][i];
//            }
//        }
//        for(int x : ans)if(x != 1e5)mark[x] = 1;
//        for(int &x : ans)if(x == 1e5){
//            rep(i, 0, n-1)if(!mark[i]){
//                x = i;
//                mark[i] = 1;
//                break;
//            }
//        }
//    }
//    else{
        int rt = 0;
        rep(i, 0, n-1)if(Q(i, i)){ rt = i; break;}

        ans[rt] = 0, mark[0] = 1;

        int it = 1;

        int l = rt, r = rt;

        vector<int> nd;
        vector<int> rec;
        while(1){
            int goal = Q(l, r);
            if(goal >= n){
                rep(i, 0, l-1)rec.emplace_back(i);
                rep(i, r+1, n-1)rec.emplace_back(i);
                break;
            }

            while(it < goal){
                if(!mark[it])nd.emplace_back(it);
                ++it;
            }

            int pos = solve(l, r, goal);

            ans[pos] = goal;
            mark[goal] = 1;
            if(pos < l){
                rep(i, pos+1, l-1)rec.emplace_back(i);
                l = pos;
            }else{
                rep(i, r+1, pos-1)rec.emplace_back(i);
                r = pos;
            }

        }
        while(it < n){
            if(!mark[it])nd.emplace_back(it);
            ++it;
        }
        for(int i = 0;i<(int)rec.size();++i)ans[rec[i]] = nd[i];
//    }
    return ans;
}
