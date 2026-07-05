#include<bits/stdc++.h>
#include"starmap.h"
using namespace std;
const int N=25;
const int M=1e5+10;
int C,T;
void init(int c,int t){
	C=c,T=t;
    return;
}
vector<vector<int>> v;
void dfs(int x,int y,int n,int k,vector<int> nxt){
	if(y>k) return;
	if(x==n+1){
		if(y==k) v.push_back(nxt);
		return;
	}
	dfs(x+1,y,n,k,nxt);
	nxt.push_back(x);
	dfs(x+1,y+1,n,k,nxt);
}
struct node{
	int cnt,st;
	map<int,bool> vis;
	map<pair<int,int>,bool> now;
};
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> vv){
	if(C>4){
		report(n*(n-1)/2);
		vector<int> aa(k);
		invert(aa);
		return; 
	}
	v.clear();
	vector<int> oo;
	dfs(1,0,n,k,oo);
	map<pair<int,int>,bool> mp;
	map<int,bool> vi;
	map<map<int,bool>,bool> V;
	int cnt=0;
	for(int i=0;i<u.size();i++){
		if(u[i]>=vv[i]) swap(u[i],vv[i]);
		mp[{u[i],vv[i]}]=1,cnt++; 
	}
	for(int i=0;i<v.size();i++) vi[i]=0;
	node tmp,ans;
	ans.cnt=0;
	tmp.cnt=cnt,tmp.vis=vi,tmp.now=mp,tmp.st=0;
	queue<node> q; 
    q.push(tmp);
    while(!q.empty()){
    	tmp=q.front();
    	q.pop();
    	if(tmp.st>p) continue;
    	if(tmp.cnt>ans.cnt) ans=tmp;
    	if(V[tmp.vis]) continue;
    	for(int i=0;i<v.size();i++){
    		if(!tmp.vis[i]){
    			node nxt=tmp;
    			nxt.st++;
    			nxt.vis[i]=1;
    			for(int k=0;k<v[i].size();k++){
    				for(int j=k+1;j<v[i].size();j++){
    					int x=v[i][k],y=v[i][j];
    					if(x>=y) continue;
    					if(!nxt.now[{x,y}]) nxt.cnt++;
						else nxt.cnt--;
						nxt.now[{x,y}]^=1; 
					}
				}
				q.push(nxt);
			}
		}
	}
	cout<<ans.cnt<<endl;
	report(ans.cnt);
	for(int i=0;i<v.size();i++)
		if(ans.vis[i])
			invert(v[i]);
}
