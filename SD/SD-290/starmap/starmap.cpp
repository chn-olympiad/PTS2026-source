#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=500;
void init(int c,int t){
	return ;
}
struct p{
	int c,s;
	bool vis[N][N];
};
bool check(int x,int k){
	int s=0;
	while(x){
		if(x&1) {
			s++;
		}
		x>>=1;
	}
	return s==k;
}
void report(int c){
	return ;
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	p cs;
	for(int i=0;i<m;i++){
		cs.vis[u[i]][v[i]]=1;
		cs.vis[v[i]][u[i]]=1;
	}
	cs.s=m;
	queue<p> q;
	q.push(p);
	vector<int> g;
	int ans=0;
	while(!q.empty()){
		int x=q.front().c;
		int S=q.front().s;
		ans=max(ans,S/2);
		bool V[N][N]=q.front().vis;
		q.pop();
		for(int i=0;i<(1<<n)-1;i++){
			if(check(i,k)){
				p t.c=x-1;
				t.s=S;
				t.vis=V;
				int j=i,e=0;
				g.clear();
				while(j){
					if(j&1){
						g.push_back(e);
					}
					e++;
					j>>=1;
				}
				for(int a=0;a<g.size();a++){
					for(int b=a+1;b<g.size();b++){
						t.vis[g[a]][g[b]]=t.vis[g[b]][g[a]]=V[g[a]][g[b]]^1;
						if(t.vis[g[a]][g[b]]) t.s+=2;
						else t.s-=2;
					}
				}
				q.push(t);
			}
		}
	}
	report(ans);
}
