#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=30005;
int id;
vector<int>ans;
void init(int c, int t) {
    id=c;
    return;
}
bool vis[N];
std::vector<int> perm(int n) {
    ans.clear();
    ans.resize(n);
    memset(vis,0,sizeof vis);
    if(id>=9&&id<=10){
        int mex=1;
        ans[0]=0;
        for(int i=1;i<n;i++){
            int x=query(0,i);
            if(x>mex){
                for(int j=i;j>=i-(x-mex)+1;j--){
                    ans[j]=mex++;
                }
            }
        }
        for(int i=1;i<n;i++){
            if(ans[i]==0)ans[i]=mex++;
        }
        return ans;
    }else if(id>=11&&id<=12){
        int l=0,r=n-1;
        while(l<r){
            int mid=(l+r)>>1;
            if(query(l,mid)!=0)r=mid;
            else l=mid+1;
        }
        int L=l,R=l,num=1;
        ans[l]=0;
        while(L>0&&R<n-1){
            if(query(L-1,R)==num+1)ans[--L]=num++;
            else ans[++R]=num++;
        }
        while(L>0)ans[--L]=num++;
        while(R<n-1)ans[++R]=num++;
        return ans;
    }else{
        int l=0,r=n-1;
        while(l<r){
            int mid=(l+r)>>1;
            if(query(l,mid)!=0)r=mid;
            else l=mid+1;
        }
        int L=l,R=l,num=1;
        ans[l]=0;
        vis[l]=1;
        while(num<n){
            if(L>0&&query(0,R)>num){
                for(int i=L-1;i>=0;i--){
                    int x=query(i,R);
                    if(x>num){
                        int j=i;
                        while(num<x){
                            while(vis[j])j++;
                            vis[j]=1;
                            ans[j++]=num++;
                        }
                        L=i;
                        break;
                    }
                }
            }else{
                for(int i=L;i<n;i++){
                    int x=query(L,i);
                    if(x>num){
                        int j=i;
                        while(num<x){
                            while(vis[j])j--;
                            vis[j]=1;
                            ans[j--]=num++;
                        }
                        R=i;
                        break;
                    }
                }
            }
        }
        return ans;
    }
}
