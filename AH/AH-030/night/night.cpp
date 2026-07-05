#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll N=1e5+25;
ll a[N],b[N],n,m,pre[N],suf[N],pw[N],tot;
ll p2s(ll w){
	for(ll i=0;i<tot;i++)if(pw[i]==w)return i;
	return -1;
}
vector<ll> v;
void Try(ll l,ll r,ll idx){
	v.clear();
	for(ll i=1;i<=n;i++)v.push_back(a[i]);
	ll le=0,ri=n;
	while(le<l||ri>r){
		//cerr<<le<<' '<<ri<<'\n';
		while(le<=l-2){
			v.push_back(v[0]^v[1]);
			v.erase(v.begin(),v.begin()+1);
			l++;
			cout<<"1 ";
		}
		while(ri>=r+2){
			ll x=v.back();v.pop_back();
			x^=v.back();v.pop_back();
			v.insert(v.begin(),x);
			r-=2,l--;
			cout<<"2 ";
		}
		if(le==1&&ri==3)return;
	}
	cout<<'\n';
}
void solve1(){
	ll i,j;
	for(i=1;i<=n;i++)cin>>a[i],pre[i]=pre[i-1]^a[i];
	for(i=1;i<=m;i++)cin>>b[i];b[0]=0;
	if(n==2&&a[1]==b[1]&&a[2]==b[2]){cout<<"Yes\n\n";return;}
	swap(b[0],b[2]);
	suf[n+1]=0;
	for(i=n;i>=1;i--)suf[i]=suf[i+1]^a[i];
	for(i=0;i<=n;i++)
		for(j=n+1;j>=1;j--){
			ll w=p2s(abs(n-j+1-i));
			if(w<0)continue;
			ll x=pre[i]^suf[j];
			//cerr<<"no!!\n";
			if(b[w&1]==x){
				cout<<"Yes\n\n";
				for(i=1;i<=n-m;i++)cout<<"1 ";
				cout<<'\n';
				return;
			}
		}
	cout<<"No\n";
}
ll p[N];
void solve(){
	ll n,m,i,j,k;
	cin>>n>>m;ll w=1ll<<(n-m);
	for(i=1;i<=n;i++)cin>>a[i];
	for(i=1;i<=m;i++)cin>>b[i];
	for(i=0;i<w;i++){
		k=i;
		//cerr<<"JJHDJKJS\n";
		ll l=1001,r=n+1000;
		for(j=1;j<=n;j++)p[j+1000]=a[j];
		for(j=1;j<=n-m;j++,k>>=1)
			if(k&1)p[--l]=p[r]^p[r-1],r-=2;
			else p[++r]=p[l]^p[l+1],l+=2;
		bool f=1;//cerr<<(i&1)<<' '<<p[l]<<' '<<p[r]<<'\n';
		for(j=l;j<=r;j++)
			if(p[j]!=b[j-l+1]){f=0;break;}
		if(f){
			cout<<"Yes\n";
			for(j=1;j<=n-m;j++,i>>=1)cout<<(i&1)+1<<' ';
			cout<<'\n';
			return;
		}
	}
	cout<<"No\n";
}
void solve2(){
	ll i,j=0;
	for(i=1;i<=n;i++)cin>>a[i],j^=a[i];
	for(i=1;i<=m;i++)cin>>b[i];
	if(j!=b[1])cout<<"No\n";
	else{
		cout<<"Yes\n";
		for(i=1;i<=n-m;i++)cout<<"1 ";
		cout<<'\n';
	}
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	for(ll i=1;i<=400;i<<=1)pw[tot++]=i;
	ll c,t;
	cin>>c>>t;
	if(c<=2){
		while(t--)solve();
	}
	if(c>=3&&c<=6){
		while(t--){
			cin>>n>>m;
			if(m==2)solve1();
			else solve2();
		}
	}
	//else
	//if()
		while(t--)solve();
	return 0;
}


/*
AFO on 2026.3.7 11:55
 */
