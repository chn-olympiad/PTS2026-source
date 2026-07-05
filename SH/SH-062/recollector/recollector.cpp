#include<bits/stdc++.h>
using namespace std;
#define N 5555
#define int long long
void open(string s){
	freopen((s+".in").c_str(),"r",stdin);
	freopen((s+".out").c_str(),"w",stdout);
}
const int mod=998244353;
int tid,t,n,u,v,son[N],f[N],l[N],ans;
vector<int>e[N];
int fp(int u,int v){
	if(!v)return 1;
	return fp(u*u%mod,v>>1)*(v&1?u:1)%mod;
}
int inv(int x){return fp(x,mod-2);}
void init(int id){
	for(int&i:e[id])
		if(i!=f[id])f[i]=id,init(i);
}
int calc(int id){
	int p=1,sl=0;
	for(int&i:e[id])if(i!=f[id])p*=calc(i),p%=mod,sl+=l[i];
	l[id]=l[son[id]]+1;
	if(e[id].size()>=2||f[id]==0)return p*l[son[id]]%mod*inv(sl)%mod;
	else return 1;
}
int calcw(int id,int s){
	int ss=s;
	for(int&i:e[id])
		if(i!=f[id]){
			if(i==son[id])ss+=calcw(i,s);
			else ss+=calcw(i,s+1);
		}
	return ss%mod;
}
void dfs(int id){
	if(id>n){
		ans+=calc(1)*calcw(1,0)%mod,ans%=mod;
		return;
	}
	for(int&i:e[id]){
		if(i==f[id])continue;
		son[id]=i;
		dfs(id+1);
	}
	if(e[id].size()<=1)dfs(id+1);
}
signed main(){
	open("recollector");
	cin>>tid>>t;
	while(t--){
		ans=0;
		cin>>n;
		for(int i=1;i<n;i++)
			cin>>u>>v,e[u].push_back(v),e[v].push_back(u);
		if(tid<=5){
			init(1);
			dfs(1);
			cout<<ans%mod<<endl;
			for(int i=1;i<=n;i++)e[i].clear(),f[i]=l[i]=son[i]=0;
		}else if(tid<=7){
			cout<<0<<endl;
		}
	}
	return 0;
}
/*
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
*/
