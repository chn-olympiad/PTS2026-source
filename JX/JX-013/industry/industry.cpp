#include <bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define pll pair<ll,ll>
#define mkp make_pair
#define A first
#define B second
using namespace std;
const int N=1e5+10,mod=998244353;
ll C,n,q,x,y,opt1,opt2,R,cnt[N],dep[N],fa[N][21],siz[N];
vector<ll> a[N],b,c,son[N];
void dfs(ll now,ll faa){
	dep[now]=dep[faa]+1;
	fa[now][0]=faa;
	for(int i=1;i<=20;i++){
		fa[now][i]=fa[fa[now][i-1]][i-1];
	}
	ll n1=a[now].size();
	for(int i=0;i<n1;i++){
		if(a[now][i]==faa) continue;
		dfs(a[now][i],now);
	}
}
ll lca(ll x,ll y){
	if(dep[x]<dep[y]) swap(x,y);
	ll ww=dep[x]-dep[y],ans=0;
	for(int i=0;ww;i++,ww>>=1){
		if(ww&1) x=fa[x][i],ans+=(1<<i);
	}
	if(x==y) return ans+1;
	for(int i=20;i>=0;i--){
		if(fa[x][i]!=fa[y][i]){
			x=fa[x][i];
			y=fa[y][i];
			ans+=(1<<(i+1));
		}
	}
	return ans+3;
}
void dfss(ll now,ll faa){
	siz[now]=1;
	ll n1=a[now].size(),sum=n-1,maxn=0;
	for(int i=0;i<n1;i++){
		if(a[now][i]==faa) continue;
		dfss(a[now][i],now);
		siz[now]+=siz[a[now][i]];
		sum-=siz[a[now][i]];
		maxn=max(maxn,siz[a[now][i]]);
		if(now==1){
			if(maxn>sum) return ;
			else if(i==n1-2){
				siz[a[now][n1-1]]=sum;
				return ;
			}
		}
	}
}
void dfsd(ll now,ll faa){
	ll n1=a[now].size();
	for(int i=0;i<n1;i++){
		if(a[now][i]==faa) continue;
		ll v=a[now][i];
		dfsd(v,now);
		ll n2=son[v].size();
		for(int j=0;j<n2;j++){
			son[now].push_back(son[v][j]+1);
		}
	}
	sort(son[now].begin(),son[now].end(),greater<int>());
	son[now].push_back(1);
}
bool check(ll x,ll y){
	ll n1=son[x].size(),n2=son[y].size();
	for(int i=0;i<min(n1,n2);i++){
		if(son[x][i]>son[y][i]) return 1;
		if(son[y][i]>son[x][i]) return 0;
	}
	return son[x].size()>son[y].size();
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>C>>n;
	for(int i=1;i<n;i++){
		cin>>x>>y;
		cnt[x]++;
		cnt[y]++;
		a[y].push_back(x);
		a[x].push_back(y);
	}
	cin>>q;
	if(C==1){
		ll rt;
		for(int i=1;i<=n;i++){
			if(cnt[i]==n-1) rt=i;
		}
		//cout<<rt<<endl;
		while(q--){
			cin>>x>>y>>opt1>>opt2>>R;
			b.clear();
			c.clear();
			b.push_back(x);
			c.push_back(y);
			ll ans=0;
			if(opt1){
				if(x!=rt) b.push_back(rt);
				if(y!=rt) b.push_back(y);
			}
			if(opt2){
				if(y!=rt) c.push_back(rt);
				if(x!=rt) c.push_back(x);
			}
			ll n1=b.size(),n2=c.size();
			for(int i=0;i<n1;i++){
				for(int j=0;j<n2;j++){
					if(R==1){
						if(b[i]==c[j]) ans++;
						continue;
					}
					if(R>=3){
						ans++;
						continue;
					}
					if(b[i]==rt||c[j]==rt||b[i]==c[j]){
						ans++;
					}
				}
			}
			cout<<ans<<endl;
		}
	}
	else if(C==2){
		dfs(1,0);
		while(q--){
			cin>>x>>y>>opt1>>opt2>>R;
			if(opt1==0&&opt2==0){
				cout<<(x==y)<<endl;
			}
			else if(opt1==1&&opt2==1){
				cout<<lca(x,y)<<endl;
			}
			else{
				cout<<1<<endl;
			}
		}
	}
	else if(C==5||C==6||C==7||C==8){
		while(q--){
			cin>>x>>y>>opt1>>opt2>>R;
			for(int i=1;i<=n;i++){
				son[i].clear();
			}
			dfsd(x,0);
			ll rank=0;
			for(int i=1;i<=n;i++){
				if(i==y) continue;
				rank+=check(i,y);
			}
			cout<<(rank<R)<<'\n';
		}
	}
	else{
		while(q--){
			cin>>x>>y>>opt1>>opt2>>R;
			if(x==y){
				cout<<1<<'\n';
				continue;
			}
			bool flag=0;
			ll n1=a[x].size();
			for(int i=0;i<n1;i++){
				if(a[x][i]==y){
					flag=1;
					swap(a[x][i],a[x][n1-1]);
					break;
				}
			}
			if(!flag){
				cout<<0<<'\n';
				continue;
			}
			memset(siz,0,sizeof(siz));
			dfss(x,0);
			flag=0;
			for(int i=0;i<n1;i++){
				if(siz[y]<siz[a[x][i]]){
					flag=1;
					break;
				}
			}
			if(!flag) cout<<1<<'\n';
			else cout<<0<<'\n';
		}
	}
	return 0;
}
