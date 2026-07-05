#include "perm.h"
#include <bits/stdc++.h>

using namespace std;

const int N = 3e4 + 10;

int c, t;
pair<int, int> fw[N];

void init (int C, int T) {
    c = C;
    return ;
}

std::vector<int> perm (int n) {
    int l = 0, r = n - 1, p0 = 0;
    vector<int> res(n);
    if (c == 9 || c == 10)
        p0 = 0;
    else {
        while (l <= r) {
            int mid = l + r >> 1;
            if (query(0, mid))
                r = mid - 1, p0 = mid;
            else
                l = mid + 1;
        }
    }
    if (c == 11 || c == 12) {
        l = r = p0;
        int num = 1;
        res[p0] = 0;
        while (l > 0 && r < n - 1) {
            int tmp = query(max(l - 2, 0), r);
            if (tmp == num)
                res[++r] = num++;
            else if (tmp == num + 1)
                res[--l] = num++, res[++r] = num++;
            else
                res[--l] = num++, res[--l] = num++;
        }
        while (l > 0)
            res[--l] = num++;
        while (r < n - 1)
            res[++r] = num++;
    }
    else {
        int L = p0, R = p0, num = 1;
        set<int> st;
        for (int i = 0; i < n; i++)
            st.insert(i);
        fw[0] = {p0, p0};
        while (L > 0 && R < n - 1) {
            if (query(0, R) > num) {
                int tmp = query(L - 1, R);
                while (tmp == num) {
                    L--;
                    tmp = query(L - 1, R);
                }
                L--;
                fw[num] = {L, L};
                for (int i = num + 1; i < tmp; i++)
                    fw[i] = {L + 1, R - 1};
                num = tmp;
            }
            else {
                int tmp = query(L, R + 1);
                while (tmp == num) {
                    R++;
                    tmp = query(L, R + 1);
                }
                R++;
                fw[num] = {R, R};
                for (int i = num + 1; i < tmp; i++)
                    fw[i] = {L + 1, R - 1};
                num = tmp;
            }
        }
        while (L > 0) {
            int tmp = query(L - 1, R);
            while (tmp == num) {
                L--;
                tmp = query(L - 1, R);
            }
            L--;
            fw[num] = {L, L};
            for (int i = num + 1; i < tmp; i++)
                fw[i] = {L + 1, R - 1};
            num = tmp;
        }
        while (R < n - 1) {
            int tmp = query(L, R + 1);
            while (tmp == num) {
                R++;
                tmp = query(L, R + 1);
            }
            R++;
            fw[num] = {R, R};
            for (int i = num + 1; i < tmp; i++)
                fw[i] = {L + 1, R - 1};
            num = tmp;
        }
        for (int i = 0; i < n; i++) {
            int plc = *st.lower_bound(fw[i].first);
            res[plc] = i;
            st.erase(plc);
        }
    }
    return res;
}