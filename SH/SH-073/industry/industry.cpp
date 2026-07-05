#include<bits/stdc++.h>
using namespace std;
using ll = long long;
const ll N=100005,K=20;
ll c,n,m,h[N],p[N][K],sx[10],sy[10];
vector<ll> to[N];
void solve1(){
	ll d=0;
	for(ll i=1;i<=n;++i){
		if((ll)to[i].size()>1){
			d=i;
			break;
		}
	}
	cin>>m;
	ll s,t,ox,oy,r,topx=0,topy=0,ans=0,x=0,y=0,num=0;
	while(m--){
		cin>>s>>t>>ox>>oy>>r;
		topx=0,topy=0,ans=0,x=0,y=0;
		sx[++topx]=s;
		sy[++topy]=t;
		if(s!=t){
			if(ox){
				if(s!=d)sx[++topx]=d;
				if(t!=d)sx[++topx]=t;
			}
			if(oy){
				if(t!=d)sy[++topy]=d;
				if(s!=d)sy[++topy]=s;
			}
		}
		for(;topx>0;--topx){
			x=sx[topx];
			for(ll j=1;j<=topy;++j){
				y=sy[j];
				num=0;
				if(x==d){
					if(y==d)num=1;
					else num=2;
				}
				else{
					if(y==x)num=1;
					else if(y==d)num=2;
					else num=3;
				}
				if(num<=r)ans++;
			}
		}
		cout<<ans<<"\n";
	}
}
void dfs(ll u,ll fa){
	h[u]=h[fa]+1;
	p[u][0]=fa;
	for(ll k=1;k<K;++k){
		p[u][k]=p[p[u][k-1]][k-1];
	}
	for(ll v:to[u])if(v!=fa){
		dfs(v,u);
	}
}
ll lca(ll u,ll v){
	if(h[u]<h[v])swap(u,v);
	for(ll k=K-1;k>=0;--k){
		if(h[p[u][k]]>h[v])u=p[u][k];
	}
	if(h[u]>h[v])u=p[u][0];
	if(u==v)return u;
	for(ll k=K-1;k>=0;--k){
		if(p[u][k]!=p[v][k]){
			u=p[u][k];
			v=p[v][k];
		}
	}
	return p[u][0];
}
void solve2(){
	dfs(1,0);
	cin>>m;
	ll s,t,ox,oy,r;
	while(m--){
		cin>>s>>t>>ox>>oy>>r;
		if(ox==0&&oy==0){
			if(s==t)cout<<"1\n";
			else cout<<"0\n";
		}
		else if(ox==1&&oy==1){
			cout<<h[s]+h[t]-2*h[lca(s,t)]+1<<"\n";
		}
		else{
			cout<<"1\n";
		}
	}
}
void solveBF(){
	cin>>m;
	ll s,t,ox,oy,r,x,y;
	while(m--){
		cin>>s>>t>>ox>>oy>>r;
		
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>c;
	cin>>n;
	ll u,v;
	for(ll i=1;i<n;++i){
		cin>>u>>v;
		to[u].push_back(v);
		to[v].push_back(u);
	}
	if(c==1)solve1();
	else if(c==2)solve2();
	else solveBF();
	return 0;
}
