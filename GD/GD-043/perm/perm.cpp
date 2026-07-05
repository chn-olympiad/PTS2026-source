#include<bits/stdc++.h>
#include "perm.h"
using namespace std;

const int N = 3e4 + 5;
int nn, my_ans[N], stk[N], st;
int typA, typB;
mt19937 rnd(time(0));

void init(int c, int t){
    if(9 <= c && c <= 10) typA = true;
    else typA = false;
    if(10 < c && c <= 12) typB = true;
    else typB = false;
}
int get_zero(int l, int r){
    if(l == r) return l;
    int mid = (l + r) / 2;
    if(query(l, mid)) return get_zero(l, mid);
    return get_zero(mid + 1, r);
}
void jumpL(int &val, int &l, int &r){
    if(typB) my_ans[--l] = val, ++val;
    else{
        int lst_l = l, lst_val = val;
        while(1){
            stk[++st] = --l;
            int res = query(l, r);
            if(res > val){
                val = res;
                for(int i = lst_val; i < val; ++i) my_ans[stk[st--]] = i;
                break;
            }
        }
    }
}
void jumpR(int &val, int &l, int &r){
    if(typB) my_ans[++r] = val, ++val;
    else{
        int lst_r = r, lst_val = val;
        while(1){
            stk[++st] = ++r;
            int res = query(l, r);
            if(res > val){
                val = res;
                for(int i = lst_val; i < val; ++i) my_ans[stk[st--]] = i;
                break;
            }
        }
    }
}
void calc(int l, int r){
    int val = 1;
    while(l > 0 || r < nn - 1){
        bool lr = false;
        if(r == nn - 1) lr = false;
        else if(l == 0) lr = true;
        else{
            if(rnd() % 2 == 0){
                if(query(0, r) > val) lr = false;
                else lr = true;
            }
            else{
                if(query(l, nn - 1) > val) lr = true;
                else lr = false;
            }
        }
        if(!lr) jumpL(val, l, r);
        else jumpR(val, l, r); 
    }
}
std::vector<int> perm(int n){
    nn = n;
    for(int i = 0; i < n; ++i) my_ans[i] = -1;
    
    int pos;
    if(typA) pos = 0;
    else pos = get_zero(0, n - 1);
    st = 0, my_ans[pos] = 0;
    calc(pos, pos);
    
    vector<int> Ans;
    for(int i = 0; i < n; ++i) Ans.push_back(my_ans[i]);
    return Ans;
}