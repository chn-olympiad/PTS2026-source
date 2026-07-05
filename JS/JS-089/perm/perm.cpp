#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int C,T,vis[1000005];
void init(int c,int t){
  C=c,T=t;
  return;
}
std::vector<int> perm(int n){
   //freopen("perm2.in","r",stdin);
   //freopen("my2.out","w",stdout);
   vector<int> ans;
   ans.clear();
   for(int i=0;i<n;i++)ans.push_back(-1);
   for(int i=0;i<=n+1;i++)vis[i]=0;
   if(C==9||C==10){
      int lst=1;
      vis[0]=1;
      ans[0]=0;
      for(int i=1;i<n;i++){
        int tmp=query(0,i);
        if(tmp>lst){
            ans[i]=lst;
            int cc=1;
            for(int k=tmp-1;k>lst;k--){
                while(ans[i-cc]!=-1)++cc;
                ans[i-cc]=k,vis[k]=1;
                cc++;
            }
            vis[lst]=1;
            lst=tmp;
        }
      }
      int cnt=0;
      for(int i=1;i<n;i++){
        if(ans[i]==-1){
            while(vis[cnt])++cnt;
            ans[i]=cnt;
            vis[cnt]=1;
        }
      }
      return ans;
   }
   else if(C==11||C==12){
     int tl=0,tr=0;
     for(int i=0;i<n;i++){
        int tmp=query(i,i);
        if(tmp==1){
            tl=tr=i;
            ans[tl]=0;
            break;
        }
     }
     for(int j=0;j<n-1;j++){
        if(tl==0){
            tr++;ans[tr]=j+1;
            continue;
        }
        int tmp=query(tl-1,tr);
        if(tmp==j+2){
           tl--;
           ans[tl]=j+1;
        }
        else {
           tr++;
           ans[tr]=j+1;
        }
     }
     return ans;
   }
   else{
     int tl=0,tr=0,lst=1;
     for(int i=0;i<n;i++){
        int tmp=query(i,i);
        if(tmp==1){
            tl=tr=i;
            ans[tl]=0;
            break;
        }
     }
     //std::cout<<tl<<std::endl;
     vis[0]=1;
     while(lst<n){
        int l=tr+1,r=n-1,mid=0,res1=-2,id=0;
        while(l<=r){
            mid=(l+r)/2;
            int tmp=query(tl,mid);
            if(tmp>lst){
                r=mid-1;
                id=tmp;
                res1=mid;
            }
            else l=mid+1;
        }
        l=0,r=tl-1;mid=0;
        int res2=-2;
        while(l<=r){
            mid=(l+r)/2;
            int tmp=query(mid,tr);
            if(tmp>lst){
                l=mid+1;
                id=tmp;
                res2=mid;
            }
            else r=mid-1;
        }
        if(res1!=-2){
            ans[res1]=lst;vis[lst]=1;
            int cc=1;
            for(int k=id-1;k>lst;k--){
                while(ans[res1-cc]!=-1)++cc;
                ans[res1-cc]=k,vis[k]=1;
                ++cc;
            }
            lst=id;
            tr=res1;
        }
        else{
            ans[res2]=lst;vis[lst]=1;
            int cc=1;
            for(int k=id-1;k>lst;k--){
                while(ans[res2+cc]!=-1)++cc;
                ans[res2+cc]=k,vis[k]=1;
                ++cc;
            }
            lst=id;
            tl=res2;
        }
     }
     int cnt=0;
     for(int i=0;i<n;i++){
        if(ans[i]==-1){
            while(vis[cnt])++cnt;
            ans[i]=cnt;
            vis[cnt]=1;
        }
     }
     return ans;
   }
}

