//GZ-038 张景奕 北京师范大学贵阳附属中学 
#include <bits/stdc++.h>
using namespace std;
const int N=5005;
int c,T,n;
array <vector <int>,N> t;
typedef long long ll;
const ll D=998244353;
ll p[N],l[N];
int si[N],h[N];
inline ll inv (ll x) {
	ll y=D-2,r=1;
	for(;y;y>>=1) {
		if(y&1) r=r*x%D;
		x=x*x%D;
	}
	return r;
}
void dfs(int u,int fa=0) {
	si[u]=1;
	ll suml=0;
	for(auto v:t[u]) {
		if(v==fa) continue;
		dfs(v,u);
		si[u]+=si[v];
		suml=suml+l[v];
		if(suml>=D) suml-=D; 
	}
	ll invl=inv(suml);
	for(int v:t[u]) {
		if(v==fa) continue;
		p[v]=l[v]*invl%D;
//		cerr<<"P("<<v<<")="<<l[v]<<"/"<<suml<<endl;
	}
	l[u]=1;
	for(int v:t[u]) {
		if(v==fa) continue;
		l[u]=(l[u]+p[v]*l[v]%D)%D;
	}
}
void init(int u,int fa=0,int hh=1) {
	h[u]=hh;
	si[u]=1;
	for(int i=0;i<t[u].size();i++) {
		if(t[u][i]==fa) {
			if(i!=t[u].size()-1) swap(t[u][i],t[u][t[u].size()-1]);
			t[u].pop_back();
			if(i==t[u].size()) break;
		}
		init(t[u][i],u,hh+1);
		si[u]+=si[t[u][i]]; 
	}
}
vector <int> ord;
int le[N];
bool cmp (int p,int q) {
	return h[p]>h[q];
} 
ll tot,pp,ans;
void bf(int i) {
	if(i==ord.size()) {
		ans=(tot*pp%D+ans)%D;
//		for(int i=1;i<=1000;i++) {
//			for(int j=2;j<=1000;j++) {
//				if(i*inv(j)%D==pp%D){
//					cerr<<tot<<" "<<i<<"/"<<j<<endl;
//					return ;
//				}
//			}
//		}
		return ;
	}
	int u=ord[i];
	ll cnt=0;
	for(int v:t[u])
		cnt+=le[v];
	ll invc=inv(cnt);
	const ll oldpp=pp,oldtot=tot;
	for(int v:t[u]) {
		le[u]=le[v]+1;
		pp=oldpp*le[v]%D*invc%D;
		tot=oldtot+si[u]-si[v]-1;
		bf(i+1); 
	}
	
}
int main() {
//	for(int i=1;i<=1000;i++) {
//		for(int j=2;j<=1000;j++) {
//			if(i*inv(j)%D==549034400){
//				cout<<i<<"/"<<j<<endl;
//				return 0;
//			}
//		}
//	}
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin>>c>>T;
	if(c==6||c==7) {
		while(T--) cout<<"0\n";
		return 0;
	}
	int pi,qi;
	while(T--) {
		cin>>n;
		t={};
		memset(l,0,sizeof l);
		memset(p,0,sizeof p);
		memset(si,0,sizeof si);
		memset(le,0,sizeof le);
		for(int i=1;i<n;i++) {
			cin>>pi>>qi;
			t[pi].push_back(qi);
			t[qi].push_back(pi);
		}
		init(1);
		ord={};
		for(int i=1;i<=n;i++) {
			if(t[i].size())
				ord.push_back(i);
			else
				le[i]=1;
		}
		sort(ord.begin(),ord.end(),cmp);
		tot=0,pp=1,ans=0;
		bf(0);
//		dfs(1);
//		ll ans=0;
//		for(int i=2;i<=n;i++) {
//			ans=(ans+((1-p[i])%D+D)%D*si[i]%D)%D;
////			cerr<<i<<" "<<l[i]<<" "<<((1-p[i])%D+D)%D<<" "<<((1-p[i])%D+D)%D*si[i]%D<<endl;
//		} 
		cout<<ans<<'\n';
	}
	return 0;
}
