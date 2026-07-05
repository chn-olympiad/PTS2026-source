#include "perm.h"
#include<bits/stdc++.h>
int C,T;
int ans[50010],p[50010];
void init(int c, int t) {
    C=c;
    T=t;
    return;
}
std::vector<int>anss;
std::vector<int> perm(int n) {
    anss.clear();
    for(int i=0;i<=n;i++){
        p[i]=-1;
        ans[i]=-1;
    }
    int k=query(1,n-1);
    ans[0]=k;p[k]=0;
    int k2=query(0,n-2); 
    ans[n-1]=k2;p[k2]=n-1;
    if(n==2){
        return std::vector<int>{ans[0],ans[1]};
    }
    int l=0,r=n-1,mid;
    if(p[0]==-1){
        while(l<r){
            mid=(l+r)>>1;
            if(query(l,mid)>0)r=mid;
            else l=mid+1;
        }
        p[0]=l;
        ans[l]=0;
    }
    int minl=p[0],maxr=p[0],cnt=1;
    while(cnt<=n-1){
        if(p[cnt]!=-1){
            maxr=std::max(maxr,p[cnt]);
            minl=std::min(minl,p[cnt]);
            cnt++;
            continue;
        }
        int k=query(0,maxr);
        if(k>cnt){
            int l=0,r=minl,x=maxr;
            while(l<r){
                mid=(l+r+1)>>1;
                if(query(mid,x)>cnt)l=mid;
                else r=mid-1;
            }
            //maxr=std::max(maxr,l);
            minl=std::min(minl,l);
            if(ans[l]==-1&&p[cnt]==-1){
                ans[l]=cnt;
                p[cnt]=l;
                cnt++;
            }
        }
        else{
            int l=maxr,r=n-1,x=minl;
            while(l<r){
                mid=(l+r)>>1;
                if(query(x,mid)>cnt)r=mid;
                else l=mid+1;
            }
            maxr=std::max(maxr,l);
            //minl=std::min(minl,l);
           if(ans[l]==-1&&p[cnt]==-1){
                ans[l]=cnt;
                p[cnt]=l;
                cnt++;
            }
        }
        if(minl!=maxr){
            int k=query(minl,maxr);
            if(k<=cnt)continue;
            for(int i=minl;i<=maxr;i++){
                if(ans[i]==-1){
                    while(p[cnt]!=-1)cnt++;
                    if(cnt>=k)break;
                    if(ans[i]==-1&&p[cnt]==-1){
                        ans[i]=cnt;
                        p[cnt]=i;
                        cnt++;
                    }
                }
            }
        }
    }
    for(int i=0;i<n;i++){
        anss.push_back(ans[i]);
    }
    for(int i=0;i<=n;i++){
        p[i]=-1;
        ans[i]=-1;
    }
    return anss;
}
