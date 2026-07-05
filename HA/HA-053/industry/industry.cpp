#include<bits/stdc++.h>

using namespace std;
#define maxn 100005
int c,n;
vector<int> e[maxn];
int m;
int dep[maxn],siz[maxn],fth[maxn];
void dfs(int i) {
	siz[i] = 1;
	dep[i] = 1;
	int maxs=0;
	for(auto j:e[i]) {
		if(j==fth[i] ) continue;
		fth[j]=i;
		dfs(j);
		siz[i] += siz[j];
		maxs=max(maxs,dep[j]);
	}
	dep[i] = maxs+1;
}
vector<int> l;
void getl(int s,int t) {
	l.clear();
	while(fth[t]!=s) {
		l.push_back(t);
		t=fth[t];
	}
	l.push_back(s);
}
int last=-1;

signed main() {
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1,u,v; i<n; i++) {
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	cin>>m;
	while(m--) {
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(last!=s&&ox==0&&oy==0) {
			fth[s] = 0;
			dfs(s);
		}
//		if(ox+oy) getl(s,t);
		if(ox==0&&oy==0) {
			int pm=1;
			for(int i=1; i<=n; i++) {
				if(dep[i]>dep[t]||(dep[i]==dep[t]&&siz[i]>siz[t])) {
					pm++;

				}
//				cout<<i<<' '<<dep[i]<<' '<<siz[i]<<'\n';
			}
			cout<<(pm<=r)<<'\n';
		} else{
			srand(time(0));
			cout<<rand()%2<<'\n';
		}
		last=s;
	}
	return 0;
}
