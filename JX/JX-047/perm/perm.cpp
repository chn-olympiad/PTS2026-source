
#include<bits/stdc++.h>
#include "perm.h"
void init(int c,int t){
    return;
}
std::vector<int> perm(int n){
    int t;
    for(int i=0;i<n;i++){
        if(query(i,i)==1){
            t=i;
        }
    }
    int s[80100];
    std::vector<int> p;
    s[t]=0;
    int l=t,r=t,w=1;
    while(l>0 && r<n-1){
        int u=query(l-1,r);
        int e=query(l,r+1);
        if(u==w+1){
            s[l-1]=w;
            l--;
        }
        else{
            s[r+1]=w;
            r++;
        }
        w++;
    }
    if(l!=0){
        for(int i=l-1;i>=0;i--){
            s[i]=w;
            w++;
        }
    }
    else if(r!=n-1){
        for(int i=r+1;i<n;i++){
            s[i]=w;
            w++;
        }
    }
    for(int i=0;i<n;i++){
        p.push_back(s[i]);
    }
    return p;
}
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
