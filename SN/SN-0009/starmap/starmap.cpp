#include "starmap.h"

#include<bits/stdc++.h>

using namespace std;

void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
	int num[n][n];
	int cnt=0;
	for(int i=0;i<n;i++){
		for(int j=i+1;j<n;j++){
			num[i][j]=cnt;
			cnt++;
		}
	}
	vector<pair<int,int>> changes;
	for(int s=0;s<(1<<n);s++){
		if(__builtin_popcount(s)==k){
			int ss=0;
			for(int i=0;i<n;i++){
				for(int j=i+1;j<n;j++){
					if((s&(1<<i))&&(s&(1<<j))){
						ss|=(1<<num[i][j]);
					}
				}
			}
			changes.push_back(make_pair(ss,s));
		}
	}
	bool visited[1<<cnt];
	for(int i=0;i<cnt;i++){
		visited[i]=0;
	}
	pair<int,int> last[1<<cnt];
	int s=0;
	for(int i=0;i<m;i++){
		int v1=u[i],v2=v[i];
		if(v1>v2){
			swap(v1,v2);
		}
		v1--;
		v2--;
		s|=1<<(num[v1][v2]);
	}
	visited[s]=1;
	queue<int> q;
	q.push(s);
	while(!q.empty()){
		int front=q.front();
		q.pop();
//		cerr<<front<<" "<<i.first<<" "<<i.second<<"\n";
		for(auto i:changes){
			if(visited[front^i.first]==0){
				visited[front^i.first]=1;
				q.push(front^i.first);
				last[front^i.first]=i;
			}
		}
	}
	int mx=0;
	for(int i=0;i<(1<<cnt);i++){
		if(visited[i]&&__builtin_popcount(i)>__builtin_popcount(mx)){
			mx=i;
		}
	}
	report(__builtin_popcount(mx));
	while(mx!=s){
		vector<int> ret;
		for(int i=0;i<n;i++){
			if(last[mx].second&(1<<i)){
				ret.push_back(i+1);
			}
		}
		invert(ret);
		mx^=last[mx].first;
	}
	return;
}
