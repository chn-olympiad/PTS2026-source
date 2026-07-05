//#include"grader.cpp"//º«µ√…æµÙ
#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
int Tid,N;
bool b[30002],f[12];
vector<int>a;
int Q[10][10];
void init(int c,int t){Tid=c;return;}
bool dfs(int i){
	if(i==N){
		for(int i=0;i<N;i++){
			memset(f,0,sizeof(f));
			for(int j=i,mex=0;j<N;j++){
				f[a[j]]=1;
				while(f[mex])++mex;
				if(mex!=Q[i][j])return 0;
			}
		}
		return 1;
	}else for(int j=0;j<N;j++)if(!b[j]){
		b[j]=1,a[i]=j;
		if(dfs(i+1))return 1;
		b[j]=0;
	}
	return 0;
}
vector<int>perm(int n){
	N=n,a.resize(n);
	for(int i=0;i<n;i++)b[i]=0;
	if(1<=Tid&&Tid<=3){
		for(int i=0;i<n;i++)for(int j=i;j<n;j++)Q[i][j]=query(i,j);
		dfs(0);
	}else if(9<=Tid&&Tid<=10){
		for(int i=1,y=1,x;i<n;i++){
			x=query(0,i);
			if(x!=y)a[i]=y,b[y]=1,y=x;
		}
		queue<int>q; 
		for(int i=1;i<n;i++)if(!b[i])q.push(i);
		for(int i=1;i<n;i++)if(!a[i])a[i]=q.front(),q.pop();
	}else if(11<=Tid&&Tid<=12){
		int l=0,r=n-1,mid;
		while(l!=r){
			mid=(l+r)>>1;
			if(query(0,mid))r=mid;
			else l=mid+1;
		}
		a[l]=0;
		for(int i=1;i<n;i++)
			if(r==n-1||(l&&query(l-1,r)==i+1))a[l-1]=i,--l;
			else a[r+1]=i,++r;
	}
	return a;
}
