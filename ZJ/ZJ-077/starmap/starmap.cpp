#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
int C,T,dp[505][505],ct,K,N;
vector<int>g[124755];
void init(int c,int t){
	C=c,T=t;
	return;
}vector<int>s;
bool calc(){
//	if(s[0]==4)cerr<<"??????????::::::"<<s[0]<<' '<<s[1]<<'\n';
	int ans=0;//if(s[0]==1&&s[1]==3)cerr<<"____\n";
	for(int i=0;i<K;i++){
		for(int j=i+1;j<K;j++){
			
			if(dp[s[i]][s[j]])ans--;
			else ans++;
		}
	}//if(s[0]==1&&s[1]==3)cerr<<ans<<"____\n";
	return ans>0;
}bool flg;
void dfs(int u){
	if(flg)return;
	if(u==K){
		if(calc())flg=true;
		return;
	}
	for(int i=((u==0)?1:(s[u-1]+1));i<=N;i++){
		if(flg)return;
		s[u]=i;//if(u==1)cerr<<u<<' '<<(s[u-1])<<' '<<i<<'\n';
		dfs(u+1);if(flg)return;
	}
}
int ccx(){int ans=0;
	for(int i=0;i<K;i++){
		for(int j=i+1;j<K;j++){
			if(dp[s[i]][s[j]])ans--;
			else ans++;
			dp[s[i]][s[j]]=!dp[s[i]][s[j]];
		}
	}return ans;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
	K=k;N=n;ct=0;
	memset(dp,0,sizeof dp);s.clear();s.resize(k);
	for(int i=0;i<m;i++)dp[u[i]][v[i]]=1;
	for(int i=1;i<=p;i++){
		flg=false;s.clear();s.resize(k);
		dfs(0);//cerr<<"????:: "<<i<<' '<<flg<<'\n';
	//	for(auto y:s)cerr<<y<<' ';
		if(flg)m+=ccx(),g[++ct]=s;
		else break;
	}
	report(m);//cerr<<m<<'\n';
	for(int i=1;i<=ct;i++){
	//	for(auto y:g[i])cerr<<y<<' ';cerr<<'\n';
		invert(g[i]);
	}
}