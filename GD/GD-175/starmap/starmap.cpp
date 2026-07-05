#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
void init(int c, int t) {
    return;
}
vector<vector<int>>mp,opt;
vector<int>nopt;
void initopt(int pos,int lst,int n,int len){
	if(pos==len){
		opt.push_back(nopt);
		return ;
	}
	for(int i=lst+1;i<n;i++){
		nopt.push_back(i);
		initopt(pos+1,i,n,len);
		nopt.pop_back();
	} 
}
map<vector<vector<int>>,vector<int>>dp;
void dfs(vector<vector<int>> a,vector<int>l){
	queue< pair<vector<vector<int>>,vector<int>> >q;
	q.push({a,l});
	while(q.size()){
		auto tmp=q.front();
		q.pop();
		a=tmp.first,l=tmp.second;
		if(dp.find(a)==dp.end()){
			dp[a]=l;
		}
		else{
			continue;
		}
		for(auto nopt:opt){
			int sz=nopt.size();
			for(int i=0;i<sz;i++){
				for(int j=i+1;j<sz;j++){
					a[nopt[i]][nopt[j]]^=1;
				}
			}
			q.push({a,nopt});
			for(int i=0;i<sz;i++){
				for(int j=i+1;j<sz;j++){
					a[nopt[i]][nopt[j]]^=1;
				}
			}
		}
	}

}
void print(vector<vector<int>> a){
	vector<int>op=dp[a];
	if(op.size()==0)return ;

	for(int i=0;i<op.size();i++)for(int j=i+1;j<op.size();j++)a[op[i]][op[j]]^=1;
	print(a);
	for(int i=0;i<op.size();i++)op[i]++;
	invert(op);
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
	mp.clear(),nopt.clear(),opt.clear();dp.clear();
	mp.resize(n);
	for(int i=0;i<n;i++)mp[i].resize(n);
	initopt(0,-1,n,k);
	for(int i=0;i<m;i++){
		mp[u[i]-1][v[i]-1]=mp[v[i]-1][u[i]-1]=1;
	}
	vector<int>tmp;
	dfs(mp,tmp);
	vector<vector<int>>maxx;
	int ans=0;
	for(auto p:dp){
		//cout<<"1\n";
		int cnt=0;
		vector<vector<int>>arr=p.first;
		for(int i=0;i<n;i++){
			for(int j=i+1;j<n;j++)cnt+=arr[i][j];
		}
		if(cnt>ans){
			ans=cnt;
			maxx=arr;
		}
	}
	report(ans);
	print(maxx);
}
