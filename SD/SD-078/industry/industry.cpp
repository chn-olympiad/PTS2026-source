#include <bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int c;
int n;
vector<int> vt[N];
int m;
int fa[N];
int dep[N];
void dfs(int d,int f,int de){
	fa[d]=f;
	dep[d]=de;
	for(int i=0;i<vt[d].size();i++){
		int to=vt[d][i];
		if(to==f) continue;
		dfs(to,d,de+1);
	}
}
int cnt[N];
int mp[N];
void solve(){
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		vt[u].push_back(v);
		vt[v].push_back(u);
	}
	dfs(1,-114,1);
	cin>>m;
	memset(mp,-1,sizeof(mp));
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(ox==0) mp[s]=m;
		else{
			int ss=s,tt=t;
			if(dep[ss]<dep[tt]) swap(ss,tt);
			while(dep[ss]>dep[tt]){
				mp[ss]=m;
				ss=fa[ss];
			}
			while(ss!=tt){
				mp[ss]=m,mp[tt]=m;
				ss=fa[ss],tt=fa[tt];
			}
			mp[ss]=m;
		}
		int ans=0;
		if(oy==0) ans+=(mp[t]==m);
		else{
			int ss=s,tt=t;
			if(dep[ss]<dep[tt]) swap(ss,tt);
			while(dep[ss]>dep[tt]){
				ans+=(mp[ss]==m);
				ss=fa[ss];
			}
			while(ss!=tt){
				ans+=(mp[ss]==m),ans+=(mp[tt]==m);
				ss=fa[ss],tt=fa[tt];
			}
			ans+=(mp[ss]==m);
		}
		cout<<ans<<'\n';
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>c;
	if(c==2){
		solve();
		return 0;
	}
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		vt[u].push_back(v);
		vt[v].push_back(u);
		cnt[u]++,cnt[v]++;
	}
	int p=0;
	for(int i=1;i<=n;i++){
		if(cnt[i]>cnt[p]) p=i;
	}
	dfs(1,-114,1);
	cin>>m;
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		vector<int> X,Y;
		if(ox==0) X.push_back(s);
		else{
			int ss=s,tt=t;
			if(dep[ss]<dep[tt]) swap(ss,tt);
			while(dep[ss]>dep[tt]){
				X.push_back(ss);
				ss=fa[ss];
			}
			while(ss!=tt){
				X.push_back(ss);
				X.push_back(tt);
				ss=fa[ss],tt=fa[tt];
			}
			X.push_back(ss);
		}
		if(oy==0) Y.push_back(t);
		else{
			int ss=s,tt=t;
			if(dep[ss]<dep[tt]) swap(ss,tt);
			while(dep[ss]>dep[tt]){
				Y.push_back(ss);
				ss=fa[ss];
			}
			while(ss!=tt){
				Y.push_back(ss);
				Y.push_back(tt);
				ss=fa[ss],tt=fa[tt];
			}
			Y.push_back(ss);
		}
//		cout<<X.size()<<' '<<Y.size()<<'\n';
		int ans=0;
		for(int i=0;i<X.size();i++){
			int a=X[i];
			for(int j=0;j<Y.size();j++){
				int b=Y[j];
				if(a==b){
					ans++;
					continue;
				}
				if(a!=p&&b==p){
					ans+=(r>=2);
				}else if(a!=p&&b!=p){
					ans+=(r>=3);
				}else if(a==p&&b!=p){
					ans+=(r>=2);
				}
			}
		}
		cout<<ans<<'\n';
	}
	return 0;
}

