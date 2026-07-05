#include "perm.h"
#include<bits/stdc++.h>
int cc,tt;
void init(int c, int t) {
	cc=c;tt=t;
	return;
}
const int N=3e4+5;
int mx[20][20],lf[N],rg[N],put[N];
bool usd[N];
struct node{
	int vl,ed;
}unus[N];
bool operator < (node xx,node yy){return xx.ed>yy.ed;}
std::vector<int>gin[N];
std::priority_queue<node>ned;
std::vector<int> perm(int n) {
	std::vector<int>p(n);
	if(n<=10){//15pts
		for(int i=0;i<n;i++)p[i]=i;
		for(int i=0;i<n;i++)
			for(int j=i;j<n;j++)mx[i][j]=query(i,j);
		do{
			bool ap[20],flg=1;
			for(int i=0;i<n;i++){
				for(int j=i;j<n;j++){
					for(int k=0;k<=n;k++)ap[k]=0;
					for(int k=i;k<=j;k++)ap[p[k]]=1;
					int res;
					for(int k=0;k<=n;k++)
						if(!ap[k]){res=k;break;}
					flg&=(res==mx[i][j]);
					if(!flg)break;
				}
				if(!flg)break;
			}
			if(flg)break;
		}while(std::next_permutation(p.begin(),p.end()));
		return p;
	}else{//55pts,询问次数严格O(2n)，时间复杂度应该是O(n log n)
		//跑得慢问题在于样例交互库的query上面，不是我的问题
		for(int i=0;i<n;++i)
			lf[i]=query(0,i),rg[i]=query(i,n-1),gin[i].clear();
		memset(put,-1,sizeof put);memset(usd,0,sizeof usd);
		for(int i=1;i<n;i++)if(lf[i]!=lf[i-1])put[i]=lf[i-1];
		for(int i=n-2;i>=0;i--)if(rg[i]!=rg[i+1])put[i]=rg[i+1];
		for(int i=0;i<n;i++)if(put[i]>=0)usd[put[i]]=1;
		for(int i=0;i<n;i++)unus[i].vl=i;
		for(int i=1;i<n;i++)if(lf[i]!=lf[i-1])
			for(int j=lf[i-1]+1;j<lf[i];j++)
				if(!usd[j]){unus[j].ed=i-1;}
		for(int i=n-2;i>=0;i--)if(rg[i]!=rg[i+1])
			for(int j=rg[i+1]+1;j<rg[i];j++)
				if(!usd[j])gin[i+1].emplace_back(j);
		for(int i=0,cnt=0;i<n;i++){
			for(auto x:gin[i])ned.emplace(unus[x]);
			if(put[i]>=0)p[i]=put[i];
			else{
				p[i]=ned.top().vl;
				ned.pop();
			}
		}
		return p;
	}
}
/*
wuhu!燃尽了，极限思考+码力考验，也总算是拿到了65pts
*/