#include<bits/stdc++.h>
//#define int long long
#define pii pair<int,int>
#define fi first
#define se second
#define mod 998244353
#define INF 1e18
#include "starmap.h"
using namespace std;

int a[505],d[505],in[505][505];
vector<int> g[505];

int C;

void init(int c,int t){
	C=c;return;
}

void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	for(int i=1;i<=n;i++)g[i].clear();
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++)in[i][j]=0;
	}
	for(int i=0;i<m;i++){
		g[u[i]].push_back(v[i]);
		g[v[i]].push_back(u[i]);
		d[u[i]]++;d[v[i]]++;
		in[u[i]][v[i]]=1;in[v[i]][u[i]]=1;
	}
	int ans=n*(n-1)/2,sum=0;
	for(int i=1;i<=n;i++)sum+=d[i]%2;
	if(n%2==1)ans-=sum/2;
	if(n%2==0)ans-=(n/2-sum/2);
	//cout<<ans<<"\n";
	report(ans);
	for(int i=1;i<=n;i++){
		for(int j=i+1;j<=n;j++){
			for(int k=j+1;k<=n;k++){
				int num=in[i][j]+in[i][k]+in[j][k];
				if(num<=1){
					vector<int> s(3);
					s[0]=i;s[1]=j;s[2]=k;
				    in[i][j]^=1;in[i][k]^=1;in[j][k]^=1;
					invert(s);
				}
			}
		}
	}
//	int cnt=0;
//	for(int i=1;i<=n;i++){
//		for(int j=i+1;j<=n;j++)cnt+=in[i][j];
//	}
//	cout<<cnt<<"\n";
}
