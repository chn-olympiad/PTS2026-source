#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
/*
void pre(){
    freopen("perm.in","r",stdin);
    freopen("perm.out","w",stdout);
}
*/
const int N=3e4+4;
vector <int> a;
int l,r,p;
bool ok[N];
/*
//test----------------------
int test[]={4,2,3,5,0,1,6,7,8,9,10};
int query(int l,int r){
    int p=0;
    for(int k=1;k<=r-l+1;k++)
    for(int i=l;i<=r;i++)
    {
        if(p==test[i]) p++;
    }
    cout<<"query("<<l<<","<<r<<")="<<p<<endl;
    return p;
}
*/
//-------------------------



void init(int c, int t){};
int find0(int lp,int rp){//return a point of 0 in[lp,rp]
    while(lp<rp){
        int mid=lp+(rp-lp)/2;
        if(query(lp,mid)) rp=mid;
        else lp=mid+1;
    }
    return lp;
}
int findl(int x,int lp,int rp){//the left part
    //cout<<"findl_"<<x<<" "<<lp<<" "<<rp<<endl;
    while(lp<rp){
        int mid=lp+(rp-lp)/2;
        //cout<<"mid"<<mid<<endl;
        if(query(mid,r)>x) lp=mid;
        else rp=mid-1;
        //cout<<rp<<endl;
    }
    if(lp==0){//special judge
        return (query(lp,r)>x)? lp: -1;
    }
    else return lp;
}
int findr(int x,int lp,int rp,int n){//the right part
    while(lp<rp){
        int mid=lp+(rp-lp)/2;
        if(mid==-1) break;//cross over
        if(query(l,mid)>x) rp=mid;
        else lp=mid+1;
    }
    if(rp==n-1){//special judge
        return (query(l,rp)>x)? rp: -1;
    }
    return lp;
}
/*
void ck(){
    cout<<"l="<<l<<" r="<<r<<" p="<<p<<endl;

    cout<<"a:";
    for(int i=0;i<6;i++) cout<<a[i]<<" ";
    cout<<endl;

    cout<<"ok:";
    for(int i=0;i<6;i++) cout<<ok[i]<<" ";
    cout<<endl;

}
*/
std::vector<int> perm(int n){
    a.clear();
    a.resize(n,-1);
    for(int i=1;i<n;i++) ok[i]=0;

    l=r=find0(0,n-1);
    a[l]=0;
    ok[0]=1;
    p=1;

    while(l>0 || r<n-1){
        if(l>0){
            int pos=findl(p,0,l-1);
            //cout<<"findl_"<<p<<" in "<<pos;
            if(pos>-1){//findit
                a[pos]=p;
                ok[p]=1;
                p=query(pos,r);
                l=pos;
            }
        }
        if(r<n-1){
            int pos=findr(p,r+1,n-1,n);
            //cout<<"findr_"<<p<<" in "<<pos;
            if(pos>-1){//findit
                a[pos]=p;
                ok[p]=1;
                p=query(l,pos);
                r=pos;
            }
        }
    }
    int tmp=0;
    for(int i=0;i<n;){
        while(ok[tmp]) tmp++;
        while(a[i]!=-1 && i<n) i++;
        if(i<n)a[i++]=tmp++;
    }
    return a;
};
/*
//test
int main(){
    vector<int>ans=perm(11);
    for(int i=0;i<11;i++) cout<<ans[i]<<" ";
}*/
