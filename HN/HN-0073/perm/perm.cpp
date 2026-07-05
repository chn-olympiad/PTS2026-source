#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int C,T;
bitset<30004>bi;
int a,b;
int l,r;
int li[30004];
void init(int c,int t){
    C=c;
    T=t;
    return ;
}
vector<int > perm(int n){
    bi=0;
    l=1,r=n;
    a=query(1,n-1);
    // cout<<1<<" "<<n-1<<" "<<a<<endl;
    b=query(0,n-2);
    // cout<<0<<" "<<n-2<<" "<<b<<endl;
    int sum=n-2;
    li[1]=a;
    li[n]=b;
    bi[a]=bi[b]=1;
    int lst=max(a,b);
    int dq=n-1;
    while(sum>0){
        sum--;
        if(a<b){
            int tmp=query(l-1,r-3);
            // cout<<l-1<<" "<<r-3<<" "<<tmp<<endl;
            if(tmp==lst){
                while(bi[dq])dq--;
                bi[dq]=1;
                li[r-1]=dq;
            }else{
                bi[tmp]=1;
                li[r-1]=tmp;
                b=tmp;
            }r--;
            lst=max(tmp,a);
        }else{
            int tmp=query(l+1,r-1);
            // cout<<l+1<<" "<<r-1<<" "<<tmp<<endl;
            if(tmp==lst){
                while(bi[dq])dq--;
                bi[dq]=1;
                li[l+1]=dq;
            }else{
                bi[tmp]=1;
                li[l+1]=tmp;
                a=tmp;
            }l++;
            lst=max(tmp,b);
        }
    }vector<int>ans;
    for(int i=1;i<=n;i++)ans.push_back(li[i]);
    // for(int i=1;i<=n;i++){
    //     cout<<li[i]<<" ";
    // }cout<<endl;
    return ans;
}
//TeamA$2026SX_Day2*AC~