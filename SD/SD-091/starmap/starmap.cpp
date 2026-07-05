#include<bits/stdc++.h>
#include "starmap.h" 
#define ll long long
#define pii pair<int,int>
#define pll pair<ll,ll>
#define pil pair<int,ll>
#define pli pair<ll,int>
#define ull unsigned long long
#define Ckmax(x,y) x=max((x),(y))
#define Ckmin(x,y) x=min((x),(y))
using namespace std;
const int N=0;
const int IINF=0x3f3f3f3f;
const ll LINF=0x3f3f3f3f3f3f3f3fll;

inline void FileIO(){
	freopen("starmap.in","r",stdin);
	freopen("starmap.out","w",stdout);
}

template<typename Type>
inline void read(Type& res){
	Type x=0,f=1;
	char c=getchar();
	while(!isdigit(c)){
		if(c=='-') f=-1;
		c=getchar();
	}
	while(isdigit(c)){
		x=(x<<3)+(x<<1)+(c^48);
		c=getchar();
	}
	res=x*f;
}

int TID,T;

void init(int c, int t){
	TID=c,T=t;
}

bool e[505][505];

void starmap(int n,int m,int K,int p,std::vector<int> u,std::vector<int> v){
	//g++ starmap.cpp grader.cpp -o starmap -std=c++14 -O2 -Wall -Wextra -Wshadow
	memset(e,0,sizeof(e));
	for(int i=0;i<m;i++){
		e[u[i]][v[i]]=1;
		e[v[i]][u[i]]=1;
	}
	vector<vector<int> > ans;
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			if(i==j) continue;
			for(int k=1;k<=n;k++){
				if(i==k||k==j) continue;
				if(!e[i][j]&&!e[i][k]){
					e[i][j]^=1,e[j][i]^=1;
					e[j][k]^=1,e[k][j]^=1;
					e[i][k]^=1,e[k][i]^=1;
					ans.push_back({i,j,k});
//					printf("Invert(%d,%d,%d)\n",i,j,k);
				}
			}
		}
	}
	int cnt=0;
	for(int i=1;i<=n;i++)
		for(int j=i+1;j<=n;j++)
			cnt+=e[i][j];
	report(cnt);
	for(auto &i:ans) invert(i);
}

/*
0 1
6 1 3 20
1 2
*/ 






