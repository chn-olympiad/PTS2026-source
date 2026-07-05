#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int n, f[15], p[15], d[15], q[15][15];
vector<int> v;
void dfs(int n, int step){
    if(step >= n){
        for(int i = 0; i < n; i++){
            for(int j = i; j < n; j++){
                for(int k = 0; k < n; k++){
                    d[k] = 0;
                }
                for(int k = i; k <= j; k++){
                    d[p[k]] = 1;
                }
                for(int k = 0; k <= n; k++){
                    if(!d[k]){
                        if(q[i][j] != k){
                            return;
                        }
                        break;
                    }
                }
            }
        }
        v.clear();
        for(int i = 0; i < n; i++){
            v.push_back(p[i]);
        }
        return;
    }
    for(int i = 0; i < n; i++){
        if(!f[i]){
            f[i] = 1, p[step] = i;
            dfs(n, step + 1);
            f[i] = 0;
        }
    }
}
void init(int c, int t){

}
std::vector<int> perm(int n){
    if(n <= 10){
        for(int i = 0; i < n; i++){
            for(int j = i; j < n; j++){
                q[i][j] = query(i, j);
            }
        }
        dfs(n, 0);
        return v;
    }
    for(int i = 0; i < n; i++){
        v.push_back(n);
    }
    int l = 0, r = n - 1, p0, p1;
    while(l != r){
        int mid = (l + r) >> 1;
        if(query(l, mid)){
            r = mid;
        }
        else{
            l = mid + 1;
        }
    }
    v[p0 = l] = 0;
    l = 0, r = p0 - 1;
    if(query(l, p0) == 1){
        l = p0 + 1, r = n - 1;
    }
    while(l != r){
        int mid = (l + r) >> 1;
        if(l > p0){
            if(query(p0, mid) == 1){
                l = mid + 1;
            }
            else{
                r = mid;
            }
        }
        else{
            if(query(mid, p0) == 1){
                r = mid - 1;
            }
            else{
                l = mid;
            }
        }
    }
    v[p1 = l] = 1;
    int pos = 2;
    while(pos != n){

    }
}
