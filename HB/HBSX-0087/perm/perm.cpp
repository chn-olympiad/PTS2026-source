#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
#define int long long
const int maxn=3e4+5;
int c,t,un[maxn];
void init(int c1,int t1){
    c=c1,t=t1;
}
bool cmp(pair<int,int>a,pair<int,int>b){return a.first<b.first;}
vector<int>perm(int n){
    //0-based!!!
    if(c==9||c==10){
        vector<int>ans(n);
        map<int,int>vis;
        int lst=1,id=0;vis[0]++;
        for(int i=1;i<n;i++){
            int res=query(0,i);
            ans[i]=lst;
            vis[lst]++;
            lst=res;
        }
        int cur=0;
        for(int i=0;i<n;i++){
            if(ans[i]||i==0)continue;
            while(vis[cur])cur++;
            ans[i]=cur;vis[cur]++;
        }
        return ans;
    }
    if(c==1||c==2||c==3){
        int res[20][20]={};
        vector<int>ans(n);
        map<int,int>vis;
        for(int i=0;i<n;i++){
            ans[i]=1e18;
            for(int j=i;j<n;j++){
                res[i][j]=query(i,j);
            }
        }
        for(int i=0;i<n;i++){
            for(int j=i;j<n;j++){
                if(j!=n&&res[i][j]!=res[i][j+1])ans[j+1]=min(ans[j+1],res[i][j]);
                if(i!=0&&res[i][j]!=res[i-1][j])ans[i-1]=min(ans[i-1],res[i][j]);
            }
        }
        for(int i=0;i<n;i++)vis[ans[i]]++;
        int cnt=0;
        for(int i=0;i<n;i++){
            if(ans[i]!=1e18)continue;
            while(vis[cnt])cnt++;
            ans[i]=cnt;vis[cnt]++;
        }
        return ans;
    }
    if(c==11||c==12){
        vector<int>ans(n);
        int lst=n,pos;
        for(int i=n-2;i>=0;i--){
            int res=query(0,i);
            if(res==0){pos=i+1;break;}
            ans[i+1]=res;
        }
        for(int i=1;i<=pos;i++){
            int res=query(i,n-1);
            ans[i-1]=res;
        }ans[pos]=0;
        return ans;
    }
    vector<int>ans(n);
    int pos;map<int,int>vis;
    memset(un,0,sizeof(un));
    vector<pair<int,int> >up;
    vis[0]++;
    for(int i=n-2;i>=0;i--){
        int res=query(0,i);
        if(res==0){pos=i+1;break;}
        vis[res]++;
        ans[i+1]=res;
        if(ans[i+1]==ans[i+2]&&i+2!=n)un[i+1]=1,up.push_back(make_pair(res,i+1));
    }
    for(int i=1;i<=pos;i++){
        int res=query(i,n-1);
        vis[res]++;
        ans[i-1]=res;
        if(ans[i-1]==ans[i-2]&&i-2!=-1)un[i-1]=1,up.push_back(make_pair(res,i-1));
    }ans[pos]=0;int cur=0;vector<int>num;
    for(int i=0;i<n;i++)if(!vis[i])num.push_back(i);
    sort(up.begin(),up.end(),cmp);
    for(int i=0;i<up.size();i++)ans[up[i].second]=num[i];
    return ans;
}
