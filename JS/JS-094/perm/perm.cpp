
#include <bits/stdc++.h>
#include "perm.h"

void init(int c,int t){
    return;
}
std::vector<int> perm(int n){
    int x;//where is 0
    int ans[30005],a[30005];
    bool p[30005];
    for (int i=0;i<n;i++){
        p[i]=ans[i+1]=a[i+1]=0;
    }
    ans[0]=ans[n+1]=n;
    for (int i=0;i<n;i++){
        if (i==n-1){
            p[0]=1;
            x=n-1;
            break;
        }
        ans[i+1]=query(i+1,n-1);
        if (ans[i+1]!=ans[i]){
            p[ans[i+1]]=1;
        }
        if (ans[i+1]==0){
            x=i;
            break;
        }
    }
    for (int i=n-1;i>x;i--){
        ans[i+1]=query(0,i-1);
        if (ans[i+1]!=ans[i+2]){
            p[ans[i+1]]=1;
        }
    }
    std::vector<int> anst;
    int l=0,r=n-1;
    int t;
    //std::cout<<ans[3]<<' '<<ans[2]<<'\n';
    for (t=n-1;t>=0;){
        while (p[t]) t--;
        if (ans[l+1]>ans[r+1]){
            for (;ans[l+2]==ans[l+1];l++){//std::cout<<l<<' ';
                a[l+2]=t;
                p[t]=1;
                t--;
                while (p[t]&&t>0) t--;
            }
            //a[l+1]=ans[l+1];
            l++;
        }
        else{
            for (;ans[r]==ans[r+1];r--){//std::cout<<r<<' ';
                a[r]=t;
                p[t]=1;
                t--;
                while (p[t]&&t>0) t--;
            }
            //a[r+1]=ans[r+1];
            r--;
        }
    }
    for (int i=1;i<=n;i++){
        if (!a[i]) a[i]=ans[i];
    }
    for (int i=0;i<n;i++) anst.push_back(a[i+1]);
    //for (int i=0;i<n;i++) std::cout<<anst[i]<<' ';
    return anst;
}

//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
