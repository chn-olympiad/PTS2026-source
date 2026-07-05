#include<iostream>
#include<vector>
#include<algorithm>
#define pb push_back
using namespace std;

const int MAXN=1e5+10;

vector<int> e[MAXN],a,b;
int rt,n,d[MAXN],q,dep[MAXN],fa[MAXN];

int f(int x,int y){
	if(x==rt){
		return y==rt?1:2;
	}
	if(x==y) return 1;
	if(y==rt) return 2;
	return 3;
}

void init(vector<int> &S,int s,int t){
	vector<int>().swap(S);
	if(s==t){S.pb(s);return;}
	S.pb(s),S.pb(t);
	if(s==rt||t==rt){return;}
	S.pb(rt);return;
}

void dfs(int u){
	dep[u]=dep[fa[u]]+1;
	for(int v:e[u]) if(v!=fa[u]) fa[v]=u,dfs(v);
	return;
}

void get(vector<int> &S,int s,int t){
	vector<int>().swap(S);
	if(dep[s]>dep[t]) swap(s,t);
	while(dep[s]<dep[t]) S.pb(t),t=fa[t];
	while(s!=t) S.pb(s),S.pb(t),t=fa[t],s=fa[s];
	S.pb(s);return;
}

void solve(){
	dfs(1);
	cin>>q;
	int s,t,o1,o2,r;
	while(q--){
		cin>>s>>t>>o1>>o2>>r;
		int ans=0;
		get(a,s,(o1?t:s));sort(a.begin(),a.end());
		get(b,t,(o2?s:t));sort(b.begin(),b.end());
		int i=0,j=0;
		while(i<a.size()&&j<b.size()){
			if(a[i]==b[j]) ans++,i++,j++;
			if(a[i]<b[j]) i++;
			if(a[i]>b[j]) j++;
		}
		cout<<ans<<endl;
	}
	return;
}

int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0),cout.tie(0);
	cin>>n>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		d[u]++,d[v]++;
		e[u].pb(v),e[v].pb(u);
	}
	for(int i=1;i<=n;i++) if(d[i]==n-1) rt=i;
	if(!rt){solve();return 0;}
	cin>>q;
	int s,t,o1,o2,r;
	while(q--){
		cin>>s>>t>>o1>>o2>>r;
		int ans=0;
		init(a,s,(o1?t:s));
		init(b,t,(o2?s:t));
		for(int x:a) for(int y:b) ans+=(f(x,y)<=r);
		cout<<ans<<endl;
	}
	return 0;
}
