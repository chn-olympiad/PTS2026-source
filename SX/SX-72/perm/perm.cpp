// SXOI2026@shinzanmono
#include"perm.h"
#include<algorithm>
#include<vector>
#include<set>
const int sz=3e4+10;
void init(int c,int t){}
std::vector<int>perm(int n){
  std::vector<int>p(n,-1),pre(n),suf(n);
  pre[0]=suf[n-1]=n;
  int k=1;
  while(k<n&&(pre[k]=query(k,n-1))!=0)k++;
  p[--k]=0;
  for(int i=k;i<n-1;i++)suf[i]=query(0,i);
  std::vector<int>lpos={k},rpos={k};
  for(int i=k+1;i<n;i++)
    if(suf[i]>suf[i-1])p[i]=suf[i-1],rpos.push_back(i);
  for(int i=k-1;i>=0;i--)
    if(pre[i]>pre[i+1])p[i]=pre[i+1],lpos.push_back(i);
  std::set<int>num;
  for(int i=0;i<n;i++)num.insert(i);
  for(int x:p)if(x!=-1)num.erase(x);
  int l=k,r=k;
  while(l>=0&&p[l]!=-1)l--;
  while(r<n&&p[r]!=-1)r++;
  int lpt=0,rpt=0;
  while(lpt<lpos.size()||rpt<rpos.size()){
    if(rpt==rpos.size()||pre[lpos[lpt]]<suf[rpos[rpt]]){
      int x=lpos[lpt++],t=pre[x];
      while(!num.empty()&&*num.begin()<t){
        if(l>x){
          p[l]=*num.begin();
          while(l>=0&&p[l]!=-1)l--;
        }else{
          p[r]=*num.begin();
          while(r<n&&p[r]!=-1)r++;
        }
        num.erase(num.begin());
      }
    }else{
      int x=rpos[rpt++],t=suf[x];
      while(!num.empty()&&*num.begin()<t){
        if(r<x){
          p[r]=*num.begin();
          while(r<n&&p[r]!=-1)r++;
        }else{
          p[l]=*num.begin();
          while(l>=0&&p[l]!=-1)l--;
        }
        num.erase(num.begin());
      }
    }
  }
  return p;
}