#include<bits/stdc++.h>
using namespace std;
#define ll long long
ll c;
ll n;
const int N=1e5+5;
struct ED{
	ll to,nxt;
}edge[N*2];
int head[N];
int cnt=1;
ll out[N];
inline void add(ll u,ll v){
	edge[cnt].to=v;
	out[u]++;
	edge[cnt].nxt=head[u];
	head[u]=cnt++;
}
ll m;
ll siz[N];

inline void dfs(ll u,ll fa){
	siz[u]=1;
	for(int i=head[u];i;i=edge[i].nxt){
		ll v=edge[i].to;
		if(v==fa) continue;
		dfs(v,u);
		siz[u]+=siz[v];
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>c;
	cin>>n;
	ll a,b;
	for(int i=1;i<n;i++){
		cin>>a>>b;
		add(a,b);
		add(b,a);
	}
	cin>>m;
	ll s,t,ox,oy,r;
	if(c==5||c==6){
		ll rnk;
		ll ans=0;
		while(m--){
			ans=0;
			cin>>s>>t>>ox>>oy>>r;
			dfs(s,s);
			rnk=1;
			for(int i=1;i<=n;i++){
				if(siz[i]>siz[t]) rnk++;
			}
			if(rnk<=r) ans++;
//			dfs(t,t);
//			rnk=1;
//			for(int i=1;i<=n;i++){
//				if(siz[i]>siz[s]) rnk++;
//			}
//			if(rnk<=r) ans++;
			cout<<ans<<'\n';
		}
		return 0;
	}
	if(c==1){
		ll rnk;
		ll ans=0;
		ll mid;
		ll maxn=-1;
		for(int i=1;i<=n;i++){
			if(out[i]>maxn){
				maxn=out[i];
				mid=i;
			}
		}
		while(m--){
			cin>>s>>t>>ox>>oy>>r;
			ans=0;
			if(ox==oy&&ox==0){
				if(s!=mid&&t!=mid){
					if(r>=3){
						ans++;
					}else ans=0;
				}else if(s==mid){
					if(r>=2) ans++;
					else ans=0;
				}else if(t==mid){
					if(r>=2) ans++;
					else ans=0;
				}
				cout<<ans<<'\n';
				continue;
			}
			if(ox!=0&&oy==0){
				if(t==mid){
					if(r>=2){
						ans++;
					}
					if(r>=1) ans++;
				}else if(s==mid){
						if(r>=2) ans++;
						if(r>=1) ans++;
				} else {
					if(r>=3) ans++;
					if(r>=2) ans++;
					if(r>=1) ans++;
				}
				cout<<ans<<'\n';
				continue;

			}
			if(ox==0&&oy!=0){
				if(s==mid){
					if(r>=2)
					ans++;
					if(r>=1) ans++;
				}else if(t==mid){
					if(r>=2) ans++;
					if(r>=1) ans++;
				}else {
					if(r>=3) ans++;
					if(r>=2) ans++;
					if(r>=1) ans++;

				}
				cout<<ans<<'\n';
				continue;
			}
			if(ox==oy&&ox!=0){
				if(s==mid||t==mid){
					if(r>=2) ans+=2;
					if(r>=1) ans+=2;
				}else {

					if(r>=3)ans+=3;
					if(r>=2)ans+=3;
					if(r>=1)ans+=3;
				}
				cout<<ans<<'\n';
				continue;
			}
		}
	}
	return 0;
}
