#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N = 3e4 + 5;
int a[N], pre[N], nxt[N], CZR;
void init (int c, int t){
    CZR = c;
    return ;
}
vector<int> perm (int n){
    vector<int> v;
    int l = - 1, r = - 1, lp = 0, rp = n - 1, tmp = - 1, maxn = - 1, minn = 100000000;
    nxt[30001] = 0, pre[0] = 30001, nxt[n - 1] = 30002, pre[30002] = n - 1, a[0] = - 1;
    for (int i = 1; i < n; ++ i) a[i] = - 1, pre[i] = i - 1, nxt[i - 1] = i;
    while (lp <= rp){
        int mid = lp + rp >> 1, CXM = query(0, mid);
        if (CXM > 0){
            tmp = mid, rp = mid - 1;
        } else{
            lp = mid + 1;
        }
    }
    a[tmp] = 0, l = r = tmp, maxn = 1;
    pre[nxt[tmp]] = pre[tmp];
    nxt[pre[tmp]] = nxt[tmp];
    pre[tmp] = nxt[tmp] = - 1;
    for (int i = 1; i < n; ++ i){
        if (maxn > i){
            int WXH = 0;
            if (l == 0) WXH = nxt[30001];
            else WXH = nxt[l - 1];
            a[WXH] = i;
            nxt[pre[WXH]] = nxt[WXH];
            pre[nxt[WXH]] = pre[WXH];
            pre[WXH] = nxt[WXH] = - 1;
        } else{
            if (CZR > 10){
                bool f = 0;
                lp = r + 1, rp = n - 1, tmp = - 1, minn = 100000000;
                while (lp <= rp){
                    int mid = lp + rp >> 1, CXM = query(l, mid);
                    if (CXM > i){
                        tmp = mid, rp = mid - 1, minn = min(minn, CXM);
                    } else{
                        lp = mid + 1;
                    }
                }
                if (tmp != - 1){
                    nxt[pre[tmp]] = nxt[tmp];
                    pre[nxt[tmp]] = pre[tmp];
                    pre[tmp] = nxt[tmp] = - 1;
                    a[tmp] = i, r = tmp, maxn = max(maxn, minn);
                    continue;
                }
                lp = 0, rp = l - 1, tmp = - 1, minn = 100000000;
                while (lp <= rp){
                    int mid = lp + rp >> 1, CXM = query(mid, r);
                    if (CXM > i){
                        tmp = mid, lp = mid + 1, minn = min(minn, CXM);
                    } else{
                        rp = mid - 1;
                    }
                }
                nxt[pre[tmp]] = nxt[tmp];
                pre[nxt[tmp]] = pre[tmp];
                pre[tmp] = nxt[tmp] = - 1;
                a[tmp] = i, l = tmp, maxn = max(maxn, minn);
            } else{
                if (CZR == 9 || CZR == 10){
                    for (int j = r + 1; j < n; ++ j){
                        int CXM = query(l, j);
                        if (CXM > i){
                            a[j] = i, r = j, maxn = CXM;
                            nxt[pre[j]] = nxt[j];
                            pre[nxt[j]] = pre[j];
                            pre[j] = nxt[j] = - 1;
                            break;
                        }
                    }
                }else if (query(l, n - 1) > i){
                    for (int j = r + 1; j < n; ++ j){
                        int CXM = query(l, j);
                        if (CXM > i){
                            a[j] = i, r = j, maxn = CXM;
                            nxt[pre[j]] = nxt[j];
                            pre[nxt[j]] = pre[j];
                            pre[j] = nxt[j] = - 1;
                            break;
                        }
                    }
                } else{
                    for (int j = l - 1; j >= 0; -- j){
                        int CXM = query(j, r);
                        if (CXM > i){
                            a[j] = i, l = j, maxn = CXM;
                            nxt[pre[j]] = nxt[j];
                            pre[nxt[j]] = pre[j];
                            pre[j] = nxt[j] = - 1;
                            break;
                        }
                    }
                }
            }
        }
    }
    for (int i = 0; i < n; ++ i){
        v.push_back(a[i]);
    }
    return v;
}
