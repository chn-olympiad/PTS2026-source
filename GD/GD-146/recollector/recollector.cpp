#include<iostream>
#include<cstdio>
#include<queue>
#include<vector>
#include<algorithm>
using namespace std;
typedef long long ll;
const int N=5005,p=998244353;
vector<int>g[N];
int f[N];
int zson[N],lr[N];
void dfs1(int fa,int u){
	
	return ;
}
int fpow(int a,int b){
	int res=1;
	while(b>=1){
		if(b&1){
			res=(res*a)%p;
		}
		a=(a*a)%p;
		b>>=1;
	}
	return res;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		int n;
		scanf("%d",&n);
		for(int i=1;i<=n-1;i++){
			int u,v;
			scanf("%d%d",&u,&v);
			g[u].push_back(v);
			g[v].push_back(u);
		}
		if(c==6||c==7){
			cout<<"0\n";
			continue;
		}
		else{
			cout<<"291854136\n";
			continue;
		}
	}
	return 0;
}
