#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N=500+5;
int hv[N],mp[N][N],flag,ans,lst;
vector<int> qwq;
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, vector<int> u,vector<int> v) {
    for(int i=1;i<=n;i++)hv[i]=n-1;
    for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)mp[i][j]=1;
    for(int i=0;i<m;i++)hv[u[i]]--,hv[v[i]]--,mp[min(u[i],v[i])][max(u[i],v[i])]=0;
    ans=m;
    while(1)
    {
        flag=0;
        for(int i=1;i<=n;i++)
        {
            if(hv[i]>=2)
            {
                flag=i;
                break;
            }
        }
        if(!flag)break;
        lst=-1;
        for(int i=1;i<=n;i++)
        {
            if(mp[min(i,flag)][max(i,flag)]&&lst==-1)lst=i;
            else if(mp[min(i,flag)][max(i,flag)])
            {
                if(!mp[min(i,lst)][max(i,lst)])
                {
                    hv[flag]-=2;
                    mp[min(i,flag)][max(i,flag)]=0;
                    mp[min(lst,flag)][max(lst,flag)]=0;
                    mp[min(i,lst)][max(i,lst)]=1;
                    ans++;
                    break;
                }
                else
                {
                    hv[flag]-=2;
                    hv[lst]-=2;
                    hv[i]-=2;
                    mp[min(i,flag)][max(i,flag)]=0;
                    mp[min(lst,flag)][max(lst,flag)]=0;
                    mp[min(i,lst)][max(i,lst)]=0;
                    ans++;
                    break;
                }
            }
        }
//        cout<<"is:"<<ans<<endl;
    }
    report(ans);
    for(int i=1;i<=n;i++)hv[i]=n-1;
    for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)mp[i][j]=1;
    for(int i=0;i<m;i++)hv[u[i]]--,hv[v[i]]--,mp[min(u[i],v[i])][max(u[i],v[i])]=0;
    ans=m;
    while(1)
    {
        flag=0;
        for(int i=1;i<=n;i++)
        {
            if(hv[i]>=2)
            {
                flag=i;
                break;
            }
        }
        if(!flag)break;
        lst=-1;
        for(int i=1;i<=n;i++)
        {
            if(mp[min(i,flag)][max(i,flag)]&&lst==-1)lst=i;
            else if(mp[min(i,flag)][max(i,flag)])
            {
                if(!mp[min(i,lst)][max(i,lst)])
                {
                    hv[flag]-=2;
                    mp[min(i,flag)][max(i,flag)]=0;
                    mp[min(lst,flag)][max(lst,flag)]=0;
                    mp[min(i,lst)][max(i,lst)]=1;
                    ans++;
                }
                else
                {
                    hv[flag]-=2;
                    hv[lst]-=2;
                    hv[i]-=2;
                    mp[min(i,flag)][max(i,flag)]=0;
                    mp[min(lst,flag)][max(lst,flag)]=0;
                    mp[min(i,lst)][max(i,lst)]=0;
                    ans++;
                }
                qwq.clear();
                qwq.push_back(i);
                qwq.push_back(flag);
                qwq.push_back(lst);
                invert(qwq);
                break;
            }
        }
    }
}
