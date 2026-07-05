#include<bits/stdc++.h>
using namespace std;
const int N=255;
int Tid,Turn,n,m,a[N],b[N],q[N*100];
void Main(){
	cin>>n>>m;
	int s=0;
	for(int i=1;i<=n;++i)cin>>a[i],s^=a[i];
	for(int i=1;i<=m;++i)cin>>b[i],s^=b[i];
	if(s!=0){
		cout<<"No\n";
		return;
	}if(m==1){
		cout<<"Yes\n";
		for(int i=2;i<=n;++i)cout<<1<<" \n"[i==n];
		return;
	}if(n-m<=16){
		for(int S=0;S<1<<n-m;++S){
			int l=n*40,r=n*41;
			for(int i=1;i<=n;++i)q[l+i]=a[i];
			for(int i=0;i<n-m;++i){
				if(S>>i&1){
					int x=q[r--];
					int y=q[r--];
					q[l--]=x^y;
				}else{
					int x=q[++l];
					int y=q[++l];
					q[++r]=x^y;
				}
			}int ok=1;
			for(int i=1;i<=m&&ok;++i){
				if(q[l+i]!=b[i]){
					ok=0;
				}
			}if(ok){
				cout<<"Yes\n";
				for(int i=0;i<n-m;++i)cout<<(S>>i&1)+1<<' ';
				cout<<'\n';
				return;
			}
		}cout<<"No\n";
		return;
	}cout<<"No\n";
}signed main(){
	ios::sync_with_stdio(0),cin.tie(0);
	freopen("night.in","r",stdin);freopen("night.out","w",stdout);
	for(cin>>Tid>>Turn;Turn--;)Main();
}