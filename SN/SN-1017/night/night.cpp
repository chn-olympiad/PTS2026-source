//SN-1017 张之奇 西安铁一中学 
#include <bits/stdc++.h>
using namespace std;

const int maxn=255;
int n,m,c;
int a[maxn],b[maxn];
int bb[maxn];

void solve(){
	cin>>n>>m;
	for (int i=1;i<=n;i++)	cin>>a[i];
	for (int i=1;i<=m;i++)	cin>>b[i];
	if (c==3){
		int tot=0;
		for (int i=1;i<=n;i++)	tot^=a[i];
		if (tot==b[1]){
			cout<<"Yes\n";
			for (int i=1;i<=n-m;i++)	cout<<1<<" ";
			cout<<"\n";
		}
		else	cout<<"No\n";
		return ;
	}
	if (n==m){
		int flag=0;
		for (int i=1;i<=m;i++){
			if (b[i]!=a[i]){
				flag=1;
				break;
			}
		}
		if (flag==0)	cout<<"Yes\n\n";
		else	cout<<"No\n";
		return ;
	}
	int k=n-m;
	for (int sta=0;sta<(1<<k);sta++){
		int l=1,r=n;
		for (int i=1;i<=n;i++)	bb[i]=a[i];
		for (int i=1;i<=k;i++){
			if (sta&(1<<(i-1))){
				int t=bb[r]^bb[r-1];
				r--;
				for (int i=r;i>=l;i--)	bb[i]=bb[i-1];
				bb[l]=t;
			}
			else {
				int t=bb[l]^bb[l+1];
				l++;
				for (int i=l;i<=r-1;i++)	bb[i]=bb[i+1];
				bb[r]=t;
			}
		}
		int flag=0;
		for (int i=1;i<=m;i++){
			if (bb[i+l-1]!=b[i]){
				flag=1;
				break;
			}
		}
		if (flag==0){
			cout<<"Yes\n";
			for (int i=1;i<=k;i++){
				if (sta&(1<<(i-1)))	cout<<2<<" ";
				else	cout<<1<<" ";
			}
			cout<<"\n";
			return ;
		}
	}
	cout<<"No\n";
}

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int T;for (cin>>c>>T;T--;)
	solve();
	return 0;
}
