#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
#define lowbit(x) (x&(-x))
#define pop __builtin_popcount
#define pb emplace_back
void init(int c, int t){return;}
int e[50],pp[50];
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v){
	for(int i=0;i<m;++i)e[u[i]-1]|=1<<(v[i]-1),e[v[i]-1]|=1<<(u[i]-1);
	int limit=1<<n;
	vector<int>vec;
	for(int s=0;s<limit;++s){
	  if(pop(s)==k)continue;
	  vec.pb(s);
	}
	int len=vec.size(),ans=m;
	limit=1<<len;
	for(int s=0;s<limit;++s){
	  for(int i=0;i<n;++i)pp[i]=e[i];
	  for(int i=0;i<len;++i){
		if((s>>i)&1){
		  for(int j=0;j<n;++j){
			if((vec[i]>>j)&1)
			  pp[j]^=vec[i]^(1<<j);
		  }
		}
	  }
	  int cnt=0;
	  for(int i=0;i<n;++i)
	  for(int j=i+1;j<n;++j)
		cnt+=(pp[i]>>j)&1;
	  ans=max(ans,cnt);
	}
	report(ans);
}
/*
不太好下手啊

打表观察一下答案吧

先把暴力写了
*/