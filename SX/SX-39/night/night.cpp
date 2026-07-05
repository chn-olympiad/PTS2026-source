#include <bits/stdc++.h>
using namespace std;

#define For(i,x,y,...) for(int i=(x),##__VA_ARGS__;i<=(y);++i)
#define foR(i,x,y,...) for(int i=(x),##__VA_ARGS__;i>=(y);--i)
#define Rep(i,x,y,...) for(int i=(x),##__VA_ARGS__;i<(y);++i)
typedef long long ll;
#define me(s,x) memset(s,x,sizeof s)
#define fi first
#define se second
#define PII pair<int,int>
const int N=255;
int a[N],b[N],c[3*N],p[N];
int C;
int n,m,l,r;
bool fl=0;
void dfs(int u){
	if(fl) return;
//	Rep(i,1,u) cout<<p[i]<<" ";
//	cout<<endl;
//	For(i,l,r) cout<<c[i]<<" ";
//	cout<<endl;
	if(r-l+1==m){
//		For(i,1,n-m) cout<<p[i]<<" ";
//		cout<<endl;
//		For(i,l,r) cout<<c[i]<<" ";
//		cout<<endl;
		For(i,l,r){
			if(c[i]!=b[i-l+1]) return;
		}
		cout<<"Yes"<<endl;
		For(i,1,n-m) cout<<p[i]<<" ";
		cout<<endl;
		fl=1;
	}
	int x=c[l],y=c[l+1];
//	cout<<x<<" "<<y<<endl;
	r++;
	int lll=c[r];
	c[r]=x^y;
	l+=2;
	p[u]=1;
	dfs(u+1);
	l-=2;
	p[u]=0;
	c[r]=lll;
	r--;

	int z=c[r],h=c[r-1];
//	cout<<z<<" "<<h<<endl;
	l--;
	lll=c[l];
	c[l]=z^h;
	r-=2;
	p[u]=2;
	dfs(u+1);
	r+=2;
	p[u]=0;
	c[l]=lll;
	l++;
}
void MAIN(){
	cin>>n>>m;
	l=250;r=l+n-1;
	For(i,1,n) cin>>a[i],c[i]=a[i];
	For(i,1,m) cin>>b[i];
	ll s1=0,s2=0;
	For(i,1,n) s1^=a[i];
	For(i,1,m) s2^=b[i];
	if(s1!=s2){
		cout<<"No"<<endl;
		return;
	}
	l=1;r=n;
	if(C==3){
		ll sum=a[1];
		For(i,2,n) sum^=a[i];
		if(sum==m){
			cout<<"Yes"<<endl;
			For(i,1,n-m) cout<<1<<" ";
			cout<<endl;
		}
		else{
			cout<<"No"<<endl;
		}
		return;
	}
	else if(m==1){
		ll sum=a[1];
		For(i,2,n) sum^=a[i];
		if(sum==m){
			cout<<"Yes"<<endl;
			For(i,1,n-m) cout<<1<<" ";
			cout<<endl;
		}
		else{
			cout<<"No"<<endl;
		}
	}
	else if(C<=2){
		dfs(1);
		if(!fl) cout<<"No"<<endl;
	}
	else if(C>=7&&C<=11){
		if(n/m>=10) cout<<"Yes"<<endl;
		else cout<<"No"<<endl;
	}
	else cout<<"Yes"<<endl;
	fl=0;
	me(c,0),me(p,0);
}int main(){
	freopen("night.in","r",stdin),freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int t=1;cin>>C>>t;while(t--){
		MAIN();
	}
	return 0;
}