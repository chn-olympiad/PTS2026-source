#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

unordered_map<long long, int> MYQUERYfrew;

void init(int c, int t) {
    return;
}

int MYQUERYfrheui(long long l, long long r){
    if (MYQUERYfrew.find((l << 30) | r) != MYQUERYfrew.end())
        return MYQUERYfrew[(l << 30) | r];
    return MYQUERYfrew[(l << 30) | r] = query(l, r);
}

int findr(int L, int l, int r, int x){
    while (l <= r){
        int mid = (l + r) >> 1;
        if (MYQUERYfrheui(L, mid) == x)
            l = mid + 1;
        else
            r = mid - 1;
    }
    return l;
}

int findl(int R, int l, int r, int x){
    while (r >= l){
        int mid = (l + r) >> 1;
        if (MYQUERYfrheui(mid, R) == x)
            r = mid - 1;
        else
            l = mid + 1;
    }
    return r;
}


vector<int> perm(int n) {
    MYQUERYfrew.clear();
    vector<int> ans(n);
    int p = 0;
    for (int i = 0; i < n; i++)
        if (MYQUERYfrheui(i, i) == 1){
            p = i;
            break;
        }
    int l = p, r = p, las = 1, llas = 0;
    queue<int> q;
    while (las < n){
        int i = findr(l, r + 1, n - 1, las);
        if (i != n){
            int x = MYQUERYfrheui(l, i);
            ans[i] = las, llas = las, las = x;
            for (int j = r + 1; j < i; j++)
                q.push(j);
            r = i;
            for (int j = llas + 1; j <= las - 1; j++)
                ans[q.front()] = j, q.pop();
        }
        else{
            int i = findl(r, 0, l - 1, las);
            int x = MYQUERYfrheui(i, r);
            ans[i] = las, llas = las, las = x;
            for (int j = i + 1; j < l; j++)
                q.push(j);
            l = i;
            for (int j = llas + 1; j <= las - 1; j++)
                ans[q.front()] = j, q.pop();
        }
    }
    return ans;
}
