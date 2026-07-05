#include "perm.h"

void init(int c, int t) {
    return;
}
const int N = 3e4 + 5;
int n, l[N], r[N], pre[N], suf[N], pos[N];
std::vector < int > a, val;
bool vis[N], f[N], fpre[N], fsuf[N];
int mymin(int a, int b){
    return (a < b ? a : b);
}
int mymax(int a, int b){
    return (a > b ? a : b);
}
int getpre(int x){
    if (fpre[x]){
        return pre[x];
    }
    fpre[x] = true;
    return pre[x] = query(0, x);
}
int getsuf(int x){
    if (fsuf[x]){
        return suf[x];
    }
    fsuf[x] = true;
    return suf[x] = query(x, n - 1);
}
int getnxt_pre(int i){
    int ls = i + 1, rs = n - 1;
    while (ls < rs){
        int mid = (ls + rs + 1) >> 1;
        if (getpre(mid) == getpre(i)){
            ls = mid;
        }
        else{
            rs = mid - 1;
        }
    }
    return ls;
}
int getnxt_suf(int i){
    int ls = i + 1, rs = n - 1;
    while (ls < rs){
        int mid = (ls + rs + 1) >> 1;
        if (getsuf(mid) == getsuf(i)){
            ls = mid;
        }
        else{
            rs = mid - 1;
        }
    }
    return ls;
}
std::vector <int> perm(int m){
    n = m;
    int sval = query(1, n - 1);
    if (!sval){
        a.resize(n);
        val.clear();
        for (int i = 0; i < n; i++){
            vis[i] = false, f[i] = false;
        }
        int lstnum = n, lstid = 0, cur = 0;
        for (int i = 1; i < n; i++){
            int num = 0;
            if (i == 1){
                num = sval;
            }
            else{
                num = query(i, n - 1);
            }
            if (num != lstnum){
                a[i - 1] = num, f[i - 1] = true;
                vis[num] = true;
                lstnum = num;
            }
            else if (num && i == n - 1){
                a[i] = 0, f[i] = true;
                vis[0] = true;
                lstnum = 0;
            }
            if (!num){
                cur = i;
                break;
            }
        }
        if (cur && cur < n - 1){
            lstnum = query(0, cur - 1);
            for (int i = cur; i < n; i++){
                int num = 0;
                if (i == n - 1){
                    num = n;
                }
                else{
                    num = query(0, i);
                }
                if (num != lstnum){
                    a[i] = lstnum, f[i] = true;
                    vis[lstnum] = true;
                    lstnum = num;
                }
            }
        }
        for (int i = n - 1; i >= 0; i--){
            if (!vis[i]){
                val.push_back(i);
            }
        }
        for (int i = 0; i < n; i++){
            if (!f[i]){
                a[i] = val.back();
                val.pop_back();
            }
        }
        return a;
    }
    else{
        a.resize(n);
        for (int i = 0; i < n; i++){
            vis[i] = f[i] = false;
            l[i] = 0, r[i] = n - 1;
            fpre[i] = fsuf[i] = false;
        }
        fpre[n - 1] = true, pre[n - 1] = n;
        fsuf[0] = true, suf[0] = n;
        fsuf[1] = true, suf[1] = sval;
        for (int i = 0; i < n; i = getnxt_pre(i)){
            pre[i] = getpre(i);
        }
        for (int i = 0; i < n; i = getnxt_suf(i)){
            suf[i] = getsuf(i);
        }
        for (int i = 0; i < n; i++){
            if (!fpre[i]){
                pre[i] = pre[i - 1];
            }
            if (!fsuf[i]){
                suf[i] = suf[i - 1];
            }
        }
        for (int i = 1; i < n; i++){
            if (pre[i] != pre[i - 1]){
                vis[pre[i - 1]] = true;
                l[pre[i - 1]] = r[pre[i - 1]] = i;
                f[i] = true;
                for (int j = pre[i - 1] + 1; j <= pre[i] - 1; j++){
                    r[j] = mymin(r[j], i - 1);
                }
            }
        }
        for (int i = n - 2; i >= 0; i--){
            if (suf[i] != suf[i + 1]){
                vis[suf[i + 1]] = true;
                l[suf[i + 1]] = r[suf[i + 1]] = i;
                f[i] = true;
                for (int j = suf[i + 1] + 1; j <= suf[i] - 1; j++){
                    l[j] = mymax(l[j], i + 1);
                }
            }
        }
        int cur = 0;
        while (f[cur]){
            cur++;
        }
        for (int i = 0; i < n; i++){
            if (vis[i]){
                a[l[i]] = i;
            }
            else{
                if (cur >= l[i]){
                    a[cur] = i;
                    f[cur] = true;
                }
                else{
                    int id = l[i];
                    while (f[id]){
                        id++;
                    }
                    a[id] = i;
                    f[id] = true;
                }
            }
            while (f[cur]){
                cur++;
            }
        }
        return a;
    }
}