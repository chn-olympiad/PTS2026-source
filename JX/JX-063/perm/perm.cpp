#include "perm.h"
const int N=3e4+5;
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    std::vector<int> ans;
    ans.clear();
    int vis[N]={};
    for(int i=1;i<=n;i++)ans.push_back(-1);
    int x=query(1,n-1),mn=x,la=1,t=1,tmp=0,tp=0;
    vis[x]=1;
    ans[0]=x;
    int f=(x==0);
    for(int i=1;i<n;i++){
        if(!f){
            int y=query(i+1,n-1);
            if(y<mn){
                ans[i]=y;
                vis[y]=1;
                mn=y;
                if(mn==0){
                    t=0;
                    while(vis[t])t++;
                    f=1;
                }
            }
        }
        else{
            int y=query(0,i);
            if(f==1){
                int p=tp,flag=0;
                for(int j=i-1;j>0;j--){
                    if(ans[j]!=-1)continue;
                    while(vis[p])p++;
                    tp=p;
                    if(p<y)vis[p]=1,ans[j]=p;
                    else break;
                }
                la=i+1;
                while(vis[t])t++;
                f=2;
            }
            if(y>t){
                vis[t]=1;
                ans[i]=t;
                int p=tp,flag=0;
                for(int j=i-1;j>0;j--){
                    if(ans[j]!=-1)continue;
                    while(vis[p])p++;
                    tp=p;
                    if(p<y)vis[p]=1,ans[j]=p;
                    else break;
                }
                la=i+1;
                while(vis[t])t++;
            }
        }
    }
    t=0;
    for(int i=0;i<n;i++){
        vis[i]=0;
    }
    for(int i=0;i<n;i++){
        if(ans[i]!=-1)vis[ans[i]]=1;
    }
    for(int j=0;j<n;j++){
        if(ans[j]==-1){
           while(vis[t])t++;
            ans[j]=t;
            vis[t]=1;
        }
    }
    return ans;
}
