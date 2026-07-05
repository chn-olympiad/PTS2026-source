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

int son[MAXN],u,v,deep[MAXN],fa[MAXN];
ll ans,cnt,e[MAXN],p[MAXN];
vector<int> tree[MAXN];
vector<piir > l_s[MAXN];

void clear(){
	memset(son,0,sizeof(son));
	memset(deep,0,sizeof(deep));
	memset(fa,0,sizeof(fa));
	for(int i=1;i<=5002;i++)
		vector<int> {}.swap(tree[i]);
	for(int i=1;i<=5002;i++)
		vector<piir>{}.swap(l_s[i]);
	ans=0,cnt=0;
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
	
	bool flag=true;
	
	for(int i:tree[id])
		if(i!=f){
			dfs2(i,id);
			if(l_s[i].size()!=1)
				flag=false;
		}
	memset(p,0,sizeof(p));
	if(flag){
		ll total=0;
		
		for(int i:tree[id])
			if(i!=f)
				for(piir j:l_s[i])
					total+=deep[j.f]-deep[id];
		
		for(int i:tree[id])
			if(i!=f)
				for(piir i1:l_s[i]){
					int len=deep[i1.f]-deep[id];
					p[i1.f]=(len*e[total])%mod,fa[i1.f]=i;
				}
	}
	else
		for(int i:tree[id])
			if(i!=f)
				for(int j:tree[id])
					if(i!=j&&j!=f)
						for(piir i1:l_s[i])
							for(piir j1:l_s[j]){
									ll len_i=deep[i1.f]-deep[id];
									ll len_j=deep[j1.f]-deep[id];
									ll alive=(len_i*e[len_j+len_i])%mod;
									p[i1.f]+=((i1.s*j1.s)%mod*alive)%mod;
									p[i1.f]%=mod;
									fa[i1.f]=i;
								}
	for(int i=1;i<=n;i++)
		if(p[i]){
			cnt+=p[i]*son[fa[i]];
			cnt%=mod;
			l_s[id].emplace_back(done(i,p[i]));
		}
}

void solve(){
	clear();
	cin>>n;
	
	for(int i=1;i<n;i++){
		cin>>u>>v;
		tree[u].emplace_back(v);
		tree[v].emplace_back(u);
	}
	
	if(n==1){
		cout<<"1\n";
		return ;
	}
	
	dfs(1,1);
	dfs2(1,1);
	
	cout<<((ans-cnt)%mod+mod)%mod<<"\n";
}

int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	
	for(int i=1;i<=5002;i++)	e[i]=chu(i);
	
	cin>>c>>T;
	while(T--)	solve();
	
	return 0;
}
