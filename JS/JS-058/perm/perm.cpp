#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
std::vector<int> perm(int n){
    vector<int>a;
    for(int i=0;i<n;i++)a.push_back(-1);
    queue<int>q;
    int nw=-1;
    for(int i=20;i>=0;i--){
        if(nw+(1<<i)>=n)continue;
        if(query(0,nw+(1<<i))==0)nw+=1<<i;
    }
    nw++;a[nw]=0;
    int l=nw,r=nw,nq=1;
    for(int i=1;i<n;i++){
        if(i<nq){
            a[q.front()]=i;
            q.pop();
            continue;
        }
        int opt=0;
        if(l==0)opt=1;
        else if(r==n-1)opt=0;
        else if(query(0,r)>nq)opt=0;
        else opt=1;
        if(opt==0){
            for(l--;l>=0;l--){
                int qq=query(l,r);
                if(qq>nq){
                    a[l]=i;nq=qq;
                    break;
                }
                else q.push(l);
            }
        }
        else{
            for(r++;r<n;r++){
                int qq=query(l,r);
                if(qq>nq){
                    a[r]=i;nq=qq;
                    break;
                }
                else q.push(r);
            }
        }
    }
    return a;
}
void init(int c,int t){
    return;
}

