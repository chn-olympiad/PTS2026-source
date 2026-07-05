#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=30105;
struct node{
    int l;
    int r;
    int d;
}res[N];
queue<int>q;
void init(int c, int t){
    return;
}
std::vector<int> perm(int n){
    vector<int>ret;ret.clear();
    for(int i=0;i<n;i++){
        ret.push_back(0);
    }
    int len=0,ql=0,qr=n-1,tp=1,now=n,pre=query(1,n-1);
    while(ql<qr){
        if(tp==0){
            int temp=query(ql+1,qr);
            if(temp<now){
                len++;res[len].l=ql;res[len].r=qr;res[len].d=now;
                if(temp<pre){
                    qr--;now=pre;pre=temp;tp=1;
                }
                else{
                    ql++;now=temp;
                }
            }
            else{
                ql++;now=temp;
            }
        }
        else{
            int temp=query(ql,qr-1);
            if(temp<now){
                len++;res[len].l=ql;res[len].r=qr;res[len].d=now;
                if(temp<pre){
                    ql++;now=pre;pre=temp;tp=0;
                }
                else{
                    qr--;now=temp;
                }
            }
            else{
                qr--;now=temp;
            }
        }
    }
    len++;res[len].l=ql;res[len].r=qr;res[len].d=1;
    for(int i=len;i>=2;i--){
        if(res[i].l==res[i-1].l){
            ret[res[i-1].r]=res[i].d;
            for(int j=res[i].r+1;j<res[i-1].r;j++){
                q.push(j);
            }
        }
        else{
            ret[res[i-1].l]=res[i].d;
            for(int j=res[i-1].l+1;j<res[i].l;j++){
                q.push(j);
            }
        }
        for(int j=res[i].d+1;j<res[i-1].d;j++){
            long long temp=q.front();ret[temp]=j;q.pop();
        }
    }
    return ret;
}
