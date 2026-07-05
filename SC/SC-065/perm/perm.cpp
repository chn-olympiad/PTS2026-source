#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int cid, T;
random_device rd;
mt19937 rnd(rd());

void init(int c, int t){
    cid = c, T = t;
}

int find1(int L, int R, int mex){
    int l = L, r = R;
    while(l < r){
        int mid = (l + r) >> 1;
        int cur = query(L, mid);
        if(cur > mex) r = mid;
        else l = mid + 1;
    }
    return l;
}

int find2(int L, int R, int mex){
    int l = L, r = R;
    while(l < r){
        int mid = (l + r + 1) >> 1;
        int cur = query(mid, R);
        if(cur > mex) l = mid;
        else r = mid - 1;
    }
    return l;
}

namespace Special{
    vector<int> solve_A(int n){
        vector<int> p(n); 
        for(int i = 0; i < n; i++) p[i] = -1;
        p[0] = 0;
        vector<int> vis(n); vis[0] = 1;
        for(int i = 1, cur = 1, l = 1, cnt = 1; i < n; i++){
            int nxt = query(0, i);
            if(nxt == cur) continue;
            p[i] = cur, vis[cur] = 1;
            while(l < i && cnt < nxt){
                if(vis[cnt]) cnt++;
                else if(p[l] != -1) l++;
                else p[l] = cnt, vis[cnt] = 1, l++, cnt++;
            }
            cur = nxt;
        }
        return p;
    }
    vector<int> solve_B(int n){
        vector<int> p(n);
        int p0 = find1(0, n - 1, 0);
        p[p0] = 0; int l = p0, r = p0, cnt = 0;
        while(l != 0 || r != n - 1){
            if(l == 0){
                for(int i = r + 1; i <= n - 1; i++) p[i] = ++cnt;
            }
            else if(r == n - 1){
                for(int i = l - 1; i >= 0; i--) p[i] = ++cnt;
            }
            if(l == 0 || r == n - 1) break;
            int id = rnd() % 2;
            if(id == 0){
                int mex = query(0, r);
                if(mex > cnt + 1){
                    while(cnt + 1 != mex) p[--l] = ++cnt;
                    p[++r] = ++cnt;
                }
                else p[++r] = ++cnt;
            }
            else{
                int mex = query(l, n - 1);
                if(mex > cnt + 1){
                    while(cnt + 1 != mex) p[++r] = ++cnt;
                    p[--l] = ++cnt;
                }
                else p[--l] = ++cnt;
            }
        }
        return p;
    }
    vector<int> solve_C(int n){
        vector<int> p(n), vis(n);
        int p0 = find1(0, n - 1, 0);
        p[p0] = 0, vis[0] = 1; int l = p0, r = p0, mex = 1;
        set<int> s;
        while(l != 0 || r != n - 1){
            int cur = query(0, r);
            if(cur > mex){
                int pos = find2(0, r, mex); int nxt = query(pos, r);
                p[pos] = mex, vis[mex] = 1;
                for(int i = l - 1; i > pos; i--) s.insert(i);
                l = pos;
                vector<int> del; if(!s.size()){mex = nxt; continue;}
                for(int v : s){
                    if(mex == nxt - 1) break;
                    del.push_back(v), p[v] = ++mex;
                } mex = nxt;
                for(int v : del) s.erase(v);
            }
            else{
                int pos = find1(l, n - 1, mex); int nxt = query(l, pos);
                p[pos] = mex, vis[mex] = 1;
                for(int i = r + 1; i < pos; i++) s.insert(i);
                r = pos;
                vector<int> del; if(!s.size()){mex = nxt; continue;}
                for(int v : s){
                    if(mex == nxt - 1) break;
                    del.push_back(v), p[v] = ++mex;
                } mex = nxt;
                for(int v : del) s.erase(v);
            }
        }
        return p;
    }
}

vector<int> solve(int n){
    vector<int> p(n), vis(n);
    int p0 = find1(0, n - 1, 0);
    p[p0] = 0, vis[0] = 1;
    int l = p0, r = p0, mex = 1, cnt = 0;
    set<int> s;
    while(l != 0 || r != n - 1){
        int id = rnd() % 2;
        int cur = (id == 0) ? query(0, r) : query(l, n - 1);

        auto go_l = [&](){
            int pos, nxt;

            int B = min((int)sqrt(l), 3), st = l - 1;
            if(cnt <= 200){
                for(int i = l - 1; i >= B; i -= B)
                    if(query(i - B, r) != mex){st = i; break;}
            }
            if(st == l - 1) cnt++;
            for(int i = st; i >= 0; i--){
                nxt = query(i, r);
                if(nxt != mex){pos = i; break;}
            }
            p[pos] = mex, vis[mex] = 1;
            for(int i = l - 1; i > pos; i--) s.insert(i);
            l = pos;
            vector<int> del; if(!s.size()){mex = nxt; return ;}
            for(int v : s){
                if(mex == nxt - 1) break;
                del.push_back(v), p[v] = ++mex;
            } mex = nxt;
            for(int v : del) s.erase(v);
        };

        auto go_r = [&](){
            int pos, nxt;

            int B = min((int)sqrt(n - r), 3), st = r + 1;
            if(cnt <= 200){
                for(int i = r + 1; i + B <= n; i += B)
                    if(query(l, i + B - 1) != mex){st = i; break;}
            }
            if(st == r + 1) cnt++;
            for(int i = st; i <= n - 1; i++){
                nxt = query(l, i);
                if(nxt != mex){pos = i; break;}
            }
            p[pos] = mex, vis[mex] = 1;
            for(int i = r + 1; i < pos; i++) s.insert(i);
            r = pos;
            vector<int> del; if(!s.size()){mex = nxt; return ;}
            for(int v : s){
                if(mex == nxt - 1) break;
                del.push_back(v), p[v] = ++mex;
            } mex = nxt;
            for(int v : del) s.erase(v);
        };

        if(cur > mex){
            if(id == 0) go_l();
            else go_r();
        }
        else{
            if(id == 0) go_r();
            else go_l();
        }
    }
    return p;
}

vector<int> perm(int n){
    if(cid == 9 || cid == 10) return Special::solve_A(n);
    if(cid == 11 || cid == 12) return Special::solve_B(n);
    if(cid == 13 || cid == 14) return Special::solve_C(n);
    return solve(n);
}