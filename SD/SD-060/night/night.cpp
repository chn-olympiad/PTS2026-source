#include<bits/stdc++.h>
#define rd read()
#define ll long long
#define for_(a,b,c) for(int a=b;a<=c;++a)
#define For_(a,b,c) for(int a=b;a>=c;--a)
#define pb push_back
#define pi pair<ll,ll>
#define fs first
#define sc second
#define il inline
#define Cmax(a,b) (a=max(a,(b)))
#define Cmin(a,b) (a=min(a,(b)))
#define Cadd(a,b) (a=(a+(b))%MD)
#define Csub(a,b) (a=(a+MD-(b))%MD)
#define Cmul(a,b) (a=(a*(b))%MD)
#define lowbit(x) ((x)&(-(x)))
using namespace std;
	int TESTID,n,m;
	const int N=260;
	ll a[N],b[N];
	il ll read(){ll d=0;int f=0;char ch=getchar();while(!isdigit(ch)){if(ch=='-')f=1;ch=getchar();}while(isdigit(ch)){d=d*10+ch-'0';ch=getchar();}return f?-d:d;}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	TESTID=rd;
	For_(TT,rd,1){
		n=rd,m=rd;
		for_(i,1,n)a[i]=rd;
		for_(i,1,m)b[i]=rd;
		ll s=0;
		for_(i,1,n)s^=a[i];
		if(s==b[m]){
			cout<<"Yes\n";
			for_(i,1,n-m)cout<<"1 ";
			cout<<"\n";
		}
		else{
			cout<<"No\n";
		}
	}
	
	
	
	
	
	
	
	return 0;
}
