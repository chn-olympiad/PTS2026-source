#include<bits/stdc++.h>
#include "perm.h"
namespace Solve_AC{
	using namespace std;
	int n;
	int ans[30005],pre[30005],suf[30005];
	int pre_ask(int x){return (x==n)?n:query(x,n-1);}
	int suf_ask(int x){return (x==1)?n:query(0,x-2);}
	int pre_work(int L){
		int nowp=-1;n=L;pre[0]=n;suf[n+1]=n;
		for(int i=1;i<=n;i++)
			if((pre[i]=pre_ask(i))==0)
				{nowp=i;break;}
		for(int i=(nowp+1);i<=n;i++)	suf[i]=suf_ask(i);
		return nowp;
	}
	int ask(int l,int r){return min(pre[l-1],suf[r+1]);}
	vector<int> solve(int L){
		int p=pre_work(L);ans[p]=0;
		int nowl=p,nowr=p,sum=1;
		vector<int> vis,res;
		while(sum<n){
			if(ask(nowl,n)==sum){
				nowl--;
				while(ask(nowl,nowr)==sum){res.push_back(nowl);nowl--;}
				int now=ask(nowl,nowr);ans[nowl]=sum;sum++;
				while(sum<now){ans[res.back()]=sum;res.pop_back();sum++;}
			}
			else{
				nowr++;
				while(ask(nowl,nowr)==sum){res.push_back(nowr);nowr++;}
				int now=ask(nowl,nowr);ans[nowr]=sum;sum++;
				while(sum<now){ans[res.back()]=sum;res.pop_back();sum++;}
			}
		}
		for(int i=1;i<=n;i++)	vis.push_back(ans[i]);
		return vis;
	}
}
void init(int c,int t){return;}
std::vector<int> perm(int n){return Solve_AC::solve(n);}
