#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int cc,tt;
void init(int c, int t){
    cc = c,tt = t;
}
// bool operator > (pair <pair <int,int> ,int> a, pair <pair <int,int> ,int> b){
//     if(a.first.first == b.first.first){
//         return a.first.second < b.first.second;
//     }
//     return a.first.first < b.first.first;
// }
struct node{
    int x,y,i;
};
vector <int> perm(int n){
    vector <int> v(n);
    bitset <30009> b;
    int l0 = 0,r0 = n - 1,ll,rr;
    while(l0 < r0){
        int mid = l0 + r0 >> 1;
        if(query(l0,mid) > 0){
            r0 = mid;
        }
        else{
            l0 = mid + 1;
        }
    }
    v[l0] = 0,ll = l0,rr = r0;
    b[l0] = 1;
    for(int i = 1;i < n;i++){
        if(query(ll,rr) > i){
            // s.push_back((node){ll,rr,i});
            int j = ll + 1;
            for(;b[j];j++);
            b[j] = 1;
            v[j] = i;
            // cout << i << '\n';
        }
        else if(query(0,rr) > i){
            int l = 0,r = ll - 1;
            while(l < r){
                int mid = l + r + 1 >> 1;
                if(query(mid,rr) > i){
                    l = mid;
                }
                else{
                    r = mid - 1;
                }
            }
            v[l] = i;
            ll = l;
            b[l] = 1;
            // cout << "0000000000000\n";
        }
        else{
            int l = ll + 1,r = n - 1;
            while(l < r){
                int mid = l + r >> 1;
                if(query(ll,mid) > i){
                    r = mid;
                }
                else{
                    l = mid + 1;
                }
            }
            v[l] = i;
            rr = l;
            b[l] = 1;
            // cout << "11111111111111\n";
        }
        // cout << ll << ' ' << rr << '\n';
    }
    // sort(s.begin(),s.end(),[](node a,node b){
    //     if(a.x == b.x){
    //         return a.y < b.y;
    //     }
    //     return a.x < b.x;
    // });
    // for(auto x : s){
    //     int i = x.x;
    //     for(;b[i];i++);
    //     b[i] = 1;
    //     v[i] = x.i;
    // }
    return v;
}