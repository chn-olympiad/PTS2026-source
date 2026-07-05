#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int a[300005];int pd[300005];
int C;
void init(int c, int t) {
    // while(t--){
    //     int n;
    //     cin>>n;
    // cout<<"?";
    C=c;
    return;
}
vector<int>kong;
vector<int>ert;
vector<int>ans;
vector<int> perm(int n) {
    ans.resize(n);
    for(int i=0;i<n;i++)pd[i]=0,ans[i]=-1;
    int zero=0;
    int l=0,r=n-1;
    if(C<9||C>10){
        while(l<=r){
            int mid=(l+r)/2;
            if(query(0,mid)>0)r=mid-1;
            else l=mid+1;
        }
        zero=r+1;
    }
    l=zero,r=zero;
    int las=1;
    ans[zero]=0;
    int nex=0;
    if(C>=11&&C<=12){
        for(int i=1;i<n;i=las){
            int yu=rand()%2;
            if(l==0)yu=1;
            if(r==n-1)yu=0;
            if(yu==0){
                int x=query(0,r);
                for(int j=las;j<x;j++){
                    l--;
                    ans[l]=j;
                }
                if(r+1<n){
                    ans[++r]=x++;
                }
                las=x;
            }
            else{
                int x=query(l,n-1);
                for(int j=las;j<x;j++){
                    r++;
                    ans[r]=j;
                }
                if(l-1>=0){
                    ans[--l]=x++;
                }                                                                                                                                                                      
                las=x;
            }
        }
        // for(int i=0;i<n;i++)cout<<ans[i]<<" ";
        return ans;
    }
    srand(time(0));
    for(int i=1;i<n;i=las){
        // cout<<l<<" "<<r<<"\n";
        int yu=rand()%2;
        if(l==0)yu=1;
        if(r==n-1)yu=0;
        if(nex==1)yu=1;
        if(nex==2)yu=0;
        if(yu==0){
            int x=query(0,r);
            if(x>i){
                int pdd=0;
                nex=0;
                pd[i]=1;
                int nb=0;
                for(int j=l-1;j>=0;j--){
                    l=j;
                    nb=query(j,min(r+1,n-1));
                    // cout<<j<<" "<<r<<" "<<nb<<"\n";
                    if(nb>las){
                        ans[j]=las;
                        if(nb>=x+1){
                            pdd=1;
                            r++;
                            ans[r]=x;
                            pd[x]=1;
                        }
                        for(int j=las+1;j<nb;j++)if(!pd[j])ert.push_back(j);
                        las=nb;
                        while(!ert.empty()&&!kong.empty()){
                            ans[kong.back()]=ert.back();
                            ert.pop_back();
                            kong.pop_back();
                        }
                        if(nb>=x)
                           break;
                    }
                    else kong.push_back(j);
                }
                if(!pdd){
                    r++;
                    if(r>=n)r--;
                    else {
                        kong.push_back(r);
                        while(!ert.empty()&&!kong.empty()){
                            ans[kong.back()]=ert.back();
                            ert.pop_back();
                            kong.pop_back();
                        }
                    }
                    nex=1;
                }
            }
            else{
                nex=0;
                pd[i]=1;
                int nb=0;
                for(int j=r+1;j<n;j++){
                    r=j;
                    nb=query(l,j);
                    // cout<<l<<" "<<j<<" "<<nb<<"\n";
                    if(nb>i){
                        for(int j=las+1;j<nb;j++)if(!pd[j])ert.push_back(j);
                        ans[j]=las;
                        las=nb;
                        while(!ert.empty()&&!kong.empty()){
                            ans[kong.back()]=ert.back();
                            ert.pop_back();
                            kong.pop_back();
                        }
                        break;
                    }
                    else kong.push_back(j);
                }
            }
        }
        else{

            int x=query(l,n-1);
            if(x>i){
                int pdd=0;
                nex=0;
                pd[i]=1;
                int nb=0;
                for(int j=r+1;j<n;j++){
                    r=j;
                    nb=query(max(l-1,0),j);
                    // cout<<j<<" "<<r<<" "<<nb<<"\n";
                    if(nb>las){
                        ans[j]=las;
                        if(nb>=x+1){
                            pdd=1;
                            l--;
                            ans[l]=x;
                            pd[x]=1;
                        }
                        for(int j=las+1;j<nb;j++)if(!pd[j])ert.push_back(j);
                        las=nb;
                        while(!ert.empty()&&!kong.empty()){
                            ans[kong.back()]=ert.back();
                            ert.pop_back();
                            kong.pop_back();
                        }
                        if(nb>=x)
                           break;
                    }
                    else kong.push_back(j);
                }
                if(!pdd){
                    l--;
                    if(l<0)l++;
                    else {
                        kong.push_back(l);
                        while(!ert.empty()&&!kong.empty()){
                            ans[kong.back()]=ert.back();
                            ert.pop_back();
                            kong.pop_back();
                        }
                    }
                    nex=2;
                }
            }
            else{
                nex=0;
                pd[i]=1;
                int nb=0;
                for(int j=l-1;j>=0;j--){
                    l=j;
                    nb=query(j,r);
                    // cout<<l<<" "<<j<<" "<<nb<<"\n";
                    if(nb>i){
                        for(int j=las+1;j<nb;j++)if(!pd[j])ert.push_back(j);
                        ans[j]=las;
                        las=nb;
                        while(!ert.empty()&&!kong.empty()){
                            ans[kong.back()]=ert.back();
                            ert.pop_back();
                            kong.pop_back();
                        }
                        break;
                    }
                    else kong.push_back(j);
                }
            }
        }
    }
    vector<int>sy;
    for(int i=0;i<n;i++)if(!pd[i])sy.push_back(i);
    // for(int i=0;i<n;i++)if(ans[i]==-1){
    // cout<<"NO";
    // }
    // for(int i=0;i<n;i++)cout<<ans[i]<<" ";
    return ans;
}
/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
*/