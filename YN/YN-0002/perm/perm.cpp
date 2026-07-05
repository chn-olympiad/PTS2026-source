#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=30020,Inf=1e8;
bool use[N];
int a[N],id,xz[N];
void init(int c, int t) {
    id=c;
    return;
}
vector <int> vt;
vector<int> perm(int n){
    vt.clear();
    for(int i=0;i<=n-1;i++) use[i]=0,xz[i]=-1;
    int lst=n,pos=0,tot=n-1,bhl=-1,bhr=-1;
    for(int i=1;i<n;i++){
        int qt=query(i,n-1);
        if(qt<lst){
            use[qt]=1;
            if(bhl==-1) bhl=i;
            if(bhl==i-1) bhl++;
            a[i-1]=qt,xz[i-1]=-1,xz[i]=qt;
            lst=qt;
        }else xz[i]=lst;
        if(qt==0){
            pos=i-1;
            break;
        }
    }
    lst=n;
    for(int i=n-2;i>=pos;i--){
        int qt=query(0,i);
        if(qt<lst){
            use[qt]=1;
            if(bhr==-1) bhr=i;
            if(bhr==i+1) bhr--;
            a[i+1]=qt;xz[i+1]=-1,xz[i]=qt;
            lst=qt;
        }else if(i!=pos) xz[i]=lst;
    }
    while(1){
        while(tot>0){
            if(use[tot]) tot--;
            else break;
        }
        if(tot==0) break;
        if((xz[bhl]>xz[bhr]||bhr<=pos)&&bhl<pos){
            a[bhl]=tot;use[tot]=1;
            while(1){
                bhl++;
                if(xz[bhl]>=0) break;
            }
        }else{
            a[bhr]=tot;use[tot]=1;
            while(1){
                bhr--;
                if(xz[bhr]>=0) break;
            }
        }
    }
    for(int i=0;i<n;i++){
        vt.push_back(a[i]);
    }
    return vt;
}
//lsy help me get 100pts
