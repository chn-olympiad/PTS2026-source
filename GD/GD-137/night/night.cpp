#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int MAXN=255;
int c,T,n,m,w[MAXN];
int a[MAXN],b[MAXN],ct[MAXN];
bool f(int x) 
{ 
	if(x>n-m) 
	{ 
		int L=n,R=n+n-1;
		for(int i=L;i<=R;++i) 
			ct[i]=a[i-L+1];
		for(int i=1;i<x;++i) 
		{ 
			if(w[i]==1) L+=2,ct[++R]=ct[L-1]^ct[L-2];
			else R-=2,ct[--L]=ct[R+1]^ct[R+2];
		} 
		bool op=true;
		//for(int i=L;i<=R;++i) cout<<ct[i]<<" ";cout<<"\n";
		for(int i=L;i<=R;++i) 
			if(ct[i]!=b[i-L+1]) op=false;
		if(op) 
		{ 
			cout<<"Yes\n";
			for(int i=1;i<x;++i) 
				cout<<w[i]<<" ";
			cout<<"\n";
		} 
		return op;
	} 
	w[x]=1;
	if(f(x+1)) return true;
	w[x]=2;
	if(f(x+1)) return true;
	return false;
} 
void chat0() 
{ 
	for(int i=2;i<=n;++i) 
		a[1]^=a[i];
	if(a[1]==b[1]) 
	{ 
		cout<<"Yes\n";
		for(int i=1;i<n;++i) cout<<1<<" ";
		cout<<"\n";
	} 
	else cout<<"No\n";
} 
int main() 
{ 
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	cin>>c>>T;
	while(T--) 
	{ 
		cin>>n>>m;
		for(int i=1;i<=n;++i) cin>>a[i];
		for(int i=1;i<=m;++i) cin>>b[i];
		if(c<=2) if(!f(1)) cout<<"No\n";
		if(c==3) chat0();
	} 

	return 0;
} 
