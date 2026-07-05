#include<bits/stdc++.h>
#include"starmap.h"

int cid,T;
int deg[505];bool b[505][505];

void init(int c,int t){
	cid=c;T=t;
}

void invert3(int x,int y,int z){
	std::vector<int>s;s.push_back(x);s.push_back(y);s.push_back(z);
	invert(s);
}

void starmap(int n,int m,int k,int p,std::vector<int>u,std::vector<int>v){
	if(k==3){
		int cnt=0;for(int i=1;i<=n;i++)deg[i]=n-1;
		for(int i=0;i<m;i++){
			deg[u[i]]--;deg[v[i]]--;b[u[i]][v[i]]=b[v[i]][u[i]]=1;
		}
		for(int i=1;i<=n;i++)cnt+=(deg[i]&=1);
		report(n*(n-1)/2-cnt/2);
		for(int i=1;i<=n;i++){
			int lst=0;
			for(int j=i+1;j<=n;j++)if(!b[i][j]){
				if(lst){
					invert3(i,lst,j);
					b[i][lst]^=1;b[i][j]^=1;b[lst][j]^=1;
					b[lst][i]^=1;b[j][i]^=1;b[j][lst]^=1;
					lst=0;
				}
				else lst=j;
			}
			if(lst){
				if(!deg[lst]){
					int rem;
					for(int j=i+1;j<=n;j++)if(deg[j]){rem=j;break;}
					invert3(i,lst,rem);
					b[i][lst]^=1;b[i][rem]^=1;b[lst][rem]^=1;
					b[lst][i]^=1;b[rem][i]^=1;b[rem][lst]^=1;
					lst=rem;
				}
				deg[lst]^=1;
			}
		}
		for(int i=1;i<=n;i++){
			deg[i]=0;
			for(int j=1;j<=n;j++)b[i][j]=0;
		}
		return;
	}
	if(k&1){
		int cnt=0;for(int i=1;i<=n;i++)deg[i]=n-1;
		for(int i=0;i<m;i++){
			deg[u[i]]--;deg[v[i]]--;b[u[i]][v[i]]=b[v[i]][u[i]]=1;
		}
		for(int i=1;i<=n;i++)cnt+=(deg[i]&=1);
		cnt=n*(n-1)/2-cnt/2;
		if(k%4==3)report(cnt);else report(cnt-((cnt^m)&1));
		for(int i=1;i<=n;i++){
			deg[i]=0;
			for(int j=1;j<=n;j++)b[i][j]=0;
		}
		return;
	}
	if(k%4==0)report(n*(n-1)/2-(((n*(n-1)/2)^m)&1));else report(n*(n-1)/2);
}

// g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
