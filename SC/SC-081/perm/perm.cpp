#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
void init(int c,int t){
	return;
}
const int N=110;
int q[N],p[N],g[N][N],f[N][N];
bool st[N];
vector<int> ans;
vector<int> perm(int n){
	ans.clear();
	for(int i=0;i<n;i++)
		for(int j=i;j<n;j++) g[i][j]=g[j][i]=query(i,j);
	int pos0=0;
	int L=0,R=n-1;
	while(L<=R){
		int mid=(L+R)>>1;
		if(g[0][mid]>0) pos0=mid,R=mid-1;
		else L=mid+1;
	}
	int pos1=0;
	if(g[0][pos0]>1){
		L=0,R=pos0-1;
		while(L<=R){
			int mid=(L+R)>>1;
			if(g[mid][pos0]>1) pos1=mid,L=mid+1;
			else R=mid-1;
		}
	}
	else{
		L=pos0+1,R=n-1;
		while(L<=R){
			int mid=(L+R)>>1;
			if(g[pos0][mid]>1) pos1=mid,R=mid-1;
			else L=mid+1;
		}
	}
	for(int i=0;i<n-2;i++) q[i]=i+2;
	do{
		int m=0;
		for(int i=0;i<n;i++){
			if(i==pos0) p[i]=0;
			else if(i==pos1) p[i]=1;
			else p[i]=q[m++];
		}
		for(int i=0;i<n;i++){
			int now=0;
			for(int j=0;j<n;j++) st[j]=false;
			for(int j=i;j<n;j++){
				st[p[j]]=true;
				while(st[now]) now++;
				f[i][j]=now;
			}
		}
		bool flag=true;
		for(int i=0;i<n;i++)
			for(int j=i;j<n;j++) if(f[i][j]!=g[i][j]) flag=false;
		if(flag){
			for(int i=0;i<n;i++) ans.push_back(p[i]);
			break;
		}
	}while(next_permutation(q,q+n-2));
    return ans;
}
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static