#include<bits/stdc++.h>
#include<queue>
#define ll long long
#define endl "\n"
#define pb push_back
using namespace std;
//bool bg;
const ll N=1e6+5;
ll n,m,C,T,TT;
vector<ll> e[N];
namespace sub1{
	ll zu[10],zuc,yo[10],yoc;
	void sovle(){
		ll x=0;
		for(int i=1;i<=n;i++) if(e[i].size()>1){x=i;break;}
//		cout<<x<<endl;
		while(m--){
			TT++;
			ll s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			zuc=yoc=0;
			if(s==t){
				zu[++zuc]=s,yo[++yoc]=s;
			}
			else{
				if(ox==1){
					zu[++zuc]=x;
					if(s!=x) zu[++zuc]=s;
					if(t!=x) zu[++zuc]=t;
				}
				else zu[++zuc]=s;
				if(oy==1){
					yo[++yoc]=x;
					if(s!=x) yo[++yoc]=s;
					if(t!=x) yo[++yoc]=t;
				}
				else yo[++yoc]=t;
			}
			ll ans=0;
			for(int i=1;i<=zuc;i++)
				for(int j=1;j<=yoc;j++){
					ll z=zu[i],y=yo[j],pm=0;
					if(z==x){
						if(y==x)pm=1;
						else pm=2;
					}
					else{
						if(y==z)pm=1;
						else if(y==x) pm=2;
						else pm=3;
					}
					if(pm<=r) ans++;
//					if(TT==6)cout<<z<<" "<<y<<" "<<pm<<' '<<r<<endl;
				}
			cout<<ans<<endl;
		}
	}
}
namespace sub2{
	ll d[N],f[N][21];
	void dfs(ll x,ll la){
		f[x][0]=la;d[x]=d[la]+1;
		for(int i:e[x]){
			if(i==la)continue;
			dfs(i,x);
		}
	}
	ll LCA(ll u,ll v){
		if(d[u]<d[v])swap(u,v);
		for(int i=20;i>=0;i--) if(d[f[u][i]]>=d[v]) u=f[u][i];
		if(u==v)return u;
		for(int i=20;i>=0;i--) if(f[u][i]!=f[v][i]) u=f[u][i],v=f[v][i];
		return f[u][0];
	}
	void sovle(){
		dfs(1,0);
		for(int i=1;i<=20;i++)
			for(int j=1;j<=n;j++)
				f[j][i]=f[f[j][i-1]][i-1];
		while(m--){
			TT++;
			ll s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(ox==1&&oy==1){
				cout<<d[s]+d[t]-2*d[LCA(s,t)]+1<<endl;
			}
			else if(ox==0&&oy==0){
				if(s==t)cout<<1<<endl;
				else cout<<0<<endl;
			}
			else cout<<"1\n";
		}
	}
}
//bool ed;
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin.tie(0),cout.tie(0);
	ios::sync_with_stdio(false);
//	cerr<<((&bg)-(&ed))/1024.0/1024<<endl;
	cin>>C;T=1;
	while(T--){
		cin>>n;
		for(int i=1;i<=n;i++) e[i].clear();
		for(int i=1,u,v;i<n;i++){
			cin>>u>>v;
			e[u].pb(v),e[v].pb(u);
		}
		cin>>m;
		if(C<=1){
			sub1::sovle();
			return 0;
		}
		if(C<=2){
			sub2::sovle();
		}
	}
	return 0;
}


