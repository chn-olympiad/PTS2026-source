#include"perm.h"
using namespace std;
void init(int c,int t){}
vector<int>perm(int n){
	vector<int>p(n),vis(n,-1);int lst=1e9,x=n-1;
	for(int i=1;i<n;i++){
		int o=query(i,n-1);
		if(o==lst)continue;vis[o]=i-1;
		p[i-1]=lst=o;if(!o){x=i-1;break;}
	}
	lst=1e9;
	for(int i=n-2;i>=x;i--){
		int o=query(0,i);if(o==lst)continue;
		p[i+1]=lst=o,vis[o]=i+1;
	}
	vector<int>v;int l=x,r=x;
	for(int i=1;i<n;i++){
		if(~vis[i]){
			if(l>vis[i]){
				for(int j=vis[i]+1;j<l;j++)v.emplace_back(j);
				l=vis[i];
			}else{
				for(int j=r+1;j<vis[i];j++)v.emplace_back(j);
				r=vis[i];
			}
		}
		else p[v.back()]=i,v.pop_back();
	}
	return p;
}
