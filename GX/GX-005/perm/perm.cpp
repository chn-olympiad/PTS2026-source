#include "perm.h"
#include<bits/stdc++.h>

using namespace std;

int cn,tn;

void init(int c, int t) {
    cn=c;
    tn=t;
    return;
}

std::vector<int> perm(int n) {
    std::vector<int> ans(n);
    std::vector<int> visited(n);

    if(cn==9 || cn==10){
        ans[0]=0;
        int ret;
        for(int i=n-2;i>=0;i--){
            ret = query(0,i);
            if(visited[ret]==0){
                ans[i+1] = ret;
                visited[ret]=1;
            }else{
                for(int j=ret;j<n;j++){
                    if(visited[j]==0){
                        ans[i+1]=j;
                        visited[j]=1;
                        break;
                    }
                }
            }
        }
        return ans;
    }
    if(cn==11||cn==12){
        int res;
        int l,r,mid;
        l=0;
        r=n-1;
        while(l<r){
            mid = (l+r)/2;
            res = query(l,mid);
            if(res==0){
                l=mid+1;
            }else{
                r=mid;
            }
        }
        r=l;
        mid = l;
        ans[mid]=0;
        visited[0]=1;
        int need = 1;
        if(mid > n-mid){
            r++;
            for(r;r<n && l>0;r=r){
                res = query(l,r);
                if(res==need){
                    l--;
                    ans[l]=need;
                    visited[need]=1;
                }else{
                    ans[r]=need;
                    visited[need]=1;
                    r++;
                }
                need++;
            }
            if(l==0){
                for(r;r<n;r++){
                    ans[r]=need;
                    need++;
                }
            }else{
                l--;
                for(l;l>=0;l--){
                    ans[l] = need;
                    need++;
                }
            }
        }else{
            l--;
            for(l;l>=0&&r<n;l=l){
                res = query(l,r);
                if(res==need){
                    r++;
                    ans[r]=need;
                    visited[need]=1;
                }else{
                    ans[l]=need;
                    visited[need]=1;
                    l--;
                }
                need++;
            }
            if(r==n){
                for(l;l>=0;l--){
                    ans[l] = need;
                    need++;
                }
            }else{
                r++;
                for(r;r<n;r++){
                    ans[r] = need;
                    need++;
                }
            }
        }
        return ans;
    }

    int gap = 1;
    int res;
    for(int i=0;i<n/2;i++){
        res = query(gap,n-1);
        if(visited[res]==0){
            ans[gap-1]=res;
            visited[res]=1;
        }else{
            for(int j=res;j<n;j++){
                if(visited[j]==0){
                    ans[gap-1]=j;
                    visited[j]=1;
                    break;
                }
            }
        }

        res = query(0,n-1-gap);
        if(visited[res]==0){
            ans[n-gap]=res;
            visited[res]=1;
        }else{
            for(int j=res;j<n;j++){
                if(visited[j]==0){
                    ans[n-gap]=j;
                    visited[j]=1;
                    break;
                }
            }
        }
        gap++;
    }

    return ans;
}
