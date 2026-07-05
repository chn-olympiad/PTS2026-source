#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int query(int l,int r);
void init(int c,int t){

}
std::vector<int> perm(int n){
    vector<int> p(n,-1),pos(n,-1),vis(n,0);
    int mid=n-2;
    for(int lst=n;mid>=0;--mid){
        int x=query(0,mid);
        if(x<lst){
            p[mid+1]=x;
            if(x==0) break;
            lst=x;
        }
    }
    ++mid;
    p[mid]=0;
    for(int l=1,lst=n;l<=mid;++l){
        int x=query(l,n-1);
        if(x<lst){
            p[l-1]=x;
            lst=x;
        }
    }
//    return p;
    for(int i=0;i<n;++i){
        if(p[i]!=-1){
            pos[p[i]]=i;
            vis[p[i]]=1;
        }
    }
    int l=mid,r=mid;
    for(int i=1,j=0;i<n;++i){
        if(pos[i]!=-1){
            if(l>pos[i]){
                --l;
                while(l>pos[i]){
                    while(vis[j]) ++j;
                    p[l]=j;
                    vis[j]=1;
                    --l;
                }
            }
            else{
                ++r;
                while(r<pos[i]){
                    while(vis[j]) ++j;
                    p[r]=j;
                    vis[j]=1;
                    ++r;
                }
            }
        }
    }
    return p;
}
/*

  g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static

*/
