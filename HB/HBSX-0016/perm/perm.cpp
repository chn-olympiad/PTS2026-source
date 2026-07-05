#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
mt19937 rnd(std::chrono::high_resolution_clock::now().time_since_epoch().count());
#define N 30005

int Tid,Tcnt,failcnt,wincnt,seed;
vector<int>res;
set<int>st;

void init(int c,int t){
    Tid=c,Tcnt=t;return;
}

inline void ins(int pl,int x){
    res[pl]=x,st.erase(pl);
}

inline int G(int l,int r){
    return std::uniform_int_distribution<int>(l,r)(rnd);
}

void planL_faster(int R,int now,int n){//l=0,m=n
    for(;now<n;){
        int delta=min(n-R-1,3);
        int ret=query(0,R+delta);
        if(ret<=now){R+=delta;continue;}
        for(;delta;delta--){
            int x=delta==1?ret:query(0,R+1);
            if(x<=now){R+=1;continue;}
            ins(R+1,now),R++,now++;
            for(;now<x;now++) ins(*st.begin(),now);
        }
    }
}

void planL(int R,int now,int n){//l=0,m=n
    for(;now<n;){
        int ret=query(0,R+1);
        if(ret<=now){R++;continue;}
        ins(R+1,now),R++,now++;
        for(;now<ret;now++) ins(*st.begin(),now);
    }
}

void planR_faster(int L,int now,int n){//l=0,m=n
    for(;now<n;){
        int delta=min(L,3);
        int ret=query(L-delta,n-1);
        if(ret<=now){L-=delta;continue;}
        for(;delta;delta--){
            int x=delta==1?ret:query(L-1,n-1);
            if(x<=now){L--;continue;}
            ins(L-1,now),L--,now++;
            for(;now<x;now++) ins(*st.rbegin(),now);
        }
    }
}

void planR(int L,int now,int n){//r=n-1
    for(;now<n;){
        int ret=query(L-1,n-1);
        if(ret<=now){L--;continue;}
        ins(L-1,now),L--,now++;
        for(;now<ret;now++) ins(*st.rbegin(),now);
    }
}

int find_zero(int n){
    int l=0,r=n-1;
    while(l<r){
        int mid=(l+r)>>1;
        if(query(l,mid)>0) r=mid;
        else l=mid+1;
    }
    return l;
}

void toR(int &L,int &R,int &now,int n){
    int x;
    for(x=query(L,R+1);x<=now;){
        R++;
        if(R>=n-1) break;
        x=query(L,R+1);
    }
    if(x>now){
        ins(R+1,now),R++,now++;
        for(;now<x;now++){
            auto it=st.lower_bound(L);
            ins(*it,now);
        } 
    }
}

void toL(int &L,int &R,int &now,int n){
    int x;
    for(x=query(L-1,R);x<=now;){
        L--;
        if(L<=0) break;
        x=query(L-1,R);
    }
    if(x>now){
        ins(L-1,now),L--,now++;
        for(;now<x;now++){
            auto it=st.lower_bound(L);
            ins(*it,now);
        } 
    }
}

int RBL(){//random_based_on_learning
    int x=G(1,wincnt+failcnt);
    if(x<=wincnt) return 2;
    return 1;
}

void toL_faster(int &L,int &R,int &now,int n,int ret){
    int x,delta=min(RBL(),L),y;
    for(x=query(L-delta,R);x<=now;){
        L-=delta;
        if(delta==2) wincnt+=seed+G(-3,4);
        else wincnt+=G(0,4);
        if(L<=0) break;
        delta=min(RBL(),L),x=query(L-delta,R);
    }
    if(delta==2&&L>0) failcnt+=seed+G(-3,20);
    if(delta==2){
        y=query(L-1,R);
        if(y<=now) L--;
        else{
            ins(L-1,now),L--,now++;
            for(;now<y;now++){
                auto it=st.lower_bound(L);
                ins(*it,now);
            } 
        }
    }
    if(x>now){
        ins(L-1,now),L--,now++;
        for(;now<x;now++){
            auto it=st.lower_bound(L);
            ins(*it,now);
        } 
    }
}

void toR_faster(int &L,int &R,int &now,int n,int ret){
    int x,delta=min(RBL(),n-R-1),y;
    for(x=query(L,R+delta);x<=now;){
        R+=delta;
        if(delta==2) wincnt+=seed+G(-3,4);
        else wincnt+=G(0,4);
        if(R>=n-1) break;
        delta=min(RBL(),n-R-1),x=query(L,R+delta);
    }
    if(delta==2&&R<n-1) failcnt+=seed+G(-3,20);
    if(delta==2){
        y=query(L,R+1);
        if(y<=now) R++;
        else{
            ins(R+1,now),R++,now++;
            for(;now<y;now++){
                auto it=st.lower_bound(L);
                ins(*it,now);
            } 
        }
    }
    if(x>now){
        ins(R+1,now),R++,now++;
        for(;now<x;now++){
            auto it=st.lower_bound(L);
            ins(*it,now);
        } 
    }
}

void subtask0(int n){//E(m)=1.75n+eps,can solve testid=1,2,3
    int L=find_zero(n),R=L,now=1;ins(L,0);
    for(int ret,x,y;now<n;){
        if(L==0){planL_faster(R,now,n);break;}
        if(R==n-1){planR_faster(L,now,n);break;}
        int op=rnd()&1;
        if(op){
            ret=query(0,R);
            // if(ret>now){
            //     R++;
            //     while(L>0&&ret>now) toL_faster(L,R,now,n,ret);//win!
            //     if(now>ret) ins(R,ret);
            // }
            // // else{
            // //     ret=query(L,n-1),L--;
            // //     while(R<n-1&&ret>now) toR_faster(L,R,now,n,ret);
            // //     if(now>ret) ins(L,ret);
            // // } 
            // else toR_faster(L,R,now,n,ret);
            while(L>0&&ret>now) toL_faster(L,R,now,n,ret);//win!
            if(ret<=now) toR_faster(L,R,now,n,ret);
        } 
        else{
            ret=query(L,n-1);
            // if(ret>now){
            //     L--;
            //     while(R<n-1&&ret>now) toR_faster(L,R,now,n,ret);
            //     if(now>ret) ins(L,ret);
            // }
            // // else{
            // //     ret=query(0,R),R++;
            // //     while(L>0&&ret>now) toL_faster(L,R,now,n,ret);
            // //     if(now>ret) ins(R,ret);
            // // } 
            // else toL_faster(L,R,now,n);
            while(R<n-1&&ret>now) toR_faster(L,R,now,n,ret);
            if(ret<=now) toL_faster(L,R,now,n,ret);
        } 
    }
}

void subtaskA(int n){
    ins(0,0),planL_faster(0,1,n);
}

void subtaskB(int n){

}

std::vector<int>perm(int n){
    failcnt=500,wincnt=700,seed=G(9,20);
    res.clear(),res.resize(n),st.clear();
    for(int i=0;i<n;i++) st.insert(i);
    if(Tid==11||Tid==12) failcnt=1000,wincnt=300;
    if(Tid==9||Tid==10) subtaskA(n);
    // else if(Tid==11||Tid==12) subtaskB(n);
    else subtask0(n);
    // cerr<<failcnt<<' '<<wincnt<<endl;
    return res;
}