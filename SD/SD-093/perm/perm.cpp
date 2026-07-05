#include "perm.h"
void init(int c, int t){
	return;
}
int id[30004],bo[30004];
std::vector<int> a;
void dfs(int i,int &l,int &r,int n){
	int x=0;
	if(i>=n||!i)return;
		if(id[i]>r){
			for(int j=r+1;j<n;j++){
				x=query(l,j);
				if(x!=i){
					a[j]=i;bo[i]=1;
					r=j;
					break;
				}
			}
		}
		else{
			for(int j=l-1;j>=0;j--){
				x=query(j,r);
				if(x!=i){
					a[j]=i;bo[i]=1;
					l=j;
					break;
				}
			}
		}
	dfs(x,l,r,n);
}
std::vector<int> perm(int n){
	int l=0,r=0;a.clear();
	std::vector<int> p(n);
	for(int i=0;i<n;i++){
		if(!p[i])l=r=i;
		id[p[i]]=i;bo[i]=0;a.push_back(0);
	}
	int chu=l;query(l,r);bo[0]=1;
	dfs(1,l,r,n);
	int lt=0;
	for(int i=0;i<n;i++){
			if(!bo[i]){
				lt=i;break;
			}
	}
	for(int i=0;i<n;i++){
		if(!a[i]&&i!=chu){
			a[i]=lt;lt++;
			while(lt<n&&bo[lt])lt++;
		}
	}
	return a;
}
//TeamA$2026SX_Day2*AC~
//-std=c++14 -O2 -Wall -Wl,--stack=1000000000 
