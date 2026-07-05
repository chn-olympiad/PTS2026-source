#include<bits/stdc++.h>
#define ll long long
#define N 5001
using namespace std;
ll c,t,n,m,a[N],b[N],ans[N],sum;
bool dfs(ll l,ll r,ll num){
	//cout<<l<<' '<<r<<' '<<m<<endl;
	if(r-l+1<m) return false;
	if(r-l+1==m){
		bool flag=true;
		//cout<<"LOOK"<<' '<<l<<' '<<r<<':';
		for(int i=1;i<=m;i++){
			//cout<<a[l+i-1]<<' '; 
			if(a[l+i-1]!=b[i]){
				flag=false;
				break;
			}
		}
		if(flag){
			cout<<"Yes"<<endl;
			for(int i=1;i<=n-m;i++) cout<<ans[i]<<' ';
			cout<<endl;
			return true;
		}else return false;
	}
	ll ls1=a[l-1],ls2=a[r+1];
	a[l-1]=a[r-1]^a[r];
	ans[num+1]=2;
	if(dfs(l-1,r-2,num+1)) return true;
	a[l-1]=ls1;
	a[r+1]=a[l]^a[l+1];
	ans[num+1]=1;
	if(dfs(l+2,r+1,num+1)) return true;
	a[r+1]=ls2;
	return false;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1000;i<=n+999;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(c==1||c==2){
			if(!dfs(1000,n+999,0)) cout<<"No"<<endl;
		}else if(c==3){
			sum=a[1000];
			for(int i=1001;i<=n+999;i++) sum^=a[i];
			if(sum==b[1]){
				cout<<"Yes"<<endl;
				for(int i=1;i<=n-m;i++) cout<<1<<' ';
				cout<<endl;
			}else cout<<"No"<<endl;
		}else{
			cout<<"No"<<endl;
		}
	}
	return 0;
}
