#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+10;
const int NP=15;
int C,T;
typedef long long ll;
typedef double db;
int a[N];
int vis[N];
int visx[NP];
int lst[N];
int b[NP][NP];
int d[NP];
int g[NP];
int u;
vector<int> ans;
queue<int> opx;
int nk;
int h;
int ansop;
deque<int> du;
void init(int c, int t){
	C=c;
	T=t;
	return ;
}
int x_mex(int l,int r,int y){
	int v;
	for(int i=l;i<=r;i++){
		g[d[i]]=1;
	}
	for(int i=0;i<=y;i++){
		if(!g[i]){
			v=i;
			break;
		}
	}
	for(int i=0;i<y;i++){
		g[i]=0;
	}
	return v;
}
void dfs(int x,int y,int z){
	if(ansop){
		return ;
	}
	if(x>=y){
		for(int l=0;l<=z;l++){
			for(int r=z;r<y;r++){
				if(x_mex(l,r,y)!=b[l][r]){
					return ;
				}
			}
		}
		for(int i=0;i<y;i++){
			ans.push_back(d[i]);
		}
		ansop=1;
		return ;
	}
	else if(x==z){
		d[x]=0;
		visx[0]=1;
		dfs(x+1,y,z);
		d[x]=0;
		visx[0]=0;
	}
	for(int i=1;i<y;i++){
		if(!visx[i]){
			d[x]=i;
			visx[i]=1;
			dfs(x+1,y,z);
			d[x]=0;
			visx[i]=0;
		}
	}
}
std::vector<int> perm(int n){
	if(!ans.empty()){
		ans.clear();
	}
	while(!opx.empty()){
		opx.pop();		
	}
	if(C==9||C==10){
		for(int i=0;i<=n-1;i++){
			lst[i]=0;
			vis[i]=0;
			
		}
		for(int i=0;i<=n-1;i++){
			a[i]=query(0,i);
			vis[a[i]]=i;
		}
		for(int i=0;i<=n-1;i++){
			if(!vis[i]){
				opx.push(i);
			}
			else{
				lst[vis[i]+1]=i;
			}
			vis[i]=0;
		}
		for(int i=0;i<=n-1;i++){
			if(lst[i]){
//				cout<<lst[i]<<" ";
				ans.push_back(lst[i]);
				lst[i]=0;
			}
			else{
				u=opx.front();
//				cout<<u<<" ";
				opx.pop();
				ans.push_back(u);
			}
		}
//		for(auto it:ans){
//			cout<<it<<" ";
//		}
		return ans;
	}
	else if(C<=3){
		ansop=0;
		for(int i=0;i<=n-1;i++){
			for(int j=i;j<=n-1;j++){
				b[i][j]=query(i,j);
				if(i==j&&b[i][j]==1){
					u=i;
				}
			}
		}
		dfs(0,n,u);
		return ans;
	}
	else if(C==11||C==12){
		int l=1;
		int r=n;
		int ansx=0;
		while(l<=r){
			int mid=(l+r)/2;
			if(query(0,mid-1)>0){
				ansx=mid-1;
				r=mid-1;
			}
			else{
				l=mid+1;
			}
		}
		du.push_back(0);
		l=ansx;
		r=ansx;
//		cerr<<ansx<<endl; 
		int y_mex=1;
		for(int i=0;i<=n-1;i++){
			if(r==n-1){
				for(int j=l-1;j>=0;j--){
					du.push_front(y_mex);
					y_mex++;
				}
				break;
			}
			if(l==0){
				for(int j=r+1;j<=n-1;j++){
					du.push_back(y_mex);
					y_mex++;
				}
				break;
			}
			if(query(l,r+1)==y_mex+1){
				r++;
				du.push_back(y_mex);
				y_mex++;
			}
			else{
				l--;
				du.push_front(y_mex);
				y_mex++;
			}
		}
		while(!du.empty()){
			ans.push_back(du.front());
			du.pop_front();
		}	
		return ans;
	}
}
/*
in1:
9 6
7
0 2 1 4 5 3 6
7
0 6 5 4 3 2 1
7
0 1 2 3 4 5 6
7
0 2 1 4 5 3 6
7
0 3 2 6 1 4 5
7
0 1 4 5 2 3 6
in2:
11 3
6
5 2 1 0 3 4
6
5 4 3 2 1 0
6
0 1 2 3 4 5
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
*/
