#include<bits/stdc++.h>
#include "perm.h"
using namespace std;//oh no wo buhui xie jiao hu ti QAQ
//wan dan la!
//zhi jie yuan di AFO le.
//huutsu do adarimaide,nanda ro?
//wu yu le,na wo hai neng shuo shen me ne?what can i say?
long long c,t,nw,lstnw,res[110][30010],q[30010],l,r,mid,spa,fin,spb,nl,nr,nwid,lstnwid;
std::vector<int> perm(int n) {
    std::vector<int> id[30010],ans;
    bool app[30010]={false};
    l=0,r=n-1;
    fin=0;
    ans.clear();
    for(int i=0;i<=100;i++){
        for(int j=0;j<=100;j++){
            res[i][j]=-1;
        }
    }
    for(int i=0;i<=n;i++){
        q[i]=-1;
    }
    if(spa==1){
        r=l;
    }
    while(l<r){
        mid=(l+r)/2;
        if(res[l][mid]==-1){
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
    }
    q[l]=0;
    app[0]=1;
    nw=l;
    fin++;
    if(spa==1){
        nw=1,lstnw=1;
        nwid=0;lstnwid=0;
        for(int i=1;i<=n-1;i++){
            res[0][i]=query(0,i);
            if(res[0][i]!=nw){
                q[i]=nw;
                lstnw=nw;
                nw=res[0][i];
                lstnwid=nwid;
                nwid=i;
                fin++;
                app[nw]=1;
                for(int j=lstnw+1,k=1;j<nw;j++){
                    while(q[k]!=-1&&k<=n-1) k++;
                    q[k]=j;
                    fin++;
                    app[j]=1;
                }
            }
        }
        if(fin!=n){
            for(int i=1,j=1;i<=n-1;i++){
                if(app[i]==0){
                    while(q[j]!=-1&&j<=n-1) j++;
                    app[i]=1;
                    q[j]=i;
                    fin++;
                }
            }
        }
        for(int i=0;i<=n-1;i++){
            ans.push_back(q[i]);
        }
        return ans;
    }
    if(spb==1){
        nl=l;
        nr=r;
        while(fin!=n){
            if(nr+1<=n-1) {
                nr++;
                res[nl][nr]=query(nl,nr);
                if(res[nl][nr]!=fin){
                    q[nr]=fin;
                    fin++;
                }
                else{
                    nr--;
                }
            }
            if(nl-1>=0){
                nl--;
                res[nl][nr]=query(nl,nr);
                if(res[nl][nr]!=fin){
                    q[nl]=fin;
                    fin++;
                }
                else{
                    nl++;
                }
            }
        }
        for(int i=0;i<=n-1;i++){
            ans.push_back(q[i]);
        }
        return ans;
    }
    for(int i=l+1;i<=n-1;i++){
        if(res[l][i]==-1){
            res[l][i]=query(l,i);
        }
        if(res[l][i]!=nw){
            q[i]=nw;
            app[nw]=1;
        }
    }
    return ans;
}

void init(int c, int t) {
    if(c==9||c==10){
        spa=1;
    }
    if(c==11||c==12){
        spb=1;
    }
    while(t--){
        std::vector<int> perm(int n);
    }
    return;
}
