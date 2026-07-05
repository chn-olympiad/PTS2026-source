#include "perm.h"
#include <bits/stdc++.h>

void init(int c, int t) {
    return;
}

std::vector<int> perm(int n) {
    int lt, rt;
    std::vector<int> a(n, -1);
    int l = -1, r = n - 1;
    while (l + 1 < r) {
        int mid = (l + r) / 2;
        if (query(0, mid) > 0)
            r = mid;
        else
            l = mid;
    }
    a[r] = 0, lt = rt = r;
    int qr = query(lt, rt);
    for (int i = 1; i < n; i++) {
        if (qr > i) {
            // free
            for (int j = lt; j <= rt; j++)
                if (a[j] == -1) {
                    a[j] = i;
                    break;
                }
        } else if (query(lt, n - 1) > i) {
            // right
            int l = rt, r = n - 1;
            while (l + 1 < r) {
                int mid = (l + r) / 2;
                if (query(lt, mid) > i)
                    r = mid;
                else    
                    l = mid;
            }
            a[r] = i, rt = r;
            qr = query(lt, rt);
        } else {
            // left
            int l = 0, r = lt;
            while (l + 1 < r) {
                int mid = (l + r) / 2;
                if (query(mid, rt) > i)
                    l = mid;
                else
                    r = mid;
            }
            a[l] = i, lt = l;
            qr = query(lt, rt);
        }
    }
    return a;
}