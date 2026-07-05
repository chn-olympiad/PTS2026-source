#include<bits/stdc++.h>
#include "perm.h"
using namespace std;

const int maxn = 3e4;

void init(int c, int t){
        cin >> c >> t;
}

int ret[maxn];
int log2[maxn];

void solve(int l, int r, int now, int n){
        int flag = 0;
        flag = 0;
        for(int i = l - 1; i >= 0; i--){
            int temp = query(i, r);
            if(temp > now) {
                ret[i] = now;
                int tar = now;
                while(tar < temp - 1)
                    for(int k = i; k <= r; k++)
                        if(ret[k] == -1){ret[k] = ++tar;break;}
                now = temp;
                flag = 1;
                l = i;
                break;
            }
        }
        for(int i = r + 1; i < n; i++){
            int temp = query(l, i);
            if(temp > now){
                ret[i] = now;
                int tar = now;
                while(tar < temp - 1)
                    for(int k = l; k <= i; k++)
                        if(ret[k] == -1){ret[k] = ++tar;break;}
                now = temp;
                r = i;
                break;
            }
        }
        if(now < n - 1)
            solve(l, r, now, n);
    }

std::vector<int> perm(int n){
    for(int i = 0; i <= n; i++) ret[i] = -1;
    int l = 0, r = n - 1;
    while(l < r){
        int mid = ((l + r) >> 1);
        if(query(l, mid) != 0) r = mid;
        else l = mid + 1;
    }
    // printf("the position of zero is %d\n", l);
    ret[l] = 0;
    solve(l, l, 1, n);
    vector<int> ans;
    for(int i = 0; i < n; i++)
        ans.push_back(ret[i]);
    return ans;
}


