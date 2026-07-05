#include "perm.h"

const int N = 3e4 + 5;
int ysz, T;
bool vis[N];
void init(int c, int t){
    ysz = c, T = t;
    return;
}
std::vector <int> perm(int n){
    std::vector <int> ans(n);
    for(int i = 0; i < n; i++) vis[i] = ans[i] = 0;
    if(ysz <= 3){
        int posz = 0;
        for(int i = 0; i < n; i++){
            int tmp = query(i, i);
            //cout << tmp << '\n';
            if(tmp){
                posz = i;
                break;
            }
        }
        ans[posz] = 1, vis[0] = 1;
        int l = posz, r = posz, lst = 0;
        while(l > 0 || r < n - 1){
            int tmp, di = 0;
            if(r < n - 1) tmp = query(0, r);
            else tmp = n;
            if(tmp == lst + 1) di = 1;
            if(di){
                for(int i = r + 1; i < n; i++){
                    int v;
                    if(l != 0 || i != n - 1) v = query(l, i);
                    else v = n;
                    if(v > lst + 1){
                        ans[i] = lst + 1, vis[lst + 1] = 1;
                        for(int j = i - 1, k = lst + 2; j > l && k < v; ){
                            if(ans[j]){
                                j--;
                                continue;
                            }
                            ans[j] = k, vis[k] = 1, j--, k++;
                        }
                        lst = v - 1, r = i;
                        break;
                    }
                }
            }
            else{
                for(int i = l - 1; i >= 0; i--){
                    int v;
                    if(i != 0 || r != n - 1) v = query(i, r);
                    else v = n;
                    if(v > lst + 1){
                        ans[i] = lst + 1, vis[lst + 1] = 1;
                        for(int j = i + 1, k = lst + 2; j < r && k < v; ){
                            if(ans[j]){
                                j++;
                                continue;
                            }
                            ans[j] = k, vis[k] = 1, j++, k++;
                        }
                        lst = v - 1, l = i;
                        break;
                    }
                }
            }
        }
        for(int i = 0, j = 0; i < n; i++){
            if(ans[i]) continue;
            while(j < n && vis[j]) j++;
            ans[i] = j, vis[j] = 1;
        }
        ans[posz] = 0;
        return ans;
    }
    else if(ysz <= 8 || ysz >= 11){
        int posz = 0;
        for(int i = 0; i < n; i++){
            int tmp = query(i, i);
            //cout << tmp << '\n';
            if(tmp){
                posz = i;
                break;
            }
        }
        ans[posz] = 1, vis[0] = 1;
        int l = posz, r = posz, lst = 0;
        while(l > 0 || r < n - 1){
            int tmp, di = 0;
            if(r < n - 1) tmp = query(0, r);
            else tmp = n;
            if(tmp == lst + 1) di = 1;
            if(di){
                int LL = r + 1, RR = n - 1, mid, res = -1, tmp;
                while(LL <= RR){
                    mid = ((RR - LL) >> 1) + LL;
                    int v;
                    if(l != 0 || mid != n - 1) v = query(l, mid);
                    else v = n;
                    if(v > lst + 1) res = mid, RR = mid - 1, tmp = v;
                    else LL = mid + 1;
                }
                ans[res] = lst + 1, vis[lst + 1] = 1;
                for(int j = res - 1, k = lst + 2; j > l && k < tmp; ){
                    if(ans[j]){
                        j--;
                        continue;
                    }
                    ans[j] = k, vis[k] = 1, j--, k++;
                }
                lst = tmp - 1, r = res;
            }
            else{
                int LL = 0, RR = l - 1, mid, res = -1, tmp;
                while(LL <= RR){
                    mid = ((RR - LL) >> 1) + LL;
                    int v;
                    if(mid != 0 || r != n - 1) v = query(mid, r);
                    else v = n;
                    if(v > lst + 1) res = mid, tmp = v, LL = mid + 1;
                    else RR = mid - 1;
                }
                ans[res] = lst + 1, vis[lst + 1] = 1;
                for(int j = res + 1, k = lst + 2; j < r && k < tmp; ){
                    if(ans[j]){
                        j++;
                        continue;
                    }
                    ans[j] = k, vis[k] = 1, j++, k++;
                }
                lst = tmp - 1, l = res;
            }
        }
        for(int i = 0, j = 0; i < n; i++){
            if(ans[i]) continue;
            while(j < n && vis[j]) j++;
            ans[i] = j, vis[j] = 1;
        }
        ans[posz] = 0;
        return ans;
    }
    if(ysz == 9 || ysz == 10){
        int posz = 0;
        ans[posz] = 1, vis[0] = 1;
        int l = posz, r = posz, lst = 0;
        while(l > 0 || r < n - 1){
            int tmp, di = 0;
            if(r < n - 1) tmp = query(0, r);
            else tmp = n;
            if(tmp == lst + 1) di = 1;
            if(di){
                int LL = r + 1, RR = n - 1, mid, res = -1, tmp;
                while(LL <= RR){
                    mid = ((RR - LL) >> 1) + LL;
                    int v;
                    if(l != 0 || mid != n - 1) v = query(l, mid);
                    else v = n;
                    if(v > lst + 1) res = mid, RR = mid - 1, tmp = v;
                    else LL = mid + 1;
                }
                ans[res] = lst + 1, vis[lst + 1] = 1;
                for(int j = res - 1, k = lst + 2; j > l && k < tmp; ){
                    if(ans[j]){
                        j--;
                        continue;
                    }
                    ans[j] = k, vis[k] = 1, j--, k++;
                }
                lst = tmp - 1, r = res;
            }
            else{
                int LL = 0, RR = l - 1, mid, res = -1, tmp;
                while(LL <= RR){
                    mid = ((RR - LL) >> 1) + LL;
                    int v;
                    if(mid != 0 || r != n - 1) v = query(mid, r);
                    else v = n;
                    if(v > lst + 1) res = mid, tmp = v, l = mid + 1;
                    else r = mid - 1;
                }
                ans[res] = lst + 1, vis[lst + 1] = 1;
                for(int j = res + 1, k = lst + 2; j < r && k < tmp; ){
                    if(ans[j]){
                        j++;
                        continue;
                    }
                    ans[j] = k, vis[k] = 1, j++, k++;
                }
                lst = tmp - 1, l = res;
            }
        }
        for(int i = 0, j = 0; i < n; i++){
            if(ans[i]) continue;
            while(j < n && vis[j]) j++;
            ans[i] = j, vis[j] = 1;
        }
        ans[posz] = 0;
        return ans;
    }
    return ans;
}

//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
