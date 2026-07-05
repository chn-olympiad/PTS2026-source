#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
int cp,a[501][501];
struct node{
	int i,j,k;
};
vector<node> al;
void init(int c,int t){
	return;	
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	for(int i=1;i<=m;i++) a[u[i]][v[i]]=1;
	int s=m;
	for(int i=1;i<=n-2;i++){
		if(!p) break;
		for(int j=i+1;j<=n-1;j++){
			if(!p) break;
			if(a[i][j]) break;
			for(int k=j+1;k<=n;k++){
				if(!p) break;
				if(!a[i][j]&&!a[j][k]&&!a[i][k]){
					a[i][j]^=1;
					a[j][k]^=1;
					a[i][k]^=1;
					s+=3;
					p--;
					al.push_back({i,j,k});
				}
			}
		}
	}
	for(int lp=1;lp<=4;lp++)
	for(int i=1;i<=n-2;i++){
		if(!p) break;
		int si=0;
		for(int j=i+1;j<=n-1;j++){
			if(!p) break;
			for(int k=j+1;k<=n;k++){
				if(!p) break;
				si=0;
				if(!a[i][j]) si++;
				if(!a[j][k]) si++;
				if(!a[i][k]) si++;
//				cout<<i<<' '<<j<<' '<<k<<endl;
				if(si==2){
					a[i][j]^=1;
					a[j][k]^=1;
					a[i][k]^=1;
					al.push_back({i,j,k});
					s+=1;
					p--;
				}
			}
		}
	}
	cout<<s<<endl;
	report(s);
	for(auto i:al) invert(vector<int>{i.i,i.j,i.k});
}

