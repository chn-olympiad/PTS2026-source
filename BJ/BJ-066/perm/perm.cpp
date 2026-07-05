#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
#define pb push_back
const int MAXN=300010;
void init(int c, int t) {
    return;
}
int a[MAXN],b[MAXN];
int as[MAXN];
vector<int> perm(int n) {
    int x=n-1;
    for(int i=0;i<n;i++)a[i]=b[i]=0;
    for(int i=1;i<n;i++){
        a[i]=query(i,n-1);
        if(!a[i]){
            x=i-1;
            break;
        }
    }
    for(int i=x;i<n-1;i++)b[i]=query(0,i);
    b[n-1]=a[0]=n;
    vector<int>G;
    as[x]=0;
    int l=x,r=x,now=1;
    while(now<n){
        if(b[r]>a[l]){
            l--;
            while(a[l]==now)G.pb(l),l--;
            as[l]=now,now++;
            while(now<min(a[l],b[r])&&!G.empty())as[G.back()]=now,G.pop_back(),now++;
        }
        else {
            r++;
            while(b[r]==now)G.pb(r),r++;
            as[r]=now,now++;
            while(now<min(a[l],b[r])&&!G.empty())as[G.back()]=now,G.pop_back(),now++;
        }
    }
    vector<int>res;
    for(int i=0;i<n;i++)res.pb(as[i]);
    return res;
}
