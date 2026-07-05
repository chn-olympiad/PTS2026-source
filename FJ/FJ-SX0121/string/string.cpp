#include<bits/stdc++.h>
#define piir pair<int,int>
#define f first
#define s second
#define done(a,b) make_pair(a,b)

using namespace std;
using ll=long long;
const ll mod=998244353;
const int MAXN=5005;

int T,n,c;

ll chu(ll a){
	ll ans=1,b=mod-2;
	while(b){
		if(b&1)	ans*=a,ans%=mod;
		b>>=1,a*=a,a%=mod;
	}
	return ans;
}

int son[MAXN],u,v,deep[MAXN],f[MAXN];
ll ans,cut,e[MAXN],p[MAXN];
vector<int> tree[MAXN];
vector<piir > l_s[MAXN];

void clear(){
	memset(son,0,sizeof(son));
	memset(deep,0,sizeof(deep));
	for(int i=1;i<=5002;i++)
		while(!tree[i].empty())
			tree[i].clear(),tree[i].resize(0);
	for(int i=1;i<=5002;i++)
		while(!l_s[i].empty())
			l_s[i].clear(),l_s[i].resize(0);
	ans=0,cut=0;
}

void dfs(int id,int f){
	son[id]=1;
	for(int i:tree[id])
		if(i!=f)
			deep[i]=deep[id]+1,dfs(i,id),son[id]+=son[i],ans+=son[i];
}

void dfs2(int id,int f){
	memset(p,0,sizeof(p));
	
	if(tree[id].size()==1&&id!=1){
		l_s[id].emplace_back(done(id,1));
		return ;
	}
	
	for(int i=0;i<tree[id].size();i++)
		if(tree[id][i]!=f)
			dfs2(tree[id][i],id);
			
	if(tree[id].size()==2&&id!=1){
		for(int i:tree[id])
			if(i!=f)
				for(piir i1:l_s[i])
					p[i1.f]=i1.s;
	}
	else
		for(int i:tree[id])
			if(i!=f)
				for(int j:tree[id])
					if(i!=j&&j!=f)
						for(piir i1:l_s[i])
							for(piir j1:l_s[j]){
									int len_i=deep[id]-deep[i1.f];
									int len_j=deep[id]-deep[j1.f];
									int alive=(len_i*e[len_j])%mod;
									p[i1.f]+=((i1.s*i2.s)%mod*alive)%mod;
									f[i1.f]=i;
								}
	for(int i=1;i<=n;i++)
		if(p[i])
			cut+=
}

void solve(){
	clear();
	cin>>c>>n;
	
	if(n==1){
		cout<<"1\n";
		return ;
	}
	
	for(int i=1;i<n;i++){
		cin>>u>>v;
		tree[u].emplace_back(u);
		tree[v].emplace_back(v);
	}
	
	dfs(1,1);
	dfs2(1,1);
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	
	cin>>T;
	while(T--)	solve();
	
	return 0;
}
