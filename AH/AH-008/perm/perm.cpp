#include "perm.h"
#include <bits/stdc++.h>

using namespace std;

const int N = 30005;

int a[N], b[N], pos[N], l[N], r[N];
bool vis[N];
struct Node {
    int l, r, id;
};

void init(int c, int t) {
    return;
}
vector<int> perm(int n) {
    vector<int> ans;
    memset(pos, -1, sizeof(pos));
    memset(vis, 0, sizeof(vis));
    memset(l, 0, sizeof(l));
    memset(r, 0, sizeof(r));
    ans.resize(n);
    for (int i = 0; i < n; i++) {
        a[i] = query(0, i);
    }
    for (int i = n - 1; i >= 0; i--) {
        b[i] = query(i, n - 1);
    }
    // for (int i = 0; i < n; i++) {
    //     printf("%d ", a[i]);
    // }
    // printf("\n");
    // for (int i = 0; i < n; i++) {
    //     printf("%d ", b[i]);
    // }
    // printf("\n");
    int now = 0;
    for (int i = 0; i < n; i++) {
        if (a[i] > now) {
            pos[now++] = i;
            while (now < a[i]) r[now++] = i;
        }
    }
    now = 0;
    for (int i = n - 1; i >= 0; i--) {
        if (b[i] > now) {
            // printf("##: %d\n",now);
            pos[now++] = i;
            // printf("!@: %d\n", pos[now - 1]);
            while (now < b[i]) l[now++] = i;
        }
    }
    // for (int i = 0; i < n; i++) {
    //     printf("%d ", pos[i]);
    // }
    // printf("\n");
    // for (int i = 0; i < n; i++) {
    //     printf("%d %d\n", l[i], r[i]);
    // }
    vector<Node> vec;
    for (int i = 0; i < n; i++) {
        if (pos[i] == -1) {
            vec.push_back({l[i], r[i], i});
        } else {
            // printf("(%d %d)\n", pos[i], i);
            ans[pos[i]] = i;
            vis[pos[i]] = 1;
        }
    }
    queue<int> q;
    int l = -1, r;
    for (int i = 0; i < vec.size(); i++) {
        int x = vec[i].l, y = vec[i].r;
        if (l == -1) {
            l = x, r = x - 1;
        }
        while (l > x) {
            --l;
            if (!vis[l]) q.push(l);
        }
        while (r < y) {
            ++r;
            if (!vis[r]) q.push(r);
        }
        ans[q.front()] = vec[i].id;
        q.pop();
    }
    // for (int x : ans) printf("%d ", x);
    // printf("\n");
    return ans;
}