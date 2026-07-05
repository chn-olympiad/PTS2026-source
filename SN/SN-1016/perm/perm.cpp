#include "perm.h"
#include<bits/stdc++.h>
const int N=25+5;
int fl=0;
void init(int c, int t) {
	if(c<=3)fl=1;
    return ;
}
int v[N],a[N],s[N][N],ok;
bool chk(int n){
//	if(a[0]==4 && a[1]==2){
//		for(int i=0;i<n;i++)std::cout<<a[i]<<' ';
//		std::cout<<'\n';	
//	}
//	
	
	for(int l=0;l<n;l++)for(int r=l;r<n;r++){
		int num[105]={0};
		for(int i=l;i<=r;i++)num[a[i]]++;
		int ret=n;
		for(int i=0;i<n;i++){
			if(num[i]==0){
				ret=i;
				break;
			}
		}
		//if(a[0]==4 && a[1]==2)std::cout<<l<<' '<<r<<' '<<ret<<' '<<s[l][r]<<'\n'; 
		if(ret!=s[l][r])return false;
	}
	return true;
	
}
void dfs(int now,int n){
	if(now==n){
		if(chk(n))ok=1;
		return ;
	}
	for(int i=0;i<n;i++)if(v[i]==0){
		v[i]=1;
		a[now]=i;
		dfs(now+1,n);
		if(ok==1)return ;
		v[i]=0;
	}
}
std::vector<int> perm(int n) {
	std::vector<int>ret(n);	
	for(int i=0;i<n;i++)for(int j=i;j<n;j++)s[i][j]=query(i,j);
	for(int i=0;i<n;i++)v[i]=a[i]=0;
	ok=0;
	dfs(0,n);

	for(int i=0;i<n;i++)ret[i]=a[i];
	return ret;
}
