#include<bits/stdc++.h>
using namespace std;

const int maxn=305;
int _,T,n,m,a[maxn],b[maxn];
namespace s1{
	int tmp[maxn];
	void main(){
		if(n==m){
			bool ok=1;
			for(int i=1;i<=n;i++){
				if(a[i]!=b[i]){
					ok=0;
					break;
				}
			}
			if(ok) cout<<"Yes\n\n";
			else cout<<"No\n";
			return;
		}
		for(int S=0;S<1<<(n-m);S++){
			int l=n+1,r=2*n;
			for(int i=n+1;i<=2*n;i++) tmp[i]=a[i-n];
			for(int i=0;i<n-m;i++){
				if(S>>i&1){
					tmp[++r]=tmp[l]^tmp[l+1];
					l+=2;
				}
				else{
					tmp[--l]=tmp[r]^tmp[r-1];
					r-=2;
				}
			}
			bool ok=1;
			for(int i=l,j=1;i<=r;i++,j++){
				if(tmp[i]!=b[j]){
					ok=0;
					break;
				}
			}
			if(ok){
				cout<<"Yes\n";
				for(int i=0;i<n-m;i++) cout<<((S>>i&1)?1:2)<<' ';
				cout<<'\n';
				return;
			}
		}
		cout<<"No\n";
	}
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>_>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(_<=2) s1::main();
		else if(_==3){
			int sum=0;
			for(int i=1;i<=n;i++) sum^=a[i];
			cout<<(sum==b[1]?"Yes\n":"No\n");
			if(sum==b[1]){
				for(int i=1;i<n;i++) cout<<"1 ";
				cout<<'\n';
			}
		}
	}
	return 0;
}
