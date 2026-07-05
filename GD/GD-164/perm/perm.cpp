#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N = 32000;
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
void init(int c, int t) {
    return;
}
int flag[N], result[N], checked[N], usd[N], ans, nn;
int transfer(int x){
    if(x >= ans && x < nn) return x;
    if(x >= nn) return ans + nn - x - 1;
    return ans - x + nn - 1;
}
void find(int l, int r, int lst){
    int mid = (l + r) >> 1, qm = (mid < nn ? query(ans, mid) : query(transfer(mid), nn - 1));
    if(l == r){
        //cout << "ENDFIELD:" << l << ' ' << r << ' ' << qm << ' ' << lst << '\n';
        return flag[l] = (qm != lst ? qm : 0), void();
    }
    //cout << "BINARY:" << l << ' ' << r << ' ' << qm << ' ' << lst << '\n';
    if(qm != lst) find(l, mid, lst);
    find(mid + 1, r, qm);
}
std::vector<int> perm(int n) {
    vector<int> v;
    memset(checked, 0, sizeof(checked));
    memset(result, 0, sizeof(result));
    memset(flag, 0, sizeof(flag));
    memset(usd, 0, sizeof(usd));
    int l = 0, r = n - 1, mid;
    ans = n - 1, nn = n;
    while(l <= r){
        mid = (l + r) >> 1;
        if(query(l, mid) == 0) l = mid + 1;
        else r = mid - 1, ans = mid;
    }
    find(ans, ans + n - 1, 1);
    int lst = 1, lstp = ans;
    for(int i = ans; i < n + ans; i++) checked[flag[i]] = 1;
    deque<int> unchecked;
    for(int i = 0; i < n; i++) if(!checked[i]) unchecked.push_back(i);
    usd[0] = 1;
    for(int i = 0; i < n; i++) flag[i] = flag[transfer(i)];
    for(int i = ans + 1; i < n + ans; i++) if(flag[i]) {
        int repair = lst + 1;
        result[i] = lst, lst = flag[i];
        usd[result[i]] = 1;
        for(int j = lstp + 1; j < i; j++){
            while(repair < lst){
                if(!usd[repair]) result[j] = repair, usd[result[j]] = 1;
                repair++;
                if(result[j]) break;
            }
            if(!result[j]){
                while(usd[unchecked[0]]) unchecked.pop_front();
                result[j] = unchecked[0], usd[result[j]] = 1, unchecked.pop_front();
            }
        }
        lstp = i;
    }
    for(int i = 0; i < n; i++) result[i] = result[transfer(i)];
    for(int i = 0; i < n; i++) v.push_back(result[i]);
    return v;
}
//4, 2, 5, 3, 0, 1