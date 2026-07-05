#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+10;
int ans[N],vis[N],m,op,l,r,num;
vector<int> tmp;
void init(int c,int t){op=c;}
int qry(int L,int R){
    // cout<<L<<" "<<R<<" "<<l<<" "<<r<<"\n";
    return query(min(L,l),max(R,r));
}
int find(int l,int r,int val,int op){
    if(l>r)return 0;
    if(l==r)return l;
    int mid=(l+r)>>1,sum;
    if(val==0){
        sum=qry(mid+1,r);
        if(sum==val)return find(l,mid,val,op);
        return find(mid+1,r,val,op);
    }
    if(op==0){
        sum=qry(l,mid);
        // cout<<l<<" "<<mid+1<<"&&&"<<r<<" "<<sum<<"\n";
        if(sum>val)return find(l,mid,val,op);
        return find(mid+1,r,val,op);
    }
    sum=qry(mid+1,r);
    // cout<<l<<" "<<mid+1<<"&&&"<<r<<" "<<sum<<"\n";
    if(sum>val)return find(mid+1,r,val,op);
    return find(l,mid,val,op);
}
int calc(int l,int r){
    int res=m;
    for(int i=0;i<m;i++){
        if(i>=l&&i<=r)continue;
        res=min(res,ans[i]);
    }
    return res;
}
std::vector<int> perm(int n){
    m=n;
    l=n,r=-1,num=-1;
    for(int i=0;i<n;i++)vis[i]=-1,ans[i]=-1;
    int las,s;
    for(int i=0;i<n;i++){
        // cout<<l<<"^^^"<<r<<" "<<i<<"\n";
        // for(int j=0;j<n;j++)cout<<ans[j]<<" ";
        // cout<<"\n";
        if(vis[i]!=-1){
            l=min(l,vis[i]),r=max(r,vis[i]);
            continue;
        }
        if(r==-1){
            vis[i]=find(0,n-1,0,0);
            l=r=vis[i],ans[vis[i]]=i;
            continue;
        }
        if(i<num)continue;
        int sum=query(0,r);
        // cout<<r<<" "<<sum<<"\n";
        if(sum<=i){
            vis[i]=find(r+1,n-1,i,0);
            sum=qry(l,vis[i]);
            ans[vis[i]]=i,r=vis[i];
            for(int j=l;j<r;j++){
                if(ans[j]!=-1)continue;
                i++;
                if(i==sum)break;
                vis[i]=j,ans[j]=i;
            }
            i=sum-1;
            // cout<<vis[1]<<"***\n";
        }
        else{
            vis[i]=find(0,l-1,i,1),l=vis[i];
            sum=qry(l,r);
            ans[vis[i]]=i;
            for(int j=vis[i]+1;j<r;j++){
                if(ans[j]!=-1)continue;
                i++;
                if(i==sum)break;
                vis[i]=j,ans[j]=i;
            }
            i=sum-1;
            // cout<<vis[i]<<"%%%%%\n";
        }
        num=qry(l,r);
    }
    las=n;
    for(int i=0;i<n-1;i++){
        if(ans[i]!=-1)continue;
        if(i+1>vis[0])continue;
        s=query(i+1,n-1);
        if(s<las){
            ans[i]=s,vis[ans[i]]=i;
        }
    }
    las=n;
    for(int i=n-1;i>0;i--){
        if(ans[i]!=-1)continue;
        if(i-1<vis[0])continue;
        s=query(0,i-1);
        if(s<las){
            ans[i]=s,vis[ans[i]]=i;
        }
    }
    int pos=0;
    for(int i=0;i<n;i++){
        if(ans[i]!=-1)continue;
        while(vis[pos]!=-1&&pos<n-1)pos++;
        ans[i]=pos,pos++;
    }
    // for(int i=0;i<n;i++)cout<<ans[i]<<" ";
    // cout<<"\n";
    // for(int i=0;i<n;i++){
    //     for(int j=i;j<n;j++){
    //         if(calc(i,j)!=query(i,j)){
    //             cout<<i<<" "<<j<<" "<<calc(i,j)<<" "<<query(i,j)<<"\n";
    //         }
    //     }
    // }
    // cout<<query(vis[0],vis[0])<<"\n";
    tmp.clear();
    for(int i=0;i<n;i++)tmp.push_back(ans[i]);
    return tmp;
}
/*
0 1
6
4 2 3 5 0 1

0 1
100
72 29 40 61 26 75 28 98 33 60 86 95 6 20 17 54 0 63 46 65 89 49 16 32 39 74 59 7 41 1 81 91 44 8 5 12 35 80 88 36 68 73 21 10 23 4 43 92 18 38 30 19 3 96 79 25 15 22 94 85 37 13 9 55 76 82 69 14 77 84 2 53 52 51 34 71 62 56 57 27 97 70 47 87 66 31 90 58 24 45 99 48 64 11 78 67 42 83 93 50
*/