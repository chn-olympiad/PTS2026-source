#include<bits/stdc++.h>
using namespace std;
int c,t,n,m,a[259],b[259],d[60],bs;
bool fans,xd[20];
bool check(){
	for(int i=20;i-19<=n;++i)d[i]=a[i-19];
	int l=20;
	int r=19+n;
	for(int i=1;i<=bs;++i){
		if(!xd[i]){
			d[++r]=d[l]^d[l+1];
			l+=2;
		}
		else{
			d[--l]=d[r]^d[r-1];
			r-=2;
		}
	}
	for(int i=1;i<=m;++i){
		if(b[i]!=d[l+i-1])return 0;
	}
	return 1;
}
void getans(int cur){
	if(fans)return;
	if(cur==bs+1){
		if(check()){
			fans=1;
			cout<<"Yes\n";
			for(int i=1;i<=bs;++i){
				cout<<(int)xd[i]+1<<" ";
			}
			cout<<"\n";
		}
		return;
	}
	xd[cur]=0;
	getans(cur+1);
	xd[cur]=1;
	getans(cur+1);
	return;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;++i)cin>>a[i];
		for(int i=1;i<=m;++i)cin>>b[i];
		if(c==3){
			int sum=0;
			for(int i=1;i<=n;++i){
				sum^=a[i];
			}
			if(sum==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;++i)cout<<"1 ";
				cout<<"\n";
			}
			else cout<<"No\n";
		}
		else if(c<=2){
			fans=0;
			bs=n-m;
			getans(1);
			if(!fans)cout<<"No\n";
		}
		else if(c>=4&&c<=6){
			int sum1=0;
			int sum2=b[1]^b[2];
			for(int i=1;i<=n;++i)sum1^=a[i];
			if(sum1==sum2){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;++i)cout<<"1 ";
				cout<<"\n";
			}
			else cout<<"No\n";
		}
	}
}
