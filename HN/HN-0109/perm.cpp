#include "perm.h"
#include<vector>
#include<algorithm>
void init(int c,int t){}
bool vis[30005];
int num[30005],l[30005],r[30005];//[l[i],r[i]]是极小的满足出现了0~i所有数的区间
std::vector<int> perm(int n){
    std::vector<int> ans(n);
    int at0;
    for(int i=0;i<n;i++){
        vis[i]=0;
        ans[i]=-1;
        l[i]=-1;r[i]=1145141;
    }
    l[n-1]=0;r[n-1]=n-1;
    for(int i=n-2;i>=0;i--){
        bool tmp=0;
        l[i]=std::max(l[i+1],l[i]);
        r[i]=std::min(r[i+1],r[i]);
        while(r[i]-l[i]>i){
            int x=query(l[i]+1,r[i]);
            if(x==i+1)l[i]++,tmp=1;
            else{
                l[x-1]=std::max(l[x-1],l[i]+1);
                break;
            }
        }
        if(!tmp){
            while(r[i]-l[i]>i){
                int x=query(l[i],r[i]-1);
                if(x==i+1)r[i]--;
                else{
                    r[x-1]=std::min(r[x-1],r[i]-1);
                    break;
                }
            }
        }
    }
    ans[l[0]]=0;vis[0]=1;
    for(int i=1;i<n;i++){
        if(l[i]<l[i-1])ans[l[i]]=i,vis[i]=1;
        else if(r[i]>r[i-1])ans[r[i]]=i,vis[i]=1;
    }
    for(int i=1,le=l[0],ri=r[0];i<n;i++){
        if(!vis[i]){
            while(le>l[i]&&ans[le]!=-1)le--;
            if(ans[le]==-1)ans[le]=i,vis[i]=1;
            else{
                while(ri<r[i]&&ans[ri]!=-1)ri++;
                ans[ri]=i,vis[i]=1;
            }
        }
    }
    return ans;
}
