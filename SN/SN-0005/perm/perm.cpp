#include<bits/stdc++.h>
//#define int long long
#define vi vector<int>
#define pr pair<int,int>
#define fi first
#define se second
#define pb push_back
#define ptn putchar('\n')
#define For(i,l,r) for(int i=l;i<=r;i++)
#define Rof(i,r,l) for(int i=r;i>=l;i--)
#include "perm.h"
using namespace std;
const int N=3e4+10,inf=1e9;int TT=1,TID,tcase;
int n,a[N],b[N];
//int ask(int l,int r){
//	printf("? %d %d\n",l,r);
//	int c;
//	scanf("%d",&c);
//	return c;
//}
void init(int c,int t){
	
}
vi g[N];
std::vector<int> perm(int n){
	// cin>>n;
	memset(a,-1,sizeof(a));
	memset(b,0,sizeof(b));
	For(i,0,n-1)g[i].clear();
	int mn=inf,nw=-1;
	int pp=0;
	For(i,0,n-2){
		int o=query(i+1,n-1);
		if(o<mn){
			a[i]=o;
			b[o]=1;
			nw=i;
			mn=o;
		}
		else g[i].pb(nw);
		if(!mn){
			pp=i;
			break;
		}
	}
//	For(i,0,n-1)cout<<a[i]<<" ";ptn;
	mn=inf;nw=-1;
	Rof(i,n-1,pp+1){
		int o=query(0,i-1);
		if(o<mn){
			a[i]=o;
			b[o]=1;
			nw=i;
			mn=o;
		}
		else g[i].pb(nw);
	}
	For(i,0,n-1)if(a[i]<0){
//		cout<<i<<endl;
		for(int x:g[i])a[i]=max(a[x]+1,a[i]);
		a[i]=max(a[i],0);
		while(b[a[i]])a[i]++;b[a[i]]=1;
	}
	vi res;
	For(i,0,n-1)res.pb(a[i]);
	return res;
}
//signed main(){
////	cin>>TT;
//	for(tcase=1;tcase<=TT;tcase++)Solve();
//	return 0;
//}

