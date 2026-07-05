#include "perm.h"

#include <bits/stdc++.h>
std::mt19937 rnd(std::chrono::system_clock::now().time_since_epoch().count());
const int N=3e4;
int cc=0,tp=0,em[N+5];
void init(int c, int t) {
    cc=c;
    return;
}
std::vector<int> perm(int n) {
    auto que=[&](int L,int R) -> int {
        if(L==0 && R==n-1) return n;
        else return query(L,R);
    };
    int l=0,r=n-1;
    if(cc>=9 && cc<=10) l=0, r=0;
    else{
        while(l<r){
            int mid=(l+r)>>1;
            if(que(l,mid)>=1) r=mid;
            else l=mid+1;
        }
    }
    std::vector<int> p(n,0);
    tp=0;
    p[l]=0; int k=0,nxt=-1; // 0: left    1: right
    if(cc>=11 && cc<=12){
        while(r-l+1!=n){
            if(l>0){
                int x=que(l-1,r);
                if(x>k+1){
                    --l;
                    p[l]=k+1;
                    ++k;
                }
                else{
                    ++r;
                    p[r]=k+1;
                    ++k;
                }
            }
            else{
                int x=que(l,r+1);
                if(x>k+1){
                    ++r;
                    p[r]=k+1;
                    ++k;
                }
                else{
                    --l;
                    p[l]=k+1;
                    ++k;
                }
            }
        }
        return p;
    }
    while(r-l+1!=n){
        if(r==n-1 || nxt==0 || (nxt!=1 && l>0 && (rnd()&1))){ // look the left
            int x=que(0,r);
            if(x>k+1){
                while(1){
                    --l;
                    int y=que(l,r);
                    if(y>k+1){
                        p[l]=k+1;
                        for(int i=k+2;i<=y-1;++i){
                            p[em[tp]]=i;
                            --tp;
                        }
                        k=y-1;
                        if(x==y) break;
                    }
                    else em[++tp]=l;
                }
                nxt=1;
            }
            else{
                while(1){
                    ++r;
                    int y=que(l,r);
                    if(y>k+1){
                        p[r]=k+1;
                        for(int i=k+2;i<=y-1;++i){
                            p[em[tp]]=i;
                            --tp;
                        }
                        k=y-1;
                        break;
                    }
                    else em[++tp]=r;
                }
                nxt=-1;
            }
        }
        else{ // look the right
            int x=que(l,n-1);
            if(x>k+1){
                while(1){
                    ++r;
                    int y=que(l,r);
                    if(y>k+1){
                        p[r]=k+1;
                        for(int i=k+2;i<=y-1;++i){
                            p[em[tp]]=i;
                            --tp;
                        }
                        k=y-1;
                        if(x==y) break;
                    }
                    else em[++tp]=r;
                }
                nxt=0;
            }
            else{
                while(1){
                    --l;
                    int y=que(l,r);
                    if(y>k+1){
                        p[l]=k+1;
                        for(int i=k+2;i<=y-1;++i){
                            p[em[tp]]=i;
                            --tp;
                        }
                        k=y-1;
                        break;
                    }
                    else em[++tp]=l;
                }
                nxt=-1;
            }
        }
    }
    return p;
}
