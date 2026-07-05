#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

int C;

void init(int c, int t){
    C = c;
    return;
}

int query(int l, int r);

const int N = 3e4 + 12;

vector<pair<int, int> > vec;

int fa[N];
int fnd(int x){
    if(x == fa[x]) return x;
    return fa[x] = fnd(fa[x]);
}

bool Cmp(pair<int, int> a, pair<int, int> b){
    return a.second < b.second;
}

std::vector<int> perm(int n){ vec.clear();
    vector<int> res(n, 0);
    int lst = n, pos = n - 1, st = 0;
    for(int i = 0; i <= n; i ++) fa[i] = i;
    for(int i = 0; i < n - 1; i ++){
        int x = query(i + 1, n - 1);
        if(!x){
            res[i] = 0; pos = i; break;
        }else{
            if(x != lst){
                res[i] = x; fa[x] = fnd(x + 1); lst = x;
            }else{
                vec.push_back({i, lst});
            }
        }
    }
    lst = n;
    for(int i = n - 1; i > pos; i --){
        int x = query(0, i - 1);
        if(x != lst){
            res[i] = x; fa[x] = fnd(x + 1); lst = x;
        }else{
            vec.push_back({i, lst});
        }
    }
    sort(vec.begin(), vec.end(), Cmp);
    for(auto i : vec){
        int x = fnd(i.second + 1);
        res[i.first] = x; fa[x] = fnd(x + 1);
    }
    return res;
}