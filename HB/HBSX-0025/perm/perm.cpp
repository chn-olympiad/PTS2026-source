#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int special_tag = 0;
void init(int c, int t){
    if(c >= 9 && c <= 10)special_tag = 1;
    if(c >= 11 && c <= 12)special_tag = 2;
}
int qry(int l, int r, int n){return query(max(0, l), min(n - 1, r));}
int get0(int n){
    if(special_tag == 1)return 0;
    int l = 0, r = n - 1, mid;
    while(l < r){
        mid = (l + r) >> 1;
        if(query(l, mid) > 0)r = mid;
        else l = mid + 1;
    }
    return l;
}
int pos[30001];
vector<int>a, tar;
queue<int>q;
vector<int>perm(int n){
    a.clear();
    tar.clear();
    for(int i = 0; i < n; i++)a.push_back(-1);
    int l, r, k, target = 1, wl, wr;
    l = r = pos[0] = get0(n);
    a[l] = 0;
    while(target < n){
        tar.push_back(target);
        if(special_tag == 2){
            if(l > 0 && (r >= n - 1 || qry(l - 1, r, n) > target)){
                a[--l] = target;
                pos[target] = l;
            }else{
                a[++r] = target;
                pos[target] = r;
            }
            target++;
            continue;
        }
        if(l <= 0 || (r < n - 1 && qry(0, r, n) <= target)){
            wl = 0;
            wr = 1;
        }else{
            wl = 1;
            wr = 0;
        }
        k = 1;
        while(1){
            if(qry(l - k * wl, r + k * wr, n) <= target){
                l -= k * wl;
                r += k * wr;
                k <<= 1;
            }else{
                while(1){
                    k >>= 1;
                    if(!k)break;
                    if(qry(l - k * wl, r + k * wr, n) <= target){
                        l -= k * wl;
                        r += k * wr;
                    }
                }
                if(wl){
                    a[--l] = target;
                    pos[target] = l;
                }else{
                    a[++r] = target;
                    pos[target] = r;
                }
                target = qry(l, r, n);
                break;
            }
        }
    }
    tar.push_back(n);
    l = r = pos[n] = pos[0];
    while(!q.empty())q.pop();
    for(int i = 0; i < tar.size(); i++){
        k = pos[tar[i]];
        if(k < l){
            for(int j = k + 1; j < l; j++)q.push(j);
            l = k;
        }else {
            for(int j = r + 1; j < k; j++)q.push(j);
            r = k;
        }
        if(i > 0){
            for(int j = tar[i - 1] + 1; j < tar[i]; j++){
                a[q.front()] = j;
                q.pop();
            }
        }
    }
    return a;
}
/*
1-3 100%(15pts)
4-8 70%(17.5pts)
9-10 50%(5pts)
11-12 75%(7.5pts)
13-14 100%(10pts)
15-20 40%(12pts)
Total: 67pts
*/
