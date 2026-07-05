#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
//#define Jiuun_mky
bool LIZ_;
const int maxn=255;
int id_,T_,n,m,len;
int a[maxn],b[maxn];
int val[maxn*3],L,R;
namespace Sol1{
	void sol1(){
		const int state=(1<<len+1);
		for(int s=0;s<state;s++){
			L=n,R=(n<<1)-1;
			for(int i=1;i<=n;i++) val[L+i-1]=a[i];
			for(int i=0;i<len;i++){
				if(s>>i&1) val[--L]=val[R]^val[R-1],R-=2;
				else val[++R]=val[L]^val[L+1],L+=2;
			}
//			for(int i=L;i<=R;i++) cerr<<val[i]<<' ';
//			cerr<<'\n';
			bool fl=1;
			for(int i=1;i<=m;i++) if(b[i]!=val[L+i-1]) fl=0;
			if(fl){
				cout<<"Yes\n";
				for(int i=0;i<len;i++) cout<<(1+(s>>i&1))<<' ';
				cout<<'\n';
				return;
			}
		}
		cout<<"No\n";
	}
}
namespace Sol2{
	void sol2(){
		L=n,R=(n<<1)-1;
		for(int i=1;i<=n;i++) val[L+i-1]=a[i];
		for(int i=0;i<len;i++)
			val[--L]=val[R]^val[R-1],R-=2;
//			for(int i=L;i<=R;i++) cerr<<val[i]<<' ';
//			cerr<<'\n';
		bool fl=1;
		for(int i=1;i<=m;i++) if(b[i]!=val[L+i-1]) fl=0;
		if(fl){
			cout<<"Yes\n";
			for(int i=0;i<len;i++) cout<<1<<' ';
			cout<<'\n';
			return;
		}
		else cout<<"No\n";
	}
}
void Solve(){
	cin>>n>>m;len=n-m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++) cin>>b[i];
	if(n<=20) Sol1::sol1();
	else Sol2::sol2();
}
bool JUUN_;
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>id_>>T_;
	while(T_--) Solve();
	#ifdef Jiuun_mky
	cout<<"\n\nLIMIT "<<(clock()*1000./CLOCKS_PER_SEC)<<"s "<<fixed<<setprecision(3)<<((&LIZ_-&JUUN_)/1000.)<<"mb\n";
	#endif
	return 0;
}
/*
0 1
3 2
3 4 2
6 3
*/
