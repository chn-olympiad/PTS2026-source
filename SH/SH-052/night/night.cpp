#include<bits/stdc++.h>
using namespace std;
const int N=600;
int n,m,a[N],b[N],c[N];
void MAIN(){
	cin>>n>>m;
	for(int i=n+1;i<=2*n;i++) cin>>a[i],c[i]=a[i];
	for(int i=1;i<=m;i++) cin>>b[i];
	if(m==1){
		int t=0;
		for(int i=n+1;i<=2*n;i++) t^=a[i];
		if(t==b[1]){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++) cout<<1<<" ";
			cout<<'\n';
		}
		else{
			cout<<"No\n";
		}
		return;
	}
	
	int l=n+1,r=2*n;
	for(int i=0;i<(1<<(n-m));i++){
		for(int j=n+1;j<=2*n;j++) a[j]=c[j];
		l=n+1;r=2*n;
		for(int j=0;j<(n-m);j++){
			int t=(i>>j)&1;
			if(i==4){
				
			}
			if(t==0){
				a[++r]=a[l]^a[l+1];
				l+=2;
			}
			else{
				a[--l]=a[r]^a[r-1];
				r-=2;
			}
			
		}
		bool f=1;
		
		for(int j=l;j<=r;j++) if(a[j]!=b[j-l+1]){
			f=0;
			break;
		}
		if(f){
			cout<<"Yes\n";
			for(int j=0;j<(n-m);j++) cout<<((i>>j)&1)+1<<" ";
			cout<<'\n';
			return;
		}
	}
	cout<<"No\n";
	return;
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	int c,t;cin>>c>>t;
	while(t--) MAIN();
	return 0;
}
