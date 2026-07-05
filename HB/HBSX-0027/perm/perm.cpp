#include <bits/stdc++.h>    
#include "perm.h"   

const int N=30005;
int C,T,cnt=0;
void init(int c,int t){C=c,T=t;}

std::vector <int> ans;
int p[N],res[N],pos[N],R;
inline int get(){while (pos[R]!=-1) R--;return R;} 

std::vector <int> perm(int n) {
    // auto st=clock();
    ans.clear(),R=n-1;cnt=0;
    for (int i=0;i<n;i++) p[i]=pos[i]=res[i]=-1;
    int l=0,r=n-1,mid,ret=0;
    while (l<=r){
        mid=l+r>>1;
        cnt++;
        if (query(l,mid)) r=mid-1,ret=mid;
        else l=mid+1;
    }
    pos[0]=ret;p[ret]=0;
    res[0]=n;
    for (int i=1;i<=pos[0];i++)  {
        if (res[i]==-1) res[i]=query(i,n-1),cnt++;
        if (i!=0&&res[i]!=res[i-1]) 
            p[i-1]=res[i],pos[res[i]]=i-1;
        if (i%5==0&&i+5<=pos[0]) {
            res[i+5]=query(i+5,n-1);
            if (res[i]==res[i+5]) {
                for (int j=i+1;j<=i+4;j++) res[j]=res[i];
            }
        }
    }
    // std::cerr<<1000*(clock()-st)/CLOCKS_PER_SEC<<"ms\n";
    res[n-1]=n;
    for (int i=n-2;i>=pos[0];i--) {
        if (res[i]==-1) res[i]=query(0,i),cnt++;
        if (i!=n-1&&res[i]!=res[i+1]) 
            p[i+1]=res[i],pos[res[i]]=i+1;

        if (i%5==0&&i-5>=pos[0]) {
            res[i-5]=query(0,i-5);
            if (res[i]==res[i-5]) {
                for (int j=i-4;j<=i-1;j++) res[j]=res[i];
            }
        }
    }
    for (int t1=0,t2=n-1;t1!=pos[0]||t2!=pos[0];)
        if (p[t1]>p[t2]){
            int nxt=t1;
            while (p[nxt+1]==-1) nxt++;
            for (int i=t1+1;i<=nxt;i++) p[i]=get(),pos[p[i]]=i;
            t1=nxt+1;      
        }
        else {
            int nxt=t2;
            while (p[nxt-1]==-1) nxt--;
            for (int i=nxt;i<t2;i++) p[i]=get(),pos[p[i]]=i;
            t2=nxt-1;      
        }
    // std::cerr<<cnt<<'\n';
    // std::cerr<<1000*(clock()-st)/CLOCKS_PER_SEC<<"ms\n";
    for (int i=0;i<n;i++) ans.push_back(p[i]);
    return ans;
}

/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static

*/