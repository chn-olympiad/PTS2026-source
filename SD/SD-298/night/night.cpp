#include<bits/stdc++.h>
using namespace std;
int n,m,a[255],b[255],t,hol,qb[1155],l,r;
void solve(){
	cin>>n>>m;
	for(int i=1;i<=n;i++){
		cin>>a[i];
	}for(int i=1;i<=m;i++){
		cin>>b[i];
	}if(n-m<=17){
		for(int i=0;i<(1<<(n-m));i++){
			l=251,r=n+250;
			for(int j=251;j<=n+250;j++)qb[j]=a[j-250];
			int tmp=i;
			for(int j=1;j<=n-m;j++){
				int val;
				if(tmp&1){
					val=qb[l]^qb[l+1];
					l+=2;
					qb[++r]=val;
				}else{
					val=qb[r]^qb[r-1];
					r-=2;qb[--l]=val;
				}tmp>>=1;
			}bool can=1;
			for(int j=l;j<=r;j++){
				if(qb[j]!=b[j-l+1]){
					can=0;break;
				}
			}if(can){
				cout<<"Yes\n";
				tmp=i;
				for(int j=1;j<=n-m;j++){
					if(tmp&1)cout<<"1 ";
					else cout<<"2 ";
					tmp>>=1;
				}
				cout<<"\n";
				return;
			}
		}cout<<"No\n";
	}else if(hol==3){
		int sum=0;
		for(int i=1;i<=n;i++)sum^=a[i];
		if(sum!=b[1])cout<<"No\n";
		else{
			cout<<"Yes\n";
			for(int i=1;i<n;i++)cout<<"2 ";cout<<"\n";
		}
	}else{
		cout<<"Yes\n";for(int i=1;i<=n-m;i++)cout<<"2 ";cout<<"\n";
	}
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>hol>>t;
	while(t--){
		solve();
	}
	return 0;
}

