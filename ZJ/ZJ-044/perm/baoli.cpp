#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
#define ve vector
#define pb push_back
#define qy query
void init(int c, int t){return;}
const int xn=3e4+5;
priority_queue<int>A;int a[xn];
ve<int>perm(int s){
    int r=0,u=s-1,mid;while(r<u){mid=r+u>>1;if(qy(0,mid)==0)r=mid+1;else u=mid;}
    while(!A.empty())A.pop();
    int o=r,i=r,p=1;a[r]=0;
    while(p<s){
        int k1=qy(0,i);
        if(k1!=p){
            int r=0,u=o-1,mid;
            while(r<u){
                mid=r+u+1>>1;
                if(qy(mid,i)==p)u=mid-1;else r=mid;
            }
            int k3=qy(r,i);for(int g=r+1;g<o;g++)A.push(g);
            for(int g=p+1;g<k3;g++){int e=A.top();A.pop();a[e]=g;}a[r]=p;
            o=r,p=k3;
        }
        else{
            int r=i+1,u=s-1,mid;
            while(r<u){
                mid=r+u>>1;
                if(qy(o,mid)==p)r=mid+1;else u=mid;
            }
            int k3=qy(o,r);for(int g=i+1;g<r;g++)A.push(g);
            for(int g=p+1;g<k3;g++){int e=A.top();A.pop();a[e]=g;}a[r]=p;
            i=r,p=k3;
        }
    }
    ve<int>B;
    for(int g=0;g<s;g++)B.pb(a[g]);
    return B;
}