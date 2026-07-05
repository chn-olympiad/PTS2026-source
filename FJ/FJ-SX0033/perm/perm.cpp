#include "perm.h"
const int N = 3e4 + 5;
int C;
void init(int c, int t) {
    C = c;
    return;
}
int f[N],pre = 0;
int find(int x){if (x == f[x]) return x; return f[x] = find(f[x]);}
void merge(int x,int y){
    int fx = find(x),fy = find(y);
    if (fx == fy) return ;
    f[fx] = fy;
}
int serchR(int L,int R,int val,int n){
    if (R == n - 1) return -1;
    int l = R + 1,r = n - 1,p = 0,siz = 1;
    //int tmp = query(L,n - 1);
    //if (tmp <= val) return -1;
    /*if (n <= 100){
        while (l <= r){
            int mid = l + r >> 1;
            tmp = query(L,mid);
            if (tmp <= val) l = mid + 1;
            else r = mid - 1,p = mid,pre = tmp;
        } return p;
    }*/
    p = R;
    for (siz = 1;p + siz <= n - 1 && query(L,p + siz) <= val; siz *= 2) p += siz;
    siz /= 2;
    for (;siz >= 1;siz /= 2){
        if (p + siz > n - 1) continue;
        if (query(L,p + siz) <= val) p += siz;
    } return p + 1;
    /*for (int i = R + 1;i < n;++i){
        pre = query(L,i);
        if (pre > val) return i;
    } return -1;*/
}
int serchL(int L,int R,int val,int n){
    if (L == 0) return -1;
    int l = 0,r = L - 1,p = 0,siz = 1;
    //int tmp = query(0,R);
   // if (tmp <= val) return -1;
    /*if (n <= 100){
        while (l <= r){
            int mid = l + r >> 1;
            tmp = query(mid,R);
            if (tmp <= val) r = mid - 1;
            else l = mid + 1,p = mid,pre = tmp;
        } return p;
    }*/
    p = L;
    for (siz = 1;p - siz >= 0 && query(p - siz,R) <= val; siz *= 2) p -= siz;
    siz /= 2;
    for (;siz >= 1;siz /= 2){
        if (p - siz < 0) continue;
        if (query(p - siz,R) <= val) p -= siz;
    } return p - 1;
    /*for (int i = L - 1;i >= 0;--i){
        pre = query(i,R);
        if (pre > val) return i;
    } return -1;*/
}
int vall[N],valr[N];
std::vector<int> perm(int n) {
    std::vector<int> ans(n);
    for (int i = 0;i <= n;++i) f[i] = i,vall[i] = -1,valr[i] = -1;

    int posz;
    if (C == 9 || C == 10) posz = 0;
    else posz = serchR(0,-1,0,n);
    int l = posz,r = posz; merge(l,l + 1); ans[posz] = 0;
    pre = 1;
    int flag = 1,cnt = 1;
    for (int i = 1;i < n;++i){
        if (flag == 0 && r - l + 1 > i) pre = query(l,r);
        if (pre > i){
            int pos = find(l); ans[pos] = i;
            merge(pos,pos + 1); flag = 1;
            continue;
        }
        int pos = 0;
        if (l == 0) pos = serchR(l,r,i,n);
        else if (r == n - 1){
            pos = serchL(l,r,i,n);
        } else {
            if (vall[r] == -1 && valr[l] == -1){
                if (i & 1) vall[r] = query(0,r);
                else valr[l] = query(l,n - 1);
            }
            if (vall[r] != -1){
                if (vall[r] <= i) pos = serchR(l,r,i,n);
                else pos = serchL(l,r,i,n);
            } else if (valr[l] != -1){
                if (valr[l] <= i) pos = serchL(l,r,i,n);
                else pos = serchR(l,r,i,n);
            }
        }
        ans[pos] = i; merge(pos,pos + 1);
        l = std::min(l,pos); r = std::max(r,pos);
        flag = 0;
    }
    return ans;
}
