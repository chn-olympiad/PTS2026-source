#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

int C;

void init(int c, int t) {
    C = c;
    return;
}

// int q;

int que(int l, int r){
    // q++;
    return query(l, r);
}

int zero, len;

const int N = 3e4;

void find_zero(){
    int l = 0, r = len - 1;
    while (l < r){
        int mid = (l + r)>>1;
        if (que(l, mid) > 0) r = mid;
        else l = mid + 1;
    }
    zero = l;
}

int ans[N];
int knowl, knowr;
int cur;
bool vis[N];
queue<int> em;

int qrange(int k){
    if (k < knowl) return que(k, knowr);
    else return que(knowl, k);
}

void findit(int k, int i, int tp){
    cur = qrange(i);
    if (tp){
        for (int j = knowr + 1; j < i; j++)
            em.push(j);
        knowr = i;
    } else {
        for (int j = i + 1; j < knowl; j++)
            em.push(j);
        knowl = i;
    }
    ans[i] = k;
    vis[k] = true;
    // int a = k + 1;
    for (int a = k + 1; a < cur; a++){
        // if (em.empty()) break;
        ans[em.front()] = a;
        vis[em.front()] = true;
        em.pop();
    }
    // for (int j = knowl; j <= knowr; j++){
    //     if (ans[j] == -1){
    //         if (a >= cur) break;
    //         ans[j] = a;
    //         vis[a] = true;
    //         a++;
    //         if (a >= cur) break;
    //     }
    // }
    // printf("find it: k = %d, i = %d, newcur = %d\n", k,i, cur);
    // printf("know: l=%d, r=%d\n", knowl, knowr);
}
// int findn;
void find(int k){
    // findn++;
    int l = 0, r = knowl - 1, ans = -1;
    while (l <= r){
        int mid = (l + r) >> 1;
        if (qrange(mid) > k) l = mid + 1, ans = mid;
        else r = mid - 1;
    }
    if (ans != -1){findit(k, ans, 0); return;}
    l = knowr + 1, r = len - 1;
    while (l <= r){
        int mid = (l + r) >> 1;
        if (qrange(mid) > k) r = mid - 1, ans = mid;
        else l = mid + 1;
    }
    findit(k, ans, 1);

}

void perm2(int n) {
    int cur = 1;
    int l = zero, r = zero;
    while (cur < n - 1){
        if (r < n - 1 && que(l, r + 1) == cur + 1){
            r++;
            ans[r] = cur;
        } else l--, ans[l] = cur;
        cur++;
    }
    if (l != 0) ans[0] = cur;
    else ans[n-1] = cur;
    // return std::vector<int>(ans, ans + n);
}

std::vector<int> perm(int n) {
    // findn = 0;
    while (!em.empty()) em.pop();
    memset(vis, 0, sizeof vis);
    for (int i = 0; i < n; i++) ans[i] = -1;
    len = n;
    // q = 0;
    find_zero();
    ans[zero] = 0;
    if (C == 11 || C == 12){
        perm2(n);
        return std::vector<int>(ans, ans + n);
    }
    ans[zero] = 0, knowl = knowr = zero, vis[0] = true;;
    cur = 1;
    while (cur < n) find(cur);
    for (int i = 0, j = 0; i < n; i++){
        if (ans[i] == -1){
            while (j < n && vis[j]) j++;
            if (j >= n) break;
            ans[i] = j;
            j++;
        }
    }
    // printf("findn %d", findn);

    // for (int i = 0; i < n; i++){
    //     printf("%d ", ans[i]);
    // }
    
    // printf("zero: %d\nop: %d\n", zero, q);
    return std::vector<int>(ans, ans + n);
}
