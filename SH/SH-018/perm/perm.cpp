#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c,int t){

    return;
}

const int N = 3e4+10;
int pos0, a[N], pos[N];
bool usd[N];
queue<int> sk;
int nowr, resr[N];
int nowl, resl[N];

std::vector<int> perm(int n){
    for(int i = 1; i <= n; i++) a[i] = usd[i] = resr[i] = resl[i] = 0;
    nowr = n-1;
    nowl = 2;
    resr[n] = n;
    while(true){
        if(nowr == 1){
            pos0 = 1;
            resr[1] = 1;
            break;
        }
        resr[nowr] = query(1-1,nowr-1);
        if(resr[nowr] == 0){
            pos0 = nowr+1;
            break;
        }
        --nowr;
    }
    resl[1] = n;
    for(nowl; nowl <= pos0; ++nowl){
        resl[nowl] = query(nowl-1,n-1);
    }
    a[pos0] = 0;
    for(int i = pos0-1; i >= 1; i--){
        if(resl[i] != resl[i+1]){
            a[i] = resl[i+1];
            usd[a[i]] = 1;
            pos[a[i]] = i;
        }
    }
    for(int i = pos0+1; i <= n; i++){
        if(resr[i] != resr[i-1]){
            a[i] = resr[i-1];
            usd[a[i]] = 1;
            pos[a[i]] = i;
        }
    }
    nowl = pos0-1;
    nowr = pos0+1;
    for(int i = 1; i < n; i++){
        if(usd[i] != 1){
            int u = sk.front();
            sk.pop();
            a[u] = i;
        } else {
            if(pos[i] < pos0){
                while(nowl > pos[i]){
                    sk.push(nowl);
                    --nowl;
                }
                --nowl;
            } else {
                while(nowr < pos[i]){
                    sk.push(nowr);
                    ++nowr;
                }
                ++nowr;
            }
        }
    }
    vector<int> res;
    for(int i = 1; i <= n; i++) res.push_back(a[i]);
    return res;
}