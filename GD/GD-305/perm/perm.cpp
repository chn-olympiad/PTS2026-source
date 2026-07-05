#include "perm.h"

#include<bits/stdc++.h>
#define INF 2e18
//#define endl '\n'
//#define int long long
#define fi first
#define se second
#define pb push_back
#define mem(x,v) memset(x,v,sizeof x)
using namespace std;


void init(int c,int t);
std::vector<int> perm(int n);


int C=0,fl;
int vis[15],v[15],vl[15],q[15][15],num[15];
vector <int> ans;

int ck(int l,int r,int n){
	for(int i=0;i<n;i++)num[i]=0;
	for(int i=l;i<=r;i++)num[vl[i]]++;
	for(int i=0;i<=n;i++)if(!num[i])return i;
	return -1;
}
void dfs(int stp,int n){
//	cout<<stp<<" "<<n<<endl;
	if(stp==n+1){
		for(int i=1;i<=n;i++)vl[i-1]=v[i]-1;
		if(fl)return;
//		for(int i=0;i<n;i++)cout<<vl[i]<<" ";
//		cout<<endl; 
		for(int l=0;l<n;l++)for(int r=l;r<n;r++)if(ck(l,r,n)!=q[l][r])return;
//		cout<<"AC"<<ans.size()<<endl;
		fl=1;for(int i=0;i<n;i++)ans.pb(vl[i]);
		return;
	}
	for(int k=1;k<=n;k++)if(!vis[k])
		vis[k]=1,v[stp]=k,dfs(stp+1,n),vis[k]=0,v[stp]=0;
}
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static

void init(int c,int t){
	C=c;
	return;
}
std::vector<int> perm(int n){
	if(C==0||(1<=C&&C<=3)){
		for(int l=0;l<n;l++)for(int r=l;r<n;r++)q[l][r]=query(l,r);
//		,cout<<l<<" "<<r<<" "<<q[l][r]<<endl;
//		cout<<123<<endl;
		ans.clear(),fl=0,dfs(1,n);
//		cout<<123123123<<" "<<ans.size()<<endl;
//		for(int x:ans)cout<<x<<" ";
//		cout<<endl;
		return ans;
	}
	return ans;
} 
