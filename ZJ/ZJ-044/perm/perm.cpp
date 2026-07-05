#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
#define ve vector
#define pb push_back
#define qy query
void init(int c, int t){return;}
const int xn=3e4+5;
int a[xn],b[xn],c[xn];
priority_queue<int>A;
ve<int>perm(int s){
    int k1=1;a[0]=s;
    while(k1<s){int e=qy(k1,s-1);if(!e)break;a[k1]=e;k1++;}
    int k2=s-2;b[s-1]=s;
    while(k2+1!=k1-1){int e=qy(0,k2);if(!e)break;b[k2]=e;k2--;}
    int o=k1-1,i=k1-1,p=1;
    while(!A.empty())A.pop();c[o]=0;
    while(p<s){
        int k1=b[i];
        if(k1!=p){
            int r=0,u=o-1,mid;
            while(r<u){
                mid=r+u+1>>1;
                if(a[mid]==p)u=mid-1;else r=mid;
            }
            int k3=min(a[r],b[i]);for(int g=r+1;g<o;g++)A.push(g);
            for(int g=p+1;g<k3;g++){int e=A.top();A.pop();c[e]=g;}c[r]=p;
            o=r,p=k3;
        }
        else{
            int r=i+1,u=s-1,mid;
            while(r<u){
                mid=r+u>>1;
                if(b[mid]==p)r=mid+1;else u=mid;
            }
            int k3=min(b[r],a[o]);for(int g=i+1;g<r;g++)A.push(g);
            for(int g=p+1;g<k3;g++){int e=A.top();A.pop();c[e]=g;}c[r]=p;
            i=r,p=k3;
        }
    }
    ve<int>B;
    for(int g=0;g<s;g++)B.pb(c[g]);
    return B;
}