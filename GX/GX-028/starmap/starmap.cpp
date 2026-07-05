#include<bits/stdc++.h>
#include "perm.h"
using namespace std;//oh no wo buhui xie jiao hu ti QAQ
//time limit 6s .?666
long long c,t,nw,lstnw,res[110][30010],q[30010],l,r,mid,spa,fin;
std::vector<int> perm(int n) {
    vector<int> id[30010],ans;
    bool app[30010]={false};
    l=0,r=n-1;
    fin=0;
    for(int i=0;i<=100;i++){
        for(int j=0;j<=100;j++){
            res[i][j]=-1;
        }
    }
    for(int i=0;i<=n;i++){
        q[i]=-1;
    }
    //if(spa=1){
        r=l;
    //}
    /*while(l<r){
        mid=(l+r)/2;
        if([l][mid]==-1){
            res[l][mid]=query(l,mid);
        }
        if(res[mid+1][r]==-1){
            res[mid+1][r]=query(mid+1,r);
        }
        if(res[l][mid]!=0){
            r=mid;
        }
        else{
            l=mid+1;
        }
    }*/
    q[l]=0;
    app[0]=1;
    nw=l;
    fin++;
    for(int i=l+1;i<=n-1;i++){
        if(res[l][i]==-1){
            res[l][i]=query(l,i);
        }
        if(res[l][i]!=nw){
            q[i]=nw;
            app[nw]=1;

        }
    }
    return std::vector<int>;
}

void init(int c, int t) {
    freopen("perm.in","r",stdin);
    freopen("perm.out","w",stdout);
    cin>>c>>t;
    if(c==9||c==10){
        spa=1;
    }
    while(t--){
        std::vector<int> perm(int n);

    }
    return;
}

