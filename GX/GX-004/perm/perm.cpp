#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=110;

vector<int> ANS;
int qN;

void init(int c,int t)
{return (void)( qN=c );}

int x[N],len;
bool vis[N],s[N];
bool dfs(int i)
{
    if(i==len)
    {
        for(int l=0;l<len;l++)
         for(int r=l+1;r<len;r++)
          {
              int mex=0;
              for(int p=0;p<len;p++) s[p]=0;
              for(int k=l;k<=r;k++) s[x[k]]=1;
              for(int p=0;p<len;p++)
                if(!s[p]) { mex=p;break; }
              if(query(l,r)!=mex)
                return false;
          }
          for(int j=0;j<len;j++)
            ANS.push_back(x[j]);
          return true;
    }
    for(int p=0;p<len;p++)
      if(!vis[p])
      {
          vis[p]=true; x[i]=p;
          if(dfs(i+1))
            return true;
        vis[p]=false;
      }
    return false;
}

vector<int> perm(int n)
{
    len=n;
    vector<int> ans;
	if(n==1) ans.push_back(0);
	else if(qN==11 || qN==12)
    {
        int pos=1;
        while(pos<n-1)
        {
            int mex=query(pos,n-1);
            ans.push_back(mex);
            if(!mex) break;
            pos++;
        }
        pos--;
        while(pos<n-1)
        {
            int mex=query(0,pos);
            ans.push_back(mex);
            pos++;
        }
    }
    else
    {
        for(int i=0;i<n;i++) vis[i]=0;
        for(int i=0;i<n;i++) x[i]=-1;
        dfs(0);
    }
	return ans;
}
