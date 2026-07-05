#include "perm.h"

void init(int c, int t) {
    return;
}
int m1[1000009];
int m2[1000009];
int p[1000009];
bool w[1000009];
bool vis[1000009];
std::vector<int> perm(int n) {
    for(int i=0;i<n;i++){
        m1[i]=m2[i]=0;
        p[i]=0,vis[i]=0;
        w[i]=0;
    }
    m1[n-1]=0;
    int wc;
    wc=n-1;
    for(int i=0;i<n-1;i++){
        m1[i]=query(i+1,n-1);
        if(m1[i]==0){
            wc=i;break;
        }
    }
    for(int i=n-1;i>wc;i--){
        m2[i]=query(0,i-1);
    }
    for(int i=0;i<n;i++){
        if(!i){
            p[i]=m1[i];
            vis[m1[i]]=1;
            w[i]=1;
        }else if(m1[i]!=m1[i-1]){
            p[i]=m1[i];
            vis[m1[i]]=1;
            w[i]=1;
        }
    }
    for(int i=n-1;i>=0;i--){
        if(i==n-1){
            p[i]=m2[i];
            vis[m2[i]]=1;
            w[i]=1;
        }else if(m2[i]!=m2[i+1]){
            p[i]=m2[i];
            vis[m2[i]]=1;
            w[i]=1;
        }
    }
    int l,r;
    l=0,r=n-1;
    int zz;
    zz=n-1;
    int lx,rx;
    lx=m1[l],rx=m2[r];
    while(l<=r){
        if(w[l]){
            lx=m1[l];
            ++l;
            continue;
        }
        if(w[r]){
            rx=m2[r];
            --r;
            continue;
        }
        if(vis[zz]){
            --zz;
            continue;
        }
        if(lx>rx){
            vis[zz]=1;
            p[l]=zz;
            w[l]=1;
        }else{
            vis[zz]=1;
            p[r]=zz;
            w[r]=1;
        }
    }
    std::vector<int> s;
    s.clear();
    for(int i=0;i<n;i++){
        s.push_back(p[i]);
    }
    return s;
}
