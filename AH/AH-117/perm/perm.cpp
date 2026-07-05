#include "perm.h"
#include<bits/stdc++.h>
int a[30005],fa[30005];
void init(int c,int t){
    return;
}
int findfa(int now){
    return fa[now] == now?now:fa[now] = findfa(fa[now]);
}
std::vector<int> perm(int n){
    for(int i = 1;i<=n;i++){
        fa[i] = i;
    }
//    if(C<=3){
        int l,r;
        l = 0;
        r = n-1;
        while(l<r){
            int mid;
            mid = (l+r)/2;
            if(query(l,mid)){
                r = mid;
            }else{
                l = mid+1;
            }
        }
        a[l] = 0;
        fa[l] = l+1;
        int lst;
        lst = -1;
        for(int i = 1;i<n;i++){
            if(lst>i){
                int j = l;
                for(;lst>i;i++){
                    j = findfa(j);
                    a[j] = i;
                    fa[j] = j+1;
                }
                i--;
            }else{
                if(r-l+1<=i){
                    if(l){
                        lst = query(l-1,r);
                        if(lst>i){
                            a[--l] = i;
                            fa[l] = l+1;
                            continue;
                        }
                    }
                    if(r<n-1){
                        lst = query(l,r+1);
                        if(lst>i){
                            a[++r] = i;
                            fa[r] = r+1;
                            continue;
                        }
                    }
                }
                if(query(0,r)>i){
                    int ll,rr;
                    ll = 0;
                    rr = l-1;
                    while(ll<rr){
                        int mid;
                        mid = (ll+rr+1)/2;
                        lst = query(mid,r);
                        if(lst>i){
                            ll = mid;
                        }else{
                            rr = mid-1;
                        }
                    }
                    if(lst<=i){
                        lst = query(ll,r);
                    }
                    l = ll;
                    a[l] = i;
                    fa[l] = l+1;
                }else{
                    int ll,rr;
                    ll = r+1;
                    rr = n-1;
                    while(ll<rr){
                        int mid;
                        mid = (ll+rr)/2;
                        lst = query(l,mid);
                        if(lst>i){
                            rr = mid;
                        }else{
                            ll = mid+1;
                        }
                    }
                    if(lst<=i){
                        lst = query(l,rr);
                    }
                    r = rr;
                    a[r] = i;
                    fa[r] = r+1;
                }
            }
        }
        std::vector<int>ve;
        for(int i = 0;i<n;i++){
            ve.push_back(a[i]);
        }
        return ve;
 //   }
}
