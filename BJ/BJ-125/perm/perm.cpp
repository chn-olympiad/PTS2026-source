#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c,int t){
    return;
}
set<int> tmp;
int ans[30005];
map<pair<int,int>,int> mp;
int query2(int l,int r){
    //cout << l << " " << r << "\n";
    if(mp.count({l,r})){
        return mp[{l,r}];
    }
    mp[{l,r}] = query(l,r);
    return mp[{l,r}];
}
vector<int> perm(int n) {
    mp.clear();
    mp[{0,n - 1}] = n;
    for(int i = 0;i < n;i++){
        tmp.insert(i);
    }
    memset(ans,0,sizeof(ans));
    int l = n - 1;
    int flagg = 0;
    while(l >= 0 && query2(0,l) > 0){
        l--;
    }
    l++;
    int r = l;
    ans[l] = 0;
    tmp.erase(l);
    //assert(query2(l,l) == 1);
    int mx = query2(0,l),mx2 = query2(l,n - 1);
    vector<int> anss;
    for(int i = 1;i < n;i++){
        if(mx > i && mx2 > i){
            set<int>::iterator it = tmp.lower_bound(l);
            assert(it != tmp.end());
            ans[*it] = i;
            tmp.erase(it);
            continue;
        }
        if(mx > i){
            while(l > 1 && query2(l - 2,n - 1) <= i){
                l -= 2;
            }
            while(1){
                l--;
                mx2 = query2(l,n - 1);
                if(mx2 > i){
                    break;
                }
            }
            tmp.erase(l);
            ans[l] = i;
        }else{
            //assert(query(l,n - 1) > i || query(0,r) > i);
            //assert(mx2 > i);
            while(r < n - 2 && query2(0,r + 2) <= i){
                r += 2;
            }
            while(1){
                r++;
                mx = query2(0,r);
                if(mx > i){
                    break;
                }
            }
            tmp.erase(r);
            ans[r] = i;
        }
    }
    for(int i = 0;i < n;i++){
        anss.push_back(ans[i]);
    }
    for(int i = 0;i < n;i++){
        //cout << anss[i] << " ";
    }
    return anss;
}
