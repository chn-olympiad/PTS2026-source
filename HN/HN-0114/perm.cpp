#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
int C,t;
void init(int _,int __){C=_,t=__;}
vector<int> perm(int n){
    int l=0,r=n-1,L,R,mex=1,tmp;
    if(C==9||C==10)r=0;
    while(l<r){
        int z=(l+r)/2;
        if(query(l,z))r=z;
        else l=z+1;
    }
    vector<int> a(n,-1),p(n,0),b;
    a[l]=0,p[0]=1;
    while(l>0||r<n-1){
        L=l,R=r;
        // if((C==11||C==12)&&l>0&&r<n-1){
        //     r++,tmp=query(l,r);
        //     if(tmp>mex)a[r]=mex++;
        //     else{
        //         l--,tmp=query(l,r);
        //         a[l]=mex++,a[r]=mex++;
        //     }
        // }
        if(r==n-1||(l>0&&query(0,r)>mex)){
            if(C==13||C==14){
                for(int i=19;i>=0;i--)
                    if(l-(1<<i)>=0&&query(l-(1<<i),r)==mex)
                        l-=1<<i;
                l--,tmp=query(l,r);
            }
            else{
                while(1){
                    l--;
                    //if(l<0)return cerr<<"1-1\n",a;
                    tmp=query(l,r);
                    if(tmp>mex)break;
                }
            }
            p[mex]=1,a[l]=mex++;
            for(int i=l+1;i<L;i++)b.push_back(i);
            while(mex<tmp){
                //if(b.empty())return cerr<<"1-2\n",a;
                p[mex]=1,a[b.back()]=mex++,b.pop_back();
            }
        }
        else{
            if(C==13||C==14){
                for(int i=19;i>=0;i--)
                    if(r+(1<<i)<n&&query(l,r+(1<<i))==mex)
                        r+=1<<i;
                r++,tmp=query(l,r);
            }
            else{
                while(1){
                    r++;
                    //if(r>=n)return cerr<<"2-1\n",a;
                    tmp=query(l,r);
                    if(tmp>mex)break;
                }
            }
            p[mex]=1,a[r]=mex++;
            for(int i=r-1;i>R;i--)b.push_back(i);
            while(mex<tmp){
                //if(b.empty())return cerr<<"2-2\n",a;
                p[mex]=1,a[b.back()]=mex++,b.pop_back();
            }
        }
    }
    //for(int i=0;i<n;i++)if(!p[i])cerr<<"3\n";
    return a;
}