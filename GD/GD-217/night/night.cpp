#include<bits/stdc++.h>
using namespace std;
const int N=3005;
int FID,T,n,m,sa[N],a[N],b[N],op[N],as,bs;
bool dfs(int x) {
	if(x>n-m) {
		int l=n*3+1,r=n*4;
		for(int i=l;i<=r;i++) sa[i]=a[i-l+1];
		for(int i=1;i<=n-m;i++) {
			if(op[i]==1) sa[r+1]=sa[l]^sa[l+1],l+=2,r++;
			else sa[l-1]=sa[r]^sa[r-1],r-=2,l--;
		}
		for(int i=l;i<=r;i++) if(sa[i]!=b[i-l+1]) return false;
//		for(int i=l;i<=r;i++) cout<<sa[i]<<" ";
//		cout<<"\n";
		return true;
	}
	op[x]=1;
	if(dfs(x+1))return true;
	op[x]=2;
	if(dfs(x+1))return true;
	return false;
}
int main() {
	freopen("night.in","r",stdin);
//	freopen("night1.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>FID>>T;
	while(T--) {
		cin>>n>>m;
		as=bs=0;
		for(int i=1;i<=n;i++) cin>>a[i],as^=a[i];
		for(int i=1;i<=m;i++) cin>>b[i],bs^=b[i];
		if(as!=bs) {
			cout<<"No\n";
			continue;
		}
		if(m==1) {
			cout<<"Yes\n";
			for(int i=1;i<n;i++) cout<<"1 ";
			cout<<"\n";
			continue;
		}
		if(n<=16) {
			if(dfs(1)) {
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++) cout<<op[i]<<" ";
				cout<<"\n";
			}
			else {
				cout<<"No\n";
			}
		}
	}
}
