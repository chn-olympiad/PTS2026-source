#include<bits/stdc++.h>
#include "perm.h"
using namespace std;

map<pair<int, int>, int> rem;
map<pair<int, int>, bool> isRem;

int my_query(int l, int r) {
    pair<int, int> tmp(l, r);
    int query_result;
    if(isRem[tmp]) query_result = rem[tmp];
    else {
        isRem[tmp] = true;
        rem[tmp] = query_result = query(l, r);
    }
    return query_result;
}

void my_insert(pair<int, int> &current_pivot, pair<int, int> v, vector<int> &ret, vector<bool> &isConfirm) {
    for(int i = current_pivot.first, j = v.first; i < current_pivot.second && j < v.second; i++) {
        if(ret[i] != -1) continue;
        isConfirm[j] = true;
        ret[i] = j;
        j++; 
    }
}

int find(pair<int, int> &current_pivot, int &n, int obj) {
    if(obj == 0) {
        int l = 0, r = n;
        while(l != r - 1) {
            int mid = (l + r) / 2;
            if(my_query(l, mid - 1) != 0) r = mid;
            else l = mid; 
        }
        return l;
    }
    else {
        int l, r;
        char find_direction;
        if(current_pivot.first == 0) l = current_pivot.second, r = n, find_direction = 'R';
        else if(current_pivot.second == n) l = 0, r = current_pivot.first, find_direction = 'L';
        else {
            if(my_query(0, current_pivot.second - 1) != obj) l = 0, r = current_pivot.first, find_direction = 'L';
            else l = current_pivot.second, r = n, find_direction = 'R';
        }
        while(l != r - 1) {
            int mid = (l + r) / 2;
            if(find_direction == 'L') {
                if(my_query(mid, current_pivot.second - 1) != obj) l = mid;
                else r = mid;
            }
            if(find_direction == 'R') {
                if(my_query(current_pivot.first, mid - 1) != obj) r = mid;
                else l = mid;
            }
        }
        return l;
    }
}

void init(int c, int t) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    return ;
}

vector<int> perm(int n) {
    isRem.clear(), rem.clear();
    vector<int> ret(n, -1);
    vector<bool> isConfirm(n, false);
    pair<int, int> current_pivot;
    int idx0 = find(current_pivot, n, 0); 
    ret[idx0] = 0, isConfirm[0] = true;
    current_pivot.first = idx0, current_pivot.second = idx0 + 1;
    int lst = 1;
    while(1) {
        int k = my_query(current_pivot.first, current_pivot.second - 1);
        my_insert(current_pivot, make_pair(lst + 1, k), ret, isConfirm);
        if(k == n) break;
        int idxk = find(current_pivot, n, k);
        ret[idxk] = k, isConfirm[k] = true;
        if(idxk < current_pivot.first) current_pivot.first = idxk;
        else if(idxk >= current_pivot.second) current_pivot.second = idxk + 1;
        lst = k;
    }
    for(int i = 0, j = 0; i < n, j < n; i++) {
        while(j < n && isConfirm[j]) j++;
        if(ret[i] == -1) {
            ret[i] = j;
            isConfirm[j] = true;
        }
    }
    return ret;
}