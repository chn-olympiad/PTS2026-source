#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<int,int>;
const ll mod = 998244353;
ll qpow(ll a,ll b){
	ll ans=1,base=a;
	while(b){
		if(b&1)ans=ans*base%mod;
		base=base*base%mod;
		b>>=1;
	}
	return ans;
}
int n,k,c,cnt,res;
string s;
string r[500050],ans[500050];
//int a[500050];
//vector<int>e[500050];
int sd[50],st[50],cntt;
int dd[100010];
bool chk(int x){
	int r=sqrt(2*x);
	for(int i=r-10;i<=r+10;i++)
		if(i*(i+1)==2*x)return true;
	
	return false;
}
void solve(){
	cin>>n>>k>>s;
//	s='$'+s;
	if(c<=3){
	//	cout<<s<<endl;
		ll ltt=1;
		for(int i=0;i<n;i++)ltt=ltt*2+s[i]-'0';
		res=0;
		for(int l=1;l<=15;l++){
			for(int i=0;i<(1<<l);i++){
				string t;
				int ch=i;
				for(int j=1;j<=l;j++)t+=ch%2+'0',ch/=2;
				cnt=0;
				if(t.size()<s.size())continue; 
				bool flg=0;
				for(int i=0;i<t.size();i++){
					string st;ll lt=1;st.clear();
					for(int j=i;j<t.size();j++){
						lt=lt*2+t[j]-'0';
						st+=t[j];
						cnt+=(s>st);
						flg|=(lt==ltt);
					} 
				}
				if(!flg)continue; 
				if(cnt==k)ans[++res]=t;
			}
		}
		sort(ans+1,ans+res+1,[](string x,string y){return x.size()<y.size();});
		if(res<1)cout<<"Impossible"<<endl;
		else cout<<ans[1]<<endl;
		return;
	}
	if(c<=6){
		while((ll)(s.size()*(n-1)-(n)*(n-1)/2)<k)s+='0';
		if((s.size()*(n-1)-(n)*(n-1)/2)==k)cout<<s<<endl;
		else cout<<"Impossible"<<endl;
	//	cout<<s.size()<<endl;
		return;
	}
	vector<pii>e;
	if(c<=9){
		for(int y=1;y<=k;y++){
			for(int x=1;x<=k;x++){
				if((n+x+y)*(n+x+y+1)/2==k+(y+1)*y/2+1){
					e.push_back({x,y});	
				}
			}
		}
		sort(e.begin(),e.end(),[](pii x,pii y){return x.first+x.second<y.first+y.second;});
		if(!e.size())cout<<"Impossible"<<endl;
		else{
			for(int i=1;i<=e[0].first;i++)cout<<0;
			cout<<s;
			for(int i=1;i<=e[0].second;i++)cout<<0;
			cout<<endl;
		}
		return;
	}
	cout<<"Impossible"<<endl;
	return;
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int T;
	cin>>c>>T;
	while(T--)solve();
	return 0;
}
