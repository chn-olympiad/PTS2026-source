#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define INF 0x3f3f3f3f
#define llINF 0x3f3f3f3f3f3f3f3f
using namespace std;
const int N=100;
int n,m;
int a[N],b[N];
namespace Solve8{
	int tmp[N];
	void solve(){
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(n==m){
			int flag=1;
			for(int i=1;i<=n;i++) if(a[i]!=b[i]) flag=0;
			if(flag){
				cout<<"Yes\n\n";
				return;
			}
		}
		for(int st=0;st<(1<<(n-m));st++){
			int l=320,r=l+n-1;
			for(int i=l;i<=r;i++) tmp[i]=a[i-l+1];
			int p=st;
			for(int i=1;i<=n-m;i++){
				if(!(p&1)){
					tmp[++r]=tmp[l]^tmp[l+1];
					l+=2;
				}
				else{
					tmp[--l]=tmp[r]^tmp[r-1];
					r-=2;
				}
				p>>=1;
			}
//			cout<<l<<" "<<r<<"\n"; 
			int flag=1;
			for(int i=l;i<=r;i++){
//				cout<<tmp[i]<<" ";
				if(tmp[i]!=b[i-l+1]){
					flag=0;
				}
			}
//			cout<<"\n"; 
			if(flag){
				cout<<"Yes\n";
				p=st;
				for(int i=1;i<=n-m;i++){
					cout<<(p&1)+1<<" ";
					p>>=1;
				}
				cout<<"\n";
				return;
			}
		}
		cout<<"No\n";
	}
}
namespace solve4{
	void solve(){
		cin>>n>>m;
		int sum=0;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			sum^=a[i];
		}
		for(int i=1;i<=m;i++) cin>>b[i];
		if(sum==b[1]){
			cout<<"Yes\n";
			for(int i=1;i<=n;i++) cout<<"1 ";
			cout<<"\n";
		}
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	int c,T;
	cin>>c>>T;
	while(T--){
		if(c<=2) Solve8::solve();
		else if(c==3) solve4::solve();
	}
	return 0;
}
