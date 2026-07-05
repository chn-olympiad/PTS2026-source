#include<bits/stdc++.h>
#define int long long
#define N 255
using namespace std;
int c,n,m,a[N],b[N],aa[N];
void solve(){
	cin>>n>>m;
	for(int i=1;i<=n;i++){
		cin>>a[i];
	}
	for(int i=1;i<=m;i++){
		cin>>b[i];
	}
	if(c<=2){
		for(int i=0;i<(1<<(n-m));i++){
			for(int k=1;k<=n;k++)aa[k]=a[k];
			for(int j=0;j<(n-m);j++){
				if((i>>j)&1){
					int v=a[n-j]^a[n-j-1];
					for(int k=n-j-2;k>=1;k--)
						a[k+1]=a[k];
					a[1]=v;
				}
				else{
					int v=a[1]^a[2];
					for(int k=3;k<=n-j;k++)
						a[k-2]=a[k];
					a[n-j-1]=v;
				}
				a[n-j]=0;
			}
			int flg=1;
			for(int i=1;i<=m;i++){
				if(b[i]!=a[i])flg=0;
			}
			if(flg){
				cout<<"Yes\n";
				for(int j=0;j<(n-m);j++){
					cout<<((i>>j)&1)+1<<' ';
				}
				cout<<'\n';
				return;
			}
			for(int k=1;k<=n;k++)a[k]=aa[k];
		}
		cout<<"No\n";
		return;
	}
	if(m==1){
		int vv=0;
		for(int i=1;i<=n;i++){
			vv^=a[i];
		}
		if(vv==b[1]){
			cout<<"Yes\n";
			for(int i=1;i<n;i++)
				cout<<"1 ";
			cout<<'\n';
		}
		else cout<<"No\n";
		return;
	}
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	int T=1;
	cin>>c>>T;
	while(T--){
		solve();
	}
	return 0;
}