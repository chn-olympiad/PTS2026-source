#include<bits/stdc++.h>
#include<iostream>
#define umap unordered_map
#define mset multiset
#define fi first
#define se second
#define pb push_back
#define mkp make_pair
#define yes cout<<"Yes\n"
#define no cout<<"No\n"
#define all(x) (x).begin(),(x).end()
#define tmax(a,b) (a)=max((a),(b))
#define tmin(a,b) (a)=min((a),(b))
#define cout(x) cout<<fixed<<setprecision(x)

using namespace std;
typedef long long LL;typedef pair<int,int> PII;
typedef vector<int> vi;typedef vector<PII> vp;
typedef array<int,3> a3;typedef vector<a3> va3;

const int N=250+5;
int c,n,m,a[N],b[N];

namespace sub1{
	const int Mod1=1e9+7,Mod2=998244353,b1=131,b2=13331;
	int invb1,invb2;
	struct Hash{
		int pw[N],val1,val2;
		bool check(){
			return val1==val2;
		}
	}h1,h2;
	vi ans;
	int c[N*3];
	int qpow(int a,int b,int Mod){
		int res=1;
		while(b){
			if(b&1){
				res=(LL)res*a%Mod;
			}
			b>>=1;
			a=(LL)a*a%Mod;
		}
		return res;
	}
	int inv(int x,int Mod){
		return qpow(x,Mod-2,Mod);
	}
	bool found;
	void dfs(int i,int l,int r){
//		cout<<"["<<l<<","<<r<<"]("<<h1.val2<<","<<h2.val2<<")\n";
//		for(auto op:ans){
//			cout<<op<<" ";
//		}cout<<":";
//		for(int i=l;i<=r;i++){
//			cout<<c[i]<<" ";
//		}cout<<"\n";
		if(i==n-m+1){
			if(h1.check()&&h2.check()){
				yes;
				for(auto op:ans){
					cout<<op<<" ";
				}
				cout<<"\n";
				found=1;
			}
			return;
		}
		ans.pb(1);
		int x=c[l],y=c[l+1],tmp1=h1.val2,tmp2=h2.val2;
		c[r+1]=x^y;
		h1.val2=((((LL)h1.val2-(LL)h1.pw[r-l]*c[l]%Mod1-(LL)h1.pw[r-l-1]*c[l+1]%Mod1)%Mod1+Mod1)%Mod1*b1%Mod1+c[r+1])%Mod1;
//		cout<<h1.pw[r-l]*c[l]<<" "<<h1.pw[r-l-1]*c[l+1]<<" "<<b1<<" "<<c[r+1]<<"?\n";
		h2.val2=((((LL)h2.val2-(LL)h2.pw[r-l]*c[l]%Mod2-(LL)h2.pw[r-l-1]*c[l+1]%Mod2)%Mod2+Mod2)%Mod2*b2%Mod2+c[r+1])%Mod2;
		c[l]=c[l+1]=0;
		dfs(i+1,l+2,r+1);
		if(found) return;
		ans.pop_back();
		c[r+1]=0;
		c[l]=x,c[l+1]=y;
		h1.val2=tmp1,h2.val2=tmp2;
		
		ans.pb(2);
		x=c[r],y=c[r-1];
		c[l-1]=x^y;
		h1.val2=((((LL)h1.val2-c[r]-(LL)b1*c[r-1]%Mod1)%Mod1+Mod1)%Mod1*invb1%Mod1*invb1%Mod1+(LL)h1.pw[(r-2)-(l-1)]*c[l-1]%Mod1)%Mod1;
		h2.val2=((((LL)h2.val2-c[r]-(LL)b2*c[r-1]%Mod2)%Mod2+Mod2)%Mod2*invb2%Mod2*invb2%Mod2+(LL)h2.pw[(r-2)-(l-1)]*c[l-1]%Mod2)%Mod2;
		c[r]=c[r-1]=0;
		dfs(i+1,l-1,r-2);
		if(found) return;
		ans.pop_back();
		c[l-1]=0;
		c[r]=x,c[r-1]=y;
		h1.val2=tmp1,h2.val2=tmp2;
	}
	void solve(){
		invb1=inv(b1,Mod1),invb2=inv(b2,Mod2);
		for(int i=1;i<=n*3;i++) c[i]=0;
		found=h1.val1=h1.val2=h2.val1=h2.val2=0;
		ans.clear();
		for(int i=n+1;i<=n+n;i++){
			c[i]=a[i-n];
			h1.val2=((LL)h1.val2*b1%Mod1+c[i])%Mod1;
			h2.val2=((LL)h2.val2*b2%Mod2+c[i])%Mod2;
		}
		h1.pw[0]=h2.pw[0]=1;
		for(int i=1;i<=n;i++){
			h1.pw[i]=(LL)h1.pw[i-1]*b1%Mod1;
			h2.pw[i]=(LL)h2.pw[i-1]*b2%Mod2;
		}
		for(int i=1;i<=m;i++){
			h1.val1=((LL)h1.val1*b1%Mod1+b[i])%Mod1;
			h2.val1=((LL)h2.val1*b2%Mod2+b[i])%Mod2;
		}
//		cout<<h1.val1<<" "<<h2.val1<<","<<h1.val2<<" "<<h2.val2<<"!!!!!!\n";
		dfs(1,n+1,n+n);
		if(!found){
			no;
		}
	}
}
namespace sub2{
	void solve(){
		int res=0;
		for(int i=1;i<=n;i++){
			res^=a[i];
		}
		if(res==b[1]){
			yes;
			for(int i=1;i<=n-1;i++){
				cout<<"1 ";
			}
			cout<<"\n";
		}else{
			no;
		}
	}
}

void clear(){
}
void solve(){
	cin>>n>>m;
	for(int i=1;i<=n;i++){
		cin>>a[i];
	}
	for(int i=1;i<=m;i++){
		cin>>b[i];
	}
	if(n-m<=16){
		sub1::solve();
	}else if(m==1){
		sub2::solve();
	}else{
		no;
	}
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int t;cin>>c>>t;
	while(t--) clear(),solve();
	return 0;
}
/*
0 1
7 2
7 5 4 5 6 5 3
5 6


*/

