#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int cid,int Tc){

}
vector<int>ans;
int vis[30005];
pair<int,int>pr[30005];
vector<int>perm(int n){
    memset(vis,0,sizeof(vis));
    ans.resize(n);
    for(int i=0;i<n;i++)ans[i]=-1;
    int pos=1,lst=n,res;
    int cnt=0;
    while(pos<n && (res=query(pos,n-1))){
        if(res<lst){
            ans[pos-1]=res;
            pr[++cnt]={res,pos-1};
            vis[res]=1;
            lst=res;
        }
        pos++;
    }
    ans[--pos]=0;
    int qos=n-2;
    lst=n;
    // printf("%d\n",pos);
    while(qos>=pos){
        res=query(0,qos);
        if(res<lst){
            ans[qos+1]=res;
            pr[++cnt]={res,qos+1};
            vis[res]=1;
            lst=res;
        }
        qos--;
    }
    int val=n-1;
    sort(pr+1,pr+cnt+1);
    // for(int i=1;i<=cnt;i++)fprintf(stderr,"%d %d\n",pr[i].first,pr[i].second);
    for(int i=cnt;i>=1;i--){
        if(pr[i].second>pos){
            for(int j=pr[i].second-1;ans[j]==-1;j--){
                while(vis[val])val--;
                ans[j]=val;
                vis[val]=1;
            }
        }
        else{
            for(int j=pr[i].second+1;ans[j]==-1;j++){
                while(vis[val])val--;
                ans[j]=val;
                vis[val]=1;
            }
        }
    }
    for(int i=0;i<n;i++)assert(ans[i]!=-1);
    return ans;
}