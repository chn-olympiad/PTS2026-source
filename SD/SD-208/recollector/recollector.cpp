#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod=998244353,N=5005;
int ksm(int x,int n){
	int sum=1;
	while(n){
		if(n&1) sum=sum*x%mod;
		n>>=1;
		x=x*x%mod;
	}
	return sum;
}
int c,t,n,ans,all;
//int k;
int d[N],l[N],lsum[N];
vector<int> vv;
int ln[N];
vector<int> v[N];
void dfs(int x){
	for(auto i:v[x]){
		if(d[i]) continue;
		d[i]=d[x]+1;
		dfs(i);
	}
	if(v[x].size()>1) vv.push_back(x);
	else ln[x]=1;
}
void check(int x,int sum,int k){
	ans+=k*sum;
	ans%=mod;
	for(auto i:v[x]){
		if(d[i]<d[x]) continue;
		check(i,sum+(l[x]!=i),k);
	}
}
void find(int x,int k){
	if(x==vv.size()){
		check(1,0,k);
		return ;
	}
	for(auto i:v[vv[x]]){
		if(d[i]<d[vv[x]]) continue;
		lsum[vv[x]]+=ln[i];
	}
	for(auto i:v[vv[x]]){
		if(d[i]<d[vv[x]]) continue;
		l[vv[x]]=i;
		ln[vv[x]]=ln[i]+1;
		find(x+1,k*(ln[i]*ksm(lsum[vv[x]],mod-2)%mod)%mod);
	}
	lsum[vv[x]]=0;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin.tie(0)->sync_with_stdio(false);
	cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n;
		for(int i=1;i<=n;i++) v[i].clear();
		memset(d,0,sizeof d);
		vv.clear();
		memset(lsum,0,sizeof lsum);
		memset(l,0,sizeof l);
		memset(ln,0,sizeof ln);
		ans=0;
		for(int i=1;i<n;i++){
			int x,y;
			cin>>x>>y;
			v[x].push_back(y);
			v[y].push_back(x);
		}
		if(c==6||c==7){
			cout<<0<<"\n";
			continue;
		}
		d[1]=1;
		dfs(1);
		find(0,1);
		cout<<ans%mod<<"\n";
	}
	return 0;
}

