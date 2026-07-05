#include<bits/stdc++.h>
#include "perm.h"
#define ll long long
#define pii pair<int,int>
#define pll pair<ll,ll>
#define pil pair<int,ll>
#define pli pair<ll,int>
#define ull unsigned long long
#define Ckmax(x,y) x=max((x),(y))
#define Ckmin(x,y) x=min((x),(y))
using namespace std;
const int N=3e4+5;
const int IINF=0x3f3f3f3f;
const ll LINF=0x3f3f3f3f3f3f3f3fll;

inline void FileIO(){
	freopen(".in","r",stdin);
	freopen(".ans","w",stdout);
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
int a[N],b[N];
bool vis[N];

void init(int c,int t){
	TID=c,T=t;
}

bool Cmp(int x,int y){
	return b[x]<b[y];
}

std::vector<int> perm(int n){
	//g++ grader.cpp perm.cpp -o perm -std=c++14 -O2 -Wall -Wshadow -Wextra
//	printf("n=%d\n",n);
	memset(a,-1,sizeof(a));
	memset(b,0,sizeof(b));
	memset(vis,0,sizeof(vis));
	int x=n,p=n-1;
	for(int i=1;i<n;i++){
		int y=query(i,n-1);
		if(y<x){
			a[i-1]=y;
			vis[y]=1;
			x=y; 
		}
		else b[i-1]=y;
		if(!y){
			p=i;
			break;
		}
	}
	x=query(0,p-1);
	for(int i=p;i<n;i++){
		int y=(i==n-1)?n:query(0,i);
		if(y>x){
			a[i]=x;
			vis[x]=1;
			x=y;
		}
		else b[i]=x;
	}
//	printf("A0: "); for(int i=0;i<n;i++) printf("%d ",a[i]); puts("");
	x=0;
	vector<int> vec;
	for(int i=0;i<n;i++)
		if(a[i]==-1) vec.push_back(i);
	sort(vec.begin(),vec.end(),Cmp);
	for(int i:vec){
		while(vis[x]) ++x;
		a[i]=x++;
	}
//	printf("A: "); for(int i=0;i<n;i++) printf("%d ",a[i]); puts("");
	vector<int> ans; 
	for(int i=0;i<n;i++) ans.push_back(a[i]);
	return ans;
}

/*
0 1
6
4 2 3 5 0 1

*/










