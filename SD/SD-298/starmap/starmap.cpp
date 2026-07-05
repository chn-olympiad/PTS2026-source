#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=505;
int hol,pos,sum,t;
bool vis[N][N];
vector<vector<int> >ans;
vector<int> val,tval;
int cnt(int u){
	int res=0;
	while(u){
		res++;
		u^=(u&-u);
	}return res;
}
void starmap(int n, int m, int k, int p,vector<int> u,vector<int> v){
	ans.clear();
	int cn=0;
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++)vis[i][j]=0;
	}for(int i=0;i<m;i++){
		vis[u[i]][v[i]]=vis[v[i]][u[i]]=1;
		cn++;
	}sum=cn,pos=0;
	if(hol>=1&&hol<=2){
		int opt;
		for(int cis=1;cis<=p;cis++){
			tval.clear();
			opt=-1000000000;
			for(int i=0;i<(1<<n);i++){
				val.clear();
				if(cnt(i)!=k)continue;
				int tmp=i;
				for(int j=1;j<=n;j++){
					if(tmp&1)val.push_back(j);
					tmp>>=1;
				}int tcn=0;
				for(int i=0;i<k;i++){
					for(int j=i+1;j<k;j++){
						if(vis[val[i]][val[j]])tcn--;
						else tcn++;
					}
				}if(tcn>opt){
					opt=tcn,tval=val;
				}
			}ans.push_back(tval);
			cn+=opt;
			if(cn>sum){
				sum=cn,pos=cis;
			}for(int i=0;i<k;i++){
				for(int j=i+1;j<k;j++){
					vis[tval[i]][tval[j]]^=1;
				}
			}
		}report(sum);
		for(int i=0;i<pos;i++)invert(ans[i]);
	}else{
		report(sum);
	}
}
