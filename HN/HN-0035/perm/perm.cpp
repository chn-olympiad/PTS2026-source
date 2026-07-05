#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int kmaxn=3e4+10;
void init(int c, int t) {
    return;
}
int p[kmaxn],nd[kmaxn];
bool f[kmaxn];
bool cmp(int x,int y){
    return nd[x]<nd[y];
}
std::vector<int>perm(int n){
    for(int i=0;i<n;i++)p[i]=-1,f[i]=0;
    int ba=n,f0=n-1;
    for(int i=1;i<n;i++){
        int nw=query(i,n-1);
        if(nw!=ba){
            p[i-1]=nw;
        }
        if(!nw){
            f0=i-1;
            break;
        }
        ba=nw;
    }
    ba=n;
    for(int i=n-2;i>=f0;i--){
        int nw=query(0,i);
        if(nw!=ba)p[i+1]=nw;
        ba=nw;
    }
    for(int i=0;i<n;i++)nd[i]=0;
    vector<int>O;
    for(int i=n-2;i>=f0;i--){
        nd[i]=(p[i+1]>=0?p[i+1]:nd[i+1]);
    }
    for(int i=1;i<=f0;i++){
        nd[i]=(p[i-1]>=0?p[i-1]:nd[i-1]);
    }
    for(int i=0;i<n;i++){
        if(p[i]==-1)O.push_back(i);
        else f[p[i]]=1;
    }
    sort(O.begin(),O.end(),cmp);
    int nw=0;
    for(int i:O){
        while(f[nw])nw++;
        f[nw]=1;p[i]=nw;
    }
    vector<int>An;
    for(int i=0;i<n;i++)An.push_back(p[i]);
    return An;
}