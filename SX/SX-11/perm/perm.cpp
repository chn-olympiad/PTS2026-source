#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
bool st[10240];
int ans[10240];
pair<int,int> nu[1024];
int find(int l,int r,int pp,int what){
    if(pp>r){
        while(l<r){
            int mid=l+r>>1;
            int num=query(mid,pp);
            if(num>what){
                l=mid+1;
            }else{
                r=mid-1;
            }
        }
        return l;
    }else{
        while(l<r){
            int mid=l+r>>1;
            int num=query(pp,mid);
            if(num>what){
                r=mid-1;
            }else{
                l=mid+1;
            }
        }
        return l;
    }
}
void solve1(int n){
    //find 0
    int cnt=0;
    int l=0,r=n-1;
    while(l<r){
        int mid=l+r>>1;
        int num=query(l,mid);
        cnt++;
        if(!num){
            l=mid+1;
        }else{
            nu[num]={mid+1,r};
            r=mid-1;
        }
    }
    ans[0]=l;
    int pos0=l;st[pos0]=1;
    //cnt++;
    if(pos0==n-1){
        r=n-2;l=0;
    }else if(pos0==1){
        r=n-1;l=1;
    }else{
        cnt++;
        int kkk=query(0,pos0);
        if(kkk==1) l=pos0+1,r=n-1;
        else l=0,r=pos0-1;
    }
    int pos1=find(l,r,pos0,1);
    ans[1]=pos1;st[pos1]=1;
    cout<<pos0<<" "<<pos1<<"\n";
}
void init(int c, int t) {
    
    return;
}
std::vector<int> perm(int n) {
    for(int i=0;i<n;i++) ans[i]=-1;
    solve1(n);
    vector<int> bxh;
    for(int i=0;i<n;i++){
        bxh.push_back(i);
        //if(ans[i]!=-1)
    }
    return bxh;
}