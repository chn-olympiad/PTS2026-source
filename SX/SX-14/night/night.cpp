#include<bits/stdc++.h>
#define int long long
using namespace std;
int cc,t;
int n,m;
int a[250],b[250],c[5005],l,r,ok[5005],u,v;
bool ff=0;
void dfs(int x){
	if(ff==1)return ;
	if(x==n-m+1){
		for(int i=1;i<=m;i++){
			if(b[i]!=c[l+i-1])return ;
		}
		printf("Yes\n");
		for(int i=1;i<x;i++){
			printf("%lld ",ok[i]);
		}
		printf("\n");
		ff=1;
		return ;
	}
	int hh=c[r+1];
	c[r+1]=c[l]^c[l+1];
	r++;
	l+=2;
	ok[x]=1;

	dfs(x+1);

	r--;
	l-=2;

 	c[r+1]=hh;

	int hh1=c[l-1];
	c[l-1]=c[r]^c[r-1];
	l--;
	r-=2;
	ok[x]=2;

	dfs(x+1);

	l++;
	r+=2;
	c[l-1]=hh1;
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%lld%lld",&cc,&t);
	while(t--){
		memset(c,0,sizeof c);
		scanf("%lld%lld",&n,&m);
		for(int i=1;i<=n;i++){
			scanf("%lld",&a[i]);
			c[i+501]=a[i];
		}
		l=502,r=n+501;
		for(int i=1;i<=m;i++){
			scanf("%lld",&b[i]);
		}
		ff=0;
		dfs(1);
		if(ff==0){
			printf("No\n");
		}
	}

	return 0;
}
/*
0 1
6 1
1 2 3 4 5 6
0
*/