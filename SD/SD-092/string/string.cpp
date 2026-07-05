#include<bits/stdc++.h>
#include<queue>
#define ll long long
#define endl "\n"
#define pe(x) (1ll<<(x))
using namespace std;
const ll N=1e6+5,INF=0x3f3f3f3f3f3f3f3f;
bool bg;
ll n,k;
ll C,T;
string s,t;
ll a[N];
namespace sub1{
	ll bj(ll l,ll r){
		for(int i=l;i<=min(r,l+n-1);i++){
			if(t[i]<s[i-l]) return -1;
			if(t[i]>s[i-l]) return 1;
		}
		if(r-l+1==n) return 0;
		if(r-l+1>n)return 1;
		return -1;
	}
	void sovle(){
		for(int len=n;len<=15;len++){
			for(int S=0;S<pe(len);S++){
				t.clear();
				for(int j=1;j<=len;j++) 
					if(pe(j-1)&S)t+='1';
					else t+='0';
				ll bd=0,bx=0;
				for(int l=0;l<len;l++)
					for(int r=l;r<len;r++){
						ll su=bj(l,r);
//						cout<<l<<' '<<r<<' '<<su<<endl;
						if(su==0) bd=1;
						else if(su<0) bx++;
					}
//				cout<<len<<" ! "<<t<<endl<<bd<<" "<<bx<<endl;
				if(bd&&bx==k){cout<<t<<endl;return;}
			}
		}
		cout<<"Impossible\n";
	}
}
namespace sub2{
	ll w[N],v[N],cnt;
	ll f[N],la[N],cc,an[N];
	void sovle(){
		for(ll x=1;x<=1000;x++){
			ll dx;
			if(x<n) dx=(x+1)*x/2;
			else dx=(x-n+1)*(n-1)+(n-1)*n/2;
			if(dx>k)break;
			w[x]=dx,v[x]=x+1;
			cnt=x;
		}
//		cout<<cnt;return;
		for(int i=0;i<=k;i++) f[i]=INF,la[i]=0;
		f[0]=0;
		for(int i=1;i<=cnt;i++)
			for(int j=w[i];j<=k;j++){
				if(f[j]>f[j-w[i]]+v[i]){
					f[j]=f[j-w[i]]+v[i];
					la[j]=i;
				}
			}
		if(f[k]==INF){
			cout<<"Impossible\n";
			return;
		}
		cc=0;
		ll su=k;
		while(su!=0){
//			cerr<<su<<" "<<la[su]<<' '<<w[la[su]]<<endl;
			an[++cc]=la[su];
			su-=w[la[su]];
		}
		ll bb=0;
		for(int i=1;i<=cc;i++)
			if(an[i]>=n){bb=1;break;}
		if(!bb){
			cout<<"Impossible\n";
			return;
		}
		for(int i=1;i<cc;i++){
			for(int j=1;j<=an[i];j++) cout<<0;
			cout<<1;
		}
		for(int j=1;j<=an[cc];j++) cout<<0;cout<<endl;
	}
}
bool ed;
int main(){
	cin.tie(0),cout.tie(0);
	ios::sync_with_stdio(false);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
//	cerr<<((&ed)-(&bg))/1024.0/1024<<endl;
	cin>>C>>T;
	while(T--){
		cin>>n>>k;
		cin>>s;
		if(C<=3){
			sub1::sovle();
			continue;
		}
		sub2::sovle();
	}
	return 0;
}

