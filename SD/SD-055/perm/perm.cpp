#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
using ui=unsigned int;
using uli=unsigned long long int;
void init(int,int){}
vector<int> perm(int N) {
  size_t const n=N;
  vector<pair<bool,ui>> val(n,{false,0});
  val[0]={true,query(1,n-1)};
  val[n-1]={true,query(0,n-2)};
  vector<bool> used(n);
  size_t cl=0,cr=n-1;
  used[val[cl].second]=used[val[cr].second]=true;
  while (true){
    assert(val[cl].first&&val[cr].first);
    if (val[cl]<val[cr]){
      while (true){
        --cr;
        if (cl==cr) goto end;
        ui d=query(cl,cr-1);
        if (d<val[cr+1].second){
          val[cr]={true,d};
          used[d]=true;
          break;
        }
        val[cr]={false,val[cr+1].second};
      }
    }else{
      while (true){
        ++cl;
        if (cl==cr) goto end;
        ui d=query(cl+1,cr);
        if (d<val[cl-1].second){
          val[cl]={true,d};
          used[d]=true;
          break;
        }
        val[cl]={false,val[cl-1].second};
      }
    }
  }
  end:;
  vector<int> res(n);
  vector<size_t> poses;
  for (size_t i=0;i<n;++i)
    if (!val[i].first) poses.emplace_back(i);
    else res[i]=val[i].second;
  sort(poses.begin(),poses.end(),[&](size_t px,size_t py){return val[px].second<val[py].second;});
  ui dv=0;
  for (size_t i:poses){
    while (used[dv]) ++dv;
    res[i]=dv++;
  }
  return res;
}
