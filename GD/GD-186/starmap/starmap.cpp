#include"starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int,int){}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
  bool e[n][n],opt[n][n];
  memset(e,0,sizeof(e)),memset(opt,0,sizeof(opt));
  for(int i=0;i<m;i++)e[u[i]-1][v[i]-1]=1;
  for(int i=1;i<n;i++)for(int j=i+1;j<n;j++)if(!e[i][j])e[i][j]^=1,e[0][i]^=1,e[0][j]^=1,opt[i][j]=1;
  int ans=0;
  vector<int>q;
  for(int i=1;i<n;i++)if(!e[0][i])q.push_back(i);
  for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)ans+=e[i][j];
  report(ans+q.size()/2);
  while(q.size()>1)opt[*----q.end()][q.back()]^=1,q.pop_back(),q.pop_back();
  for(int i=1;i<n;i++)for(int j=i+1;j<n;j++)if(opt[i][j])invert(vector<int>{1,i+1,j+1});
}
