#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
mt19937 rng(time(NULL));
void init(int c, int t) {
	return;
}
int a[505][505];
int n,m,k,LIM,ALL;
int deg[505];
void clear(){
	for(int i=1;i<=n;++i){
		for(int j=1;j<=n;++j) a[i][j]=0;
		deg[i]=0;
	}
}
void K3(){
	int lst=0;
	for(int i=1;i<=n;++i){
		if(deg[i]&1){
			if(!lst) lst=i;
			else{
				a[lst][i]^=1;
				a[i][lst]^=1;
				lst=0;
			}
		}
	}
	for(int i=1;i<=n;++i){
		int lst=0;
		for(int j=i+1;j<=n;++j)if(a[i][j]){
			if(!lst) lst=j;
			else{
				invert((vector<int>){i,lst,j});
				a[lst][j]^=1;
				a[j][lst]^=1;
				a[i][j]^=1;
				a[j][i]^=1;
				a[i][lst]^=1;
				a[lst][i]^=1;
				lst=0;
			}
		}
	}
}
void C4(int p,int q,int r,int s){
	vector<int> vc;
	int need=k-2;
	for(int i=1;i<=n;++i){
		if(i!=p&&i!=q&&i!=r&&i!=s){
			vc.push_back(i);
			--need;
			if(!need) break;
		}
	}
	vc.push_back(p);vc.push_back(q);invert(vc);vc.pop_back();vc.pop_back();
	vc.push_back(q);vc.push_back(r);invert(vc);vc.pop_back();vc.pop_back();
	vc.push_back(r);vc.push_back(s);invert(vc);vc.pop_back();vc.pop_back();
	vc.push_back(s);vc.push_back(p);invert(vc);vc.pop_back();vc.pop_back();
}
void RML3_4(int x,int y,int z){
	int u=0,v=0;
	for(int i=1;i<=n;++i){
		if(i!=x&&i!=y&&i!=z){
			if(!u) u=i;
			else if(!v) v=i;
		}
	}
	invert((vector<int>){x,y,u,v});
	invert((vector<int>){x,z,u,v});
	C4(y,v,z,u);
}
void RM2E_4(int x,int y,int u,int v){
	if(x==u) RML3_4(x,y,v);
	else if(x==v) RML3_4(x,y,u);
	else if(y==u) RML3_4(y,x,v);
	else if(y==v) RML3_4(y,x,u);
	else{
		invert((vector<int>){x,y,u,v});
		C4(x,u,y,v);
	}
}
void N8(){
	if(k==2){
		for(int i=1;i<=n;++i)
			for(int j=i+1;j<=n;++j){
				if(a[i][j]) invert((vector<int>){i,j});
			}
		return;
	}
	if(k==4){
		int lsti=0,lstj=0;
		for(int i=1;i<=n;++i){
			for(int j=i+1;j<=n;++j){
				if(a[i][j]){
					if(!lsti) lsti=i,lstj=j;
					else{
						RM2E_4(i,j,lsti,lstj);
						lsti=lstj=0;
					}
				}
			}
		}
		return;
	}
}
void starmap(int N, int M, int K, int P, std::vector<int> U,
std::vector<int> V) {
	n=N;
	k=K;
	LIM=P;
	clear();
	ALL=n*(n-1)/2;
	for(int i=0;i<M;++i){
		int x=U[i],y=V[i];
		a[x][y]=a[y][x]=1;
	}
	m=ALL-M;
	for(int i=1;i<=n;++i)
		for(int j=1;j<=n;++j)if(i!=j){
			a[i][j]^=1;
			if(a[i][j]==1) ++deg[i];
		}
	// for(int i=1;i<=n;++i) cerr<<deg[i]<<" ";cerr<<"\n";
	if(k%4==2){
		report(ALL);
	}else if(k%4==0){
		report(ALL-(m&1));
	}else if(k%4==3){
		int cnt=0;
		for(int i=1;i<=n;++i)if(deg[i]&1) ++cnt;
		report(ALL-cnt/2);
		if(k==3){
			K3();
			return;
		}
	}else{
		int cnt=0;
		for(int i=1;i<=n;++i)if(deg[i]&1) ++cnt;
		// cerr<<cnt<<"\n";
		cnt/=2;
		if((m-cnt)&1) ++cnt;
		if(cnt==1) cnt=3;
		report(ALL-cnt);
	}
	if(n<=8){
		N8();
		return;
	}
}
/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
*/