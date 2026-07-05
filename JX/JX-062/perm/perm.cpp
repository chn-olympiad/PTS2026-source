#include "perm.h"
#include <bits/stdc++.h>

using namespace std;

bool baoli, tag;
bool tagA, tagB, tagC;

void init(int c, int t) {
    if (c <= 3) baoli = 1;
    if (c >= 4 && c <= 8) tag = 1;
    if (c >= 9 && c <= 10) tagA = 1;
    if (c >= 11 && c <= 12) tagB = 1;
    if (c >= 13 && c <= 14) tagC = 1;
    return;
}
std::vector<int> perm(int n) {
    vector <int> Ans(n + 5, -1);
    vector <pair<int, int> > duan(n + 5, {0, 0});
    bool vis[n + 5];
    for (int i = 0; i <= n; i++) vis[i] = 0;
    vector <int> Trueans;
    set <int> Emp;

    if (baoli) {
        int zero;
        for (int i = 1; i <= n; i++) if (query(i - 1, i - 1)) zero = i;
        Ans[zero] = 0;
        duan[0] = {zero, zero};
        vis[0] = 1;

        int minn, maxx;
        minn = maxx = zero;
        int lstres = 1;
        for (int i = 1; i <= n - 1; i++) {
            if (lstres > i) {
                duan[i] = {minn, maxx};
                continue;
            }
            int L = 1, R = minn - 1, pos = -1;
            int tmp;
            while (L <= R) {
                int mid = L + R >> 1;
                tmp = query(mid - 1, maxx - 1);
                if (tmp > i) pos = mid, L = mid + 1, lstres = tmp;
                else R = mid - 1;
            }
            if (pos != -1) {
                minn = min(minn, pos), maxx = max(maxx, pos);
                Ans[pos] = i;
                duan[i] = {minn, maxx};
                vis[i] = 1;
                continue;
            }
            L = maxx + 1, R = n, pos = -1;
            while (L <= R) {
                int mid = L + R >> 1;
                tmp = query(minn - 1, mid - 1);
                if (tmp > i) pos = mid, R = mid - 1, lstres = tmp;
                else L = mid + 1;
            }
            if (pos != -1) {
                minn = min(minn, pos), maxx = max(maxx, pos);
                Ans[pos] = i;
                duan[i] = {minn, maxx};
                vis[i] = 1;
                continue;
            }
        }
        
        for (int i = 0; i < n; i++) {
            if (!vis[i]) {
                for (int j = duan[i].first; j <= duan[i].second; j++)
                    if (Ans[j] == -1) {
                        Ans[j] = i;
                        break;
                    }
            }
        }
        for (int i = 1; i <= n; i++) Trueans.push_back(Ans[i]);
    }
    else {
        int zero;
        if (tagA) zero = 1;
        else {
            int L = 1, R = n;
            while (L <= R) {
                int mid = L + R >> 1;
                if (query(0, mid - 1)) zero = mid, R = mid - 1;
                else L = mid + 1;
            }
        }
        Ans[zero] = 0;
        vis[0] = 1;

        int L = zero, R = zero;
        int lstL = L, lstR = R;
        int nownum = 1;
        while (L > 1 || R < n) {
            if (L > 1) {
                L--;
                int X = query(L - 1, R - 1);
                if (X > nownum) {
                    Ans[L] = nownum;
                    if (Emp.find(L) != Emp.end()) Emp.erase(Emp.find(L));
                    lstL = L;
                    int Ano = query(lstL - 1, lstR - 1);
                    if (Ano > nownum + 1) {
                        for (int j = nownum + 1; j < Ano; j++) {
                            int pos = *Emp.lower_bound(lstL);
                            Ans[pos] = j;
                            Emp.erase(Emp.lower_bound(lstL));
                        }
                    }
                    L = lstL, R = lstR;
                    nownum = max(nownum, Ano);
                }
                else Emp.insert(L);
            }
            if (R < n) {
                R++;
                int X = query(L - 1, R - 1);
                if (X > nownum) {
                    Ans[R] = nownum;
                    if (Emp.find(R) != Emp.end()) Emp.erase(Emp.find(R));
                    lstR = R;
                    int Ano = query(lstL - 1, lstR - 1);
                    if (Ano > nownum + 1) {
                        for (int j = nownum + 1; j < Ano; j++) {
                            int pos = *Emp.lower_bound(lstL);
                            Ans[pos] = j;
                            Emp.erase(Emp.lower_bound(lstL));
                        }
                    }
                    L = lstL, R = lstR;
                    nownum = max(nownum, Ano);
                }
                else Emp.insert(R);
            }
        }

        for (int i = 1; i <= n; i++) Trueans.push_back(Ans[i]);
    }
    return Trueans;
}

/*
4 1
10
9 1 5 7 0 2 4 3 8 6
*/
// JXOI 2026 Day2 RK-- RP++!!!
// g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static