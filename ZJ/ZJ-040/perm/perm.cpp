#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c,int t){}
vector<int> perm(int n){
	vector<int> p,vis;
	p.resize(n),vis.resize(n);
	vector<pair<int,int> > t;
	int h=0;
	for(int i=n-2,lst=-1;i>=0;i--){
		int x=query(0,i);
		if(!x){
			h=i+1;
			break;
		}
		if(x!=lst) p[i+1]=x,vis[x]=1;
		else t.push_back(make_pair(i+1,x));
		lst=x;
	}
	for(int i=1,lst=-1;i<=h;i++){
		int x=query(i,n-1);
		if(x!=lst) p[i-1]=x,vis[x]=1;
		else t.push_back(make_pair(i-1,x));
		lst=x;
	}
	sort(t.begin(),t.end(),[](pair<int,int> u,pair<int,int> v){return u.second>v.second;});
	int c=n-1;
	for(pair<int,int> x:t){
		while(vis[c]) c--;
		p[x.first]=c,vis[c]=1;
	}
	return p;
}