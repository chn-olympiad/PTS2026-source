#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
int test;
void init(int c,int t){
    test=c;
    return;
}
inline vector<int> solve1(const int &n){
    int t;
    bool flag;
    vector<int> per(n);
    vector<vector<int>> a(n,vector<int>(n));
    set<int> s;
    for(int i=0;i<n;i++) for(int j=i;j<n;j++) a[i][j]=query(i,j);
    for(int i=0;i<n;i++) per[i]=i;
    do{
        flag=true;
        for(int i=0;i<n;i++){
            s.clear();
            for(int j=0;j<n;j++) s.insert(j);
            s.insert(n);
            for(int j=i;j<n;j++){
                s.erase(per[j]);
                t=*s.begin();
                if(a[i][j]!=t){
                    flag=false;
                    break;
                }
            }
        }
        if(flag) break;
    }while(next_permutation(per.begin(),per.end()));
    return per;
}
inline vector<int> solveA(const int &n){
    int mex=1;
    vector<int> a(n),ans(n);
    for(int i=1;i<n;i++) a[i]=query(0,i);
    int j=1;
    for(int i=1;i<n;i++){
        if(a[i]>mex) ans[i]=mex++;
        while(a[i]>mex){
            if(!ans[j]) ans[j]=mex++;
            j++;
        }
    }
    for(;j<n;j++) if(!ans[j]) ans[j]=mex++;
    return ans;
}
inline vector<int> solveB(const int &n){
    int pos,t,mid,mex=1,l=0,r=n-1;
    vector<int> ans(n);
    while(l<=r){
        mid=l+r>>1;
        if(query(0,mid)){
            pos=mid;
            r=mid-1;
        }
        else l=mid+1;
    }
    l=r=pos;
    while(l>0||r<n-1){
        if(l==0) ans[++r]=mex++;
        else if(r==n-1) ans[--l]=mex++;
        else{
            t=query(l,r+1);
            if(t>mex) ans[++r]=mex++;
            else ans[--l]=mex++;
        }
    }
    return ans;
}
vector<int> perm(int n){
    vector<int> ans(n);
    if(n<=10) ans=solve1(n);
    else if(test==9||test==10) ans=solveA(n);
    else if(test==11||test==12) ans=solveB(n);
    else{
        for(int i=0;i<n;i++) ans[i]=i;
        random_device seed;
        mt19937 rng(seed());
        shuffle(ans.begin(),ans.end(),rng);
    }
    return ans;
}
