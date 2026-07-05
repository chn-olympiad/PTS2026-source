#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

//set<int> s;
void init(int c, int t){
    return ;
}

bool cmp(pair<int, int> x, pair<int, int> y){
    return x.first > y.first;
}

vector<int> perm(int n){
    vector<int> res;
    res.clear();
    vector<int> qwq;
    qwq.clear();
    vector<pair<int, int> > que;
    que.clear();
    vector<int> lst;
    lst.clear();
    vector<int> vis;
    vis.clear();

    for(int i = 0; i < n; i++){
        res.push_back(n);
        qwq.push_back(n);
        vis.push_back(0);
    }

    int l = 0, r = n - 1, nw = n;
    int x = query(l + 1, r), y = query(l, r - 1);
    for(int i = 1; i <= n && l < r; i++){
        //cout << "solving " << l << " " << r << " " << nw << " " << x << " " << y << "\n";
        if(x < y){
            if(y >= nw){
                qwq[r] = nw;
            } else {
                nw = y;
                res[r] = y;
            }
            r--;
            if(l < r) y = query(l, r - 1);
        } else {
            if(x >= nw){
                qwq[l] = nw;
            } else {
                nw = x;
                res[l] = x;
            }
            l++;
            if(l < r) x = query(l + 1, r);
        }
    }
    res[l] = 0;

    for(int i = 0; i < n; i++){
        if(res[i] == n) que.push_back(make_pair(qwq[i], i));
        else vis[res[i]] = 1;
    }
    sort(que.begin(), que.end(), cmp);

    //cout << "que:\n";
    //for(auto it : que) cout << it.first << " " << it.second << "\n";

    for(int i = n - 1; i >= 0; i--) if(!vis[i]) lst.push_back(i);

    int i = 0;
    for(auto it : que){
//        if(lst[i] < it.first){
//            cout << "!!!!!!!!!!!\n";
//        }
        res[it.second] = lst[i];
        i++;
    }

    return res;
}

