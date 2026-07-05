#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
#define fr first
#define sc second
#define lowbit(x) (x&(-x))
#define pb push_back
#define P pair<int,int>
void init(int c,int t){
    return;
}
int L[100005],R[100005],ans[100005];
std::vector<int> perm(int n){
    R[0]=n;
    int p=1;
    while(p<n){
        R[p]=query(p,n-1);
        if(!R[p]) break;
        p++;
    }
    p--;//pos[0]=p
    ans[p]=0;
    L[n-1]=n;
    for(int i=p;i<n-1;i++) L[i]=query(0,i);
    int l=p,r=p;
    queue<int> q;
    for(int x=1;x<n;x++){  //get the pos of number x
        if(R[l]>x&&L[r]>x){  //in [l,r],get a random empty pos
            int pl=q.front();q.pop();
            ans[pl]=x;
        }
        else if(R[l]>x){  //in the right half
            r++;
            while(L[r]==L[r-1]){
                q.push(r);
                r++;
            }
            ans[r]=x;
        }
        else{
            l--;
            while(R[l]==R[l+1]){
                q.push(l);
                l--;
            }
            ans[l]=x;
        }
    }
    vector<int> res;
    for(int i=0;i<n;i++) res.pb(ans[i]);
    return res;
}