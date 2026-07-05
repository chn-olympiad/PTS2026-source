#include<bits/stdc++.h>
#define ll int
#define eb emplace_back
using namespace std;
const ll _=2e5+5;
ll ID,n,q,x,y,ox,oy,z,k,c[_][18],d[_],i,j;vector<ll>E[_];
void p1(ll x,ll fa){
	d[x]=d[fa]+1;c[x][0]=fa;
	for(ll y:E[x])if(y!=fa)p1(y,x);
}
ll lca(ll x,ll y){
	if(x==y)return x;
	if(d[x]<d[y])x^=y^=x^=y;
	for(ll i=18;i--;)if(d[x]-(1<<i)>=d[y])x=c[x][i];
	if(x==y)return x;
	for(ll i=18;i--;)if(c[x][i]!=c[y][i])x=c[x][i],y=c[y][i];
	return c[x][0];
}
void P1(){
	cin>>q;
	for(k=1;(ll)E[k].size()!=n-1;k++);
	while(q--){
		cin>>x>>y>>ox>>oy>>z;
		if(ox==0&&oy==0){
			if(x==y)cout<<"1\n";
			else if(x==k)cout<<(2<=z)<<'\n';
			else if(y==k)cout<<(2<=z)<<'\n';
			else cout<<(3<=z)<<'\n';
		}
		if(ox+oy==1){
			if(x==y)cout<<"1\n";
			else if(x==k||y==k)cout<<1+(2<=z)<<'\n';
			else cout<<1+(2<=z)+(3<=z)<<'\n';
		}
		if(ox==1&&oy==1){
			if(x==y)cout<<"1\n";
			else if(x==k||y==k)cout<<2+2*(2<=z)<<'\n';
			else cout<<3+4*(2<=z)+2*(3<=z)<<'\n';
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>ID>>n;
	for(i=1;i<n;i++)cin>>x>>y,E[x].eb(y),E[y].eb(x);
	if(ID==1)return P1(),0;
	p1(1,0);
	for(i=1;(1<<i)<=n;i++)for(j=1;j<=n;j++)c[j][i]=c[c[j][i-1]][i-1];
	cin>>q;
	while(q--){
		cin>>x>>y>>ox>>oy>>z;
		if(z==1){
			if(ox+oy==0)cout<<(x==y)<<'\n';
			if(ox+oy==1)cout<<"1\n";
			if(ox+oy==2)cout<<d[x]+d[y]-2*d[lca(x,y)]+1<<'\n';
		}
		else cout<<"0\n";
	}
}