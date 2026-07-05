//~ #include<bits/stdc++.h>
#include<algorithm>
#include<iostream>
#include<cstring>
#include<iomanip>
#include<cstdio>
#include<string>
#include<vector>
#include<cmath>
#include<ctime>
#include<deque>
#include<queue>
#include<stack>
#include<list>
using namespace std;
constexpr const int N=5000,P=998244353;
int n,father[N+1],depth[N+1];
vector<int>g[N+1];
int qpow(int base,int n){
	int ans=1;
	while(n){
		if(n&1){
			ans=1ll*ans*base%P;
		}
		base=1ll*base*base%P;
		n>>=1;
	}
	return ans;
}
namespace SubtaskA{
	int main(int T){
		while(T--){
			cout<<0<<'\n';
		}
		return 0;
	}
}
void dfs(int x,int fx){
	father[x]=fx;
	//~ cerr<<"father["<<x<<"]="<<fx<<'\n';
	depth[x]=depth[fx]+1;
	for(int v:g[x]){
		if(v==fx){
			continue;
		}
		dfs(v,x);
	}
}
bool mode[N+1];
bool check(int x=1){
	int cnt=0;
	if(g[x].size()==1&&x!=1){
		return true;
	}
	for(int i:g[x]){
		if(i==father[x]){
			continue;
		}
		if(!check(i)){
			return false;
		}
		cnt+=mode[i];
	}
	return cnt==1;
}
int ans;
int dfs2(int x){
	static int len[N+1];
	int ans=1,sum=0;
	if(g[x].size()==1&&x!=1){
		len[x]=1;
		return 1;
	}
	for(int i:g[x]){
		if(i==father[x]){
			continue;
		}
		ans=1ll*ans*dfs2(i)%P;
		if(mode[i]){
			len[x]=len[i]+1;
			ans=1ll*ans*len[i]%P;
		}
		sum=(sum+len[i])%P;
	}
	return 1ll*ans*qpow(sum,P-2)%P;
}
void dfs3(int x,int pl,int cnt=1){
	ans=(ans+1ll*(depth[x]-cnt)*pl%P)%P;
	for(int i:g[x]){
		if(i==father[x]){
			continue;
		}
		dfs3(i,pl,cnt+mode[i]);
	}
}
void dfsP(int p){
	if(p>n){
		if(!check()){
			return;
		}
		//~ cerr<<"state = ";
		//~ for(int i=1;i<=n;i++){
			//~ if(mode[i]){
				//~ cerr<<i<<' ';
			//~ }
		//~ }
		//~ cerr<<'\n';
		int pl=dfs2(1);
		//~ cerr<<"pl="<<pl<<'\n';
		dfs3(1,pl);
		return;
	}
	mode[p]=false;
	dfsP(p+1);
	mode[p]=true;
	dfsP(p+1);
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	
	int c,T;
	cin>>c>>T;
	if(6<=c&&c<=7){
		SubtaskA::main(T);
		return 0;
	}
	while(T--){
		cin>>n;
		for(int i=1;i<=n;i++){
			g[i].resize(0);
		}
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		dfs(1,0);
		ans=0;
		mode[1]=1;
		dfsP(2);
		if(ans<0){
			ans+=P;
		}
		cout<<ans<<'\n';
	}
	
	cout.flush();
	
	//~ fclose(stdin);
	//~ fclose(stdout);
	return 0;
}
/*
0 1
19
5 18
15 2
6 13
12 1
2 8
19 18
7 19
18 14
19 17
6 2
16 19
15 5
12 10
11 3
10 9
4 12
8 12
11 12

806422043
*/
/*
0 1
5
1 2
1 3
2 4
2 5

665496238
*/
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8


665496238
549034400
*/
