#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
int ans,ans3[200010][3],tot;
bool h[510],b[510][510];
vector<int> v2[510];
void init(int c, int t) {
    return;
}
bool work3(int n)
{
    bool pd=0;
    for(int i=1;i<=n;i++)
      for(int j=1;j<n;j++)
      {
          if(j==i||b[i][j])continue;
          for(int k=j+1;k<=n;k++)
          {
              if(k==i||b[i][k])continue;
              b[i][j]=b[j][i]=b[i][k]=b[k][i]=pd=1;
              tot++;
              ans3[tot][0]=i;
              ans3[tot][1]=j;
              ans3[tot][2]=k;
              if(!b[j][k])ans+=3;
                else ans+=1;
              b[j][k]=b[k][j]=!b[j][k];
              break;
          }
      }
      return pd;
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v) {
    freopen("starmap.in","r",stdin);
    freopen("starmap.out","w",stdout);
    memset(b,0,sizeof(b));
    for(int i=0;i<m;i++)
        b[u[i]][v[i]]=b[v[i]][u[i]]=1;
    if(k==2){
        for(int i=1;i<=n&&p;i++)
            for(int j=i+1;j<=n&&p;j++)
            if(!b[i][j]){
                b[i][j]=b[j][i]=1;
                tot++;
                p--;
                ans3[tot][0]=i;ans3[tot][1]=j;
            }
        report(tot+m);
        for(int i=1;i<=tot;i++)
          invert(vector<int>{ans3[i][0],ans3[i][1]});
        return;
    }
    if(k==3){
        ans=m;
        tot=0;
        for(int i=1;i<=n;i++)
        {
            v2[i].clear();
            for(int j=1;j<=n;j++)
              if(i!=j&&!b[i][j])v2[i].push_back(j);
        }
        while(work3(n)){}
        report(ans);
        for(int i=1;i<=tot;i++)
            invert(vector<int>{ans3[i][0],ans3[i][1],ans3[i][2]});
        return;
    }
        if(n<=18){
        vector<vector<int> > N;N.clear();
        ans=m;
        while(p){
            bool pd=1;
            for(int i=0;i<(1<<n);i++)
            {
                int sum=0;
                vector<int> node;node.clear();
                for(int j=1;j<=n;j++)
                    if((1<<(j-1))&i)node.push_back(j);
                if(node.size()!=k)continue;
                for(int j=0;j<node.size()-1;j++)
                   for(int l=j+1;l<node.size();l++)
                    if(b[node[j]][node[l]])sum--;
                      else sum++;
                if(sum>0){
                    pd=0;
                    ans+=sum;
                    N.push_back(node);
                    for(int j=0;j<node.size()-1;j++)
                      for(int l=j+1;l<node.size();l++)
                        b[node[j]][node[l]]=!b[node[j]][node[l]];
                    p--;
                }
                if(!p)break;
            }
            if(pd)break;
        }
        report(ans);
        for(auto i:N)
            invert(i);
    }
}
