#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int id;
void init(int c, int t) {
    id = c;
    return;
}

int p[30005];
map<pair<int,int>,int> mp;
vector<int> kong;
std::vector<int> perm(int n){
    for(int i = 0; i < n; i++) p[i] = -1;
    mp.clear();
    int l = 0,r = n-1;
    if(id == 9 || id == 10){
        l = r = 0;
    }else{
        while(l <= r){
            int mid = (l + r) >> 1;
            int tmp = query(l,mid);
            if(tmp != 0) mp[make_pair(l,mid)] = tmp,r = mid - 1;
            else l = mid + 1;
        }
    }
    p[l] = 0;
    r = l;
    int pos0 = l;
    int lstcall = 0;
    for(int i = 1; i < n; i++){
        if(lstcall > i) p[kong[kong.size()-1]] = i,kong.pop_back();
        else{
            int yl = l,yr = r;
            bool ok = 0;
            int opt = mp[make_pair(l,n-1)];
            if(opt == 0) opt = query(l,n-1),mp[make_pair(l,n-1)] = opt;
            if(opt > i){
                while(r != n-1){
                    r++; lstcall = mp[make_pair(l,r)];
                    if(lstcall == 0) lstcall = query(l,r),mp[make_pair(l,r)] = lstcall;
                    if(lstcall > i) {p[r] = i; ok = 1; break;}
                    else kong.push_back(r);
                }
            }else{
                while(l != 0){
                    l--; lstcall = mp[make_pair(l,r)];
                    if(lstcall == 0) lstcall = query(l,r),mp[make_pair(l,r)] = lstcall;
                    if(lstcall > i) {p[l] = i; ok = 1; break;}
                    else kong.push_back(l);
                }
            }
        }
    }
    vector<int> ans;
    for(int i = 0; i < n; i++) ans.push_back(p[i]);
    return ans;
}
