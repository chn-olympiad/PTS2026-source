#include "perm.h"
#include<vector>
#include<cstdio>
#include<cstring>
#include<iostream>
#include<algorithm>
#define int long long
using namespace std;
const int N=1e2+5,INF=1e9;
int cnt,a[N][N],t[N],s[N],ou[N];
void init(int c,int t){
	return;
}
bool cmp(int x,int y){
	return t[x]>t[y];
}
std::vector<int> perm(int n){
	cnt++;
	memset(t,0,sizeof t);
	memset(ou,0,sizeof ou);
	vector<int> ret;
	for(int i=1;i<=n;i++){
		s[i]=i-1;
	}
	int x=query(0,n-2);
	for(int i=1;i<=n-1;i++){
		a[x][i]=cnt;
	}
	x=query(1,n-1);
	for(int i=2;i<=n;i++){
		a[x][i]=cnt;
	}
	for(int l=2;l<n;l++){
		for(int r=l;r<n;r++){
			x=query(l-1,r-1);
			for(int i=l;i<=r;i++){
				a[x][i]=cnt;
			}
		}
	}
	for(int i=0;i<=n-1;i++){
		for(int j=1;j<=n;j++){
			t[i]+=(a[i][j]==cnt);
		}
	}
	sort(s+1,s+n+1,cmp);
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			if(a[s[i]][j]!=cnt){
				ou[j]=s[i];
				for(int k=0;k<n;k++){
					a[k][j]=cnt;
				}
				break;
			}
		}
	}
	for(int i=1;i<=n;i++){
		ret.push_back(ou[i]);
	}
	return ret;
}
