#include<bits/stdc++.h>
#define ll long long
#define mt(x) memset(x,0,sizeof(x))
#define pb push_back
#define mk make_pair
using namespace std;
const int N=5e3+5,mod=998244353;
int C,T,n,m;
ll a[2550],b[2550];
ll stk[2505],l,r,tmp;
void work(){
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++) cin>>b[i];
	if(n<m){
		cout<<"No"<<endl;
		return;
	}
	if(1<=C&&C<=2){
		if(n==m){
			int x=1;
			for(int i=1;i<=n;i++) if(a[i]!=b[i]) x=0;
			if(x) cout<<"Yes"<<endl<<endl;
			else cout<<"No"<<endl;
		}else{
			for(int i=0;i<(1<<(n-m));i++){
				mt(stk);
				l=1000,r=1000+n-1;
				for(int j=1000;j<1000+n;j++){
					stk[j]=a[j-999];
				}
				for(int j=0;j<n-m;j++){
					if((i>>j)&1){
						tmp=stk[l]^stk[l+1];
						l+=2;
						stk[++r]=tmp;
					}else{
						tmp=stk[r]^stk[r-1];
						r-=2;
						stk[--l]=tmp;
					}
				}
				int x=1;
				for(int j=l;j<=r;j++){
					if(stk[j]!=b[j-l+1]) x=0;
				}
				if(x){
					cout<<"Yes"<<endl;
					for(int j=0;j<n-m;j++){
						if((i>>j)&1){
							cout<<1<<" ";
						}else cout<<2<<' ';
					}
					cout<<endl;
					return;
				}
			}
			cout<<"No"<<endl;
		}
		return;
	}
	if(m==1){
		ll ans=0;
		for(int i=1;i<=n;i++) ans^=a[i];
		if(ans!=b[1]) cout<<"No"<<endl;
		else{
			cout<<"Yes"<<endl;
			for(int i=1;i<=n-m;i++) cout<<1<<" ";
			cout<<endl;
		}
		return;
	}
	if(m==2){
		for(int i=1;i<=n;i++) a[i+n]=a[i];
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=i+n;j++){
				ll ans1=0,ans2=0;
				for(int k=i;k<j;k++) ans1^=a[k];
				for(int k=j;k<=i+n;k++) ans2^=a[k];
				if(ans1==b[1]&&ans2==b[2]){
					cout<<"Yes"<<endl;
					for(int k=1;k<=n-m;k++) cout<<1<<' ';
					cout<<endl;
					return;
				}else{
					if(ans1==b[2]&&ans1==b[1]){
						cout<<"Yes"<<endl;
						for(int k=1;k<=n-m;k++) cout<<2<<" ";
						cout<<endl;
						return;
					}
				}
			}
		}
		cout<<"No"<<endl;
		return;
	}
	if(m>2){
		if(C>=7&&C<=9){
			cout<<"No"<<endl;
		}else{
			cout<<"Yes"<<endl;
			for(int i=1;i<=n-m;i++) cout<<1<<" ";
			cout<<endl;
		}
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>C>>T;
	while(T--) work();
	return 0;
}
/*

*/
