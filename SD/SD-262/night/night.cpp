#include <bits/stdc++.h>

using namespace std;

#define int long long
//#define ll long long 
#define pii pair<int,int>
#define fi first
#define se second
#define pb emplace_back
#define piii pair<int,pair<int,int>> 

const int N=310,M=2110,mod=998244353,K=5e6;

bool *BE;

int C,t,n,m,a[N],b[N],B,c[N],ccc;

bool *ED;

void check(){
	if(B||ccc>=K/(max(n,m)))return ;
	deque<int> q;
	for(int i=1;i<=n;i++){
		q.push_back(a[i]);
	}
	for(int i=1;i<=n-m;i++){
		if(c[i]==1){
			int o=q.front();q.pop_front();
			int o1=q.front();q.pop_front();
			o=o^o1;
			q.push_back(o);
		}
		else{
			int o=q.back();q.pop_back();
			int o1=q.back();q.pop_back();
			o=o^o1;
			q.push_front(o);
		}
	}
	int bb=1;
	for(int i=1;i<=m;i++){
		int o=q.front();q.pop_front();
		if(o!=b[i]){
			bb=0;return ;
		}
	}
	B=1;
	cout<<"Yes\n";
	for(int i=1;i<=n-m;i++){
		cout<<c[i]<<" ";
	}
	cout<<"\n";
}

void dfs(int len){
	if(B||ccc>=K/(max(n,m)))return ;
	if(len==n-m+1){
		ccc++;
		check();
		return ;
	}
	c[len]=1;
	dfs(len+1);
	c[len]=2;
	dfs(len+1);
}

signed main(){
//	cerr<<abs(&ED-&BE)/1024.0/1024.0;
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>C>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++)
		cin>>a[i]; 
		for(int j=1;j<=m;j++)
		cin>>b[j];
			B=0;ccc=0;
			dfs(1);
			if(!B){
				cout<<"No\n";
			}
			continue;
	}
	return 0;
}
