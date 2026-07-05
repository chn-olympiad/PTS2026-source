#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
void init(int c,int t){
	return ;
}
int a[105][105];
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	srand(time(0));
	memset(a,0,sizeof a);
	int ans=0;
	for(int i=1;i<=m;i++){
		int x=u[i-1],y=v[i-1];
		a[x][y]=1;
		a[y][x]=1;
		ans+=2;
	}
	int res=ans;
	vector<int> vv;
	vv.push_back(0); 
	for(int i=1;i<=n;i++){
		vv.push_back(i);
	}
	for(int i=1;i<=10000;i++){
		for(int j=1;j<=10;j++) swap(vv[rand()%n+1],vv[rand()%n+1]);
		for(int j=1;j<=k;j++){
			for(int w=1;w<=k;w++){
				if(j==w) continue;
				if(a[vv[j]][vv[w]]) a[vv[j]][vv[w]]=0,ans--;
				else a[vv[j]][vv[w]]=1,ans++;
			}
		}
		if(ans>res){
			res=ans;
		}
	}
	report(res/2);
}
