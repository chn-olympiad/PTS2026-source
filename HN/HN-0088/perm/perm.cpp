#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
#define rint register int

int C;
void init(int c,int t){
    C=c;
    return ;
}
int ans[30005];
vector<int>v;
bool vis[30005];
vector<int>perm(int n){
    for(rint i=0;i<n;i++)ans[i]=vis[i]=0;
    v.clear();
    rint l=0,r=n-1,mid,res;
    if(9<=C&&C<=10)res=0;
    else{
        while(l<=r){
            mid=l+r>>1;
            if(query(0,mid))res=mid,r=mid-1;
            else l=mid+1;
        }
    }
    l=r=res,vis[0]=1;
    if(11<=C&&C<=12){
        for(rint i=2;i<=n;i++){
            if(l&&query(l-1,r)==i)l--,ans[l]=i-1;
            else r++,ans[r]=i-1;
        }
        v.clear();
        for(rint i=0;i<n;i++)v.push_back(ans[i]);
        return v;
    }
    rint now=1;
    while(l||r!=n-1){
        if(!l){
            for(rint i=r+1;i<n;i++){
                rint x=query(l,i);
                if(x>now){
                    for(rint j=r+1;j<i;j++)v.push_back(j);
                    ans[i]=now,vis[now]=1;
                    r=i,now=x;
                    break;
                }
            }
        }else if(r==n-1){
            for(rint i=l-1;i>=0;i--){
                rint x=query(i,r);
                if(x>now){
                    for(rint j=l-1;j>i;j--)v.push_back(j);
                    ans[i]=now,vis[now]=1;
                    l=i,now=x;
                    break;
                }
            }
        }else{
            if(query(0,r)>now){
                for(rint i=l-1;i>=0;i--){
                    rint x=query(i,r);
                    if(x>now){
                        for(rint j=l-1;j>i;j--)v.push_back(j);
                        ans[i]=now,vis[now]=1;
                        l=i,now=x;
                        break;
                    }
                }
            }else{
                for(rint i=r+1;i<n;i++){
                    rint x=query(l,i);
                    if(x>now){
                        for(rint j=r+1;j<i;j++)v.push_back(j);
                        ans[i]=now,vis[now]=1;
                        r=i,now=x;
                        break;
                    }
                }
            }
        }
    }
    rint j=0;
    for(auto i:v){
        while(vis[j])j++;
        ans[i]=j,vis[j]=1;
    }
    v.clear();
    for(rint i=0;i<n;i++)v.push_back(ans[i]);
    return v;
}