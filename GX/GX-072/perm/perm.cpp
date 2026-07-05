#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
bool p00 = 0, BB = 0;
void init(int c, int t) {
    if (9 <= c && c <= 10) p00 = 1;
    if (11 <= c && c <= 12) BB = 1;
    return;
}
map<pair<int, int>, int> res;
int que(int l, int r){
    if (res[make_pair(l, r)]) return res[make_pair(l, r)] - 1;
    int t = query(l - 1, r - 1);
    res[make_pair(l, r)] = t + 1;
    return t;
}
random_device seed;
mt19937 rnd(seed());
int rn(int l, int r){return rnd() % (r - l + 1) + l;}
int findl(int l, int r, int x, int qr){
    if (l == r) return l;
    int mid = l + r >> 1;
    if (r - l + 1 > 10){
        int t = sqrt(r - l + 1);
        mid = rn(mid - t, mid + t);
    }
    int t = que(mid + 1, qr);
    if (t > x) return findl(mid + 1, r, x, qr);
    return findl(l, mid, x, qr);
}
int findr(int l, int r, int x, int ql){
    if (l == r) return l;
    int mid = l + r >> 1;
    if (r - l + 1 > 10){
        int t = sqrt(r - l + 1);
        mid = rn(mid - t, mid + t);
    }
    int t = que(ql, mid);
    if (t > x) return findr(l, mid, x, ql);
    return findr(mid + 1, r, x, ql);
}
int find0(int l, int r){
    if (l == r) return l;
    int mid = l + r >> 1;
    if (r - l + 1 > 10){
        int t = sqrt(r - l + 1);
        mid = rn(mid - t, mid + t);
    }
    if (que(l, mid)) return find0(l, mid);
    return find0(mid + 1, r);
}
set<int> s;
int a[30005];
std::vector<int> perm(int n){
    s.clear();
    res.clear();
    for (int i = 1;i <= n;i++) s.emplace(i);
    int l, r, nw = 1;
    if (p00) l = r = 1;
    else l = r = find0(1, n);
    a[l] = 0;
    s.erase(l);
    if (BB == 1){
        while (nw < n){
            if (1 < l && r < n){
                int x = que(l, r + 1);
                if (x > nw){
                    ++r;
                    a[r] = nw;
                }
                else{
                    --l;
                    a[l] = nw;
                }
            }
            else if (l == 1) a[++r] = nw;
            else a[--l] = nw;
            ++nw;
        }
    }
    else{
        while (nw < n){
            int x = -1, pos = -1;
            x = que(1, r);
            if (x > nw){
                pos = findl(1, l - 1, nw, r);
                a[pos] = nw;
                s.erase(pos);
                l = pos;
                int t = que(l, r);
                for (int i = nw + 1;i < t;i++){
                    auto it = s.upper_bound(l);
                    a[*it] = i;
                    s.erase(it);
                }
                nw = t;
            }
            else{
                pos = findr(r + 1, n, nw, l);
                a[pos] = nw;
                s.erase(pos);
                r = pos;
                int t = que(l, r);
                for (int i = nw + 1;i < t;i++){
                    auto it = s.upper_bound(l);
                    a[*it] = i;
                    s.erase(it);
                }
                nw = t;
            }
            // cout << nw << ' ' << l << ' ' << r << '\n';
        }
    }
    vector<int> ans;
    for (int i = 1;i <= n;i++) ans.emplace_back(a[i]);
    return ans;
}
