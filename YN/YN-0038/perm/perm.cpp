#include "perm.h"
using namespace std;
#define _for(i, a, b) for(int i = (a); i <= (b); ++i)
#define _rfo(i, a, b) for(int i = (a); i <= (b); --i)
#define FOR(i, a, b) for(int i = (a); i < (b); ++i)
bool tA, tB, tC;
void init(int c, int t){
    tA = 9 <= c && c <= 10, tB = 11 <= c && c <= 12, tC = 13 <= c && c <= 14;
}
int Find(int l, int r, int v, int L, int R){//[l,r] find val v(while [L,R]cover each number leq v)
    if(l == r) return l;
    if(l < L){
        int mid = l + r >> 1, q = query(mid + 1, R);
        return (q > v) ? Find(mid + 1, r, v, L, R) : Find(l, mid, v, L, R);
    }else{
        int mid = l + r >> 1, q = query(L, mid);
        return (q > v) ? Find(l, mid, v, L, R) : Find(mid + 1, r, v, L, R);
    }
}
using VI = vector<int>;
VI perm(int n){
    VI ans(n, -1);
    if(!tA && !tB && !tC){
        int l = 0, r = n - 1, p0;
        while(l <= r){
            int mid = l + r >> 1;
            if(query(l, mid)) r = mid - 1, p0 = mid;
            else l = mid + 1;
        }
        int L = p0, R = p0, res = 1;
        ans[p0] = 0;
        while(res < n){
            int qr1 = query(0, R), qr2 = query(L, n - 1);
            int mn = min(qr1, qr2);
            FOR(t, res, mn){
               _for(i, L, R) if(ans[i] == -1){
                    ans[i] = res;
                    break;
                }
                ++res;
            }
            if(qr1 > res && qr2 <= res){
                int np = Find(0, L - 1, res, L, R);
                ans[np] = res, L = np, ++res;
            }else if(qr1 <= res && qr2 > res){
                int np = Find(R + 1, n - 1, res, L, R);
                ans[np] = res, R = np, ++res;
            }
        }
    }else if(tA){
        int p0 = 0;/*
        int l = 0, r = n - 1;
        while(l <= r){
            int mid = l + r >> 1;
            if(query(l, mid)) r = mid - 1, p0 = mid;
            else l = mid + 1;
        }*/
        int L = p0, R = p0, res = 1;
        ans[p0] = 0;
        while(res < n){
            int qr1 = query(0, R), qr2 = query(L, n - 1), mn = min(qr1, qr2);
            FOR(t, res, mn){
               _for(i, L, R) if(ans[i] == -1){
                    ans[i] = res;
                    break;
                }
                ++res;
            }
            if(qr1 > res && qr2 <= res){
                int np = Find(0, L - 1, res, L, R);
                ans[np] = res, L = np, ++res;
            }else if(qr1 <= res && qr2 > res){
                int np = Find(R + 1, n - 1, res, L, R);
                ans[np] = res, R = np, ++res;
            }
        }
    }else if(tB){
        int l = 0, r = n - 1, p0;
        while(l <= r){
            int mid = l + r >> 1;
            if(query(l, mid)) r = mid - 1, p0 = mid;
            else l = mid + 1;
        }
        int L = p0, R = p0, res = 1, flag = 0;
        ans[p0] = n;
        while(res < n && !flag){
            if(!L){
                flag = 1;
                break;
            }else if(R == n - 1){
                flag = 2;
                break;
            }
            int qrl = query(L - 1, R);
            if(qrl > res) ans[--L] = res;
            else ans[++R] = res;
            ++res;
        }
        if(flag == 1) _for(i, R + 1, n - 1) ans[i] = res++;
        else if(flag == 2) _for(i, 0, L - 1) ans[i] = res++;
    }
    return ans;
}
