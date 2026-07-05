//GZ-009  贵阳市第一中学 甘梓辰 
#include<bits/stdc++.h>
#define int long long
using namespace std;
int C,t,n,m;
int a[255],b[255],c[10000];
void solve2(){
	int sum=0;
	for(int i=1;i<=n;i++){
		sum^=a[i];
	}
	if(sum==b[1]){
		cout<<"Yes"<<endl;
		for(int i=1;i<n;i++){
			cout<<1<<" ";
		}cout<<endl;
	}else{
		cout<<"No"<<endl;
	}
}
int p[10005],dp[305][305],lstl[305][305],lstr[305][305],lstop[305][305];
void init(){
	dp[2][0]=1;
	for(int i=3;i<=250;i++){
		for(int j=0;j<=i;j++){
			int l=j,r=i-j;
			if(l>=2){
				if(dp[l-2][r+1]){
					dp[l][r]=1;
					lstl[l][r]=l-2;
					lstr[l][r]=r+1;
					lstop[l][r]=1;
//					continue;
				}
			}
			if(r>=2){
				if(dp[l+1][r-2]){
					dp[l][r]=1;
					lstl[l][r]=l+1;
					lstr[l][r]=r-2;
					lstop[l][r]=2;
				}
			}
//			cout<<l<<" "<<r<<" "<<dp[l][r]<<endl;
		}
	}
}
int d[600];
void solve3(){
	if((n-m)%3!=0){
		cout<<"No"<<endl;
		return ;
	}
	for(int i=1;i<=n;i++){
		d[i]=a[i];
		d[i+n]=a[i];
	}
	int P=0;
	for(int i=1;i<=n;i++){
		if(a[(i-1)==0?n:i-1]==a[(i+1)>n?1:i+1]&&a[i]==1&&a[i]==a[(i+1)>n?1:i+1]){
			P=((i-1)==0?n:i-1);
		}
	}
	for(int i=1;i<=n;i++){
		a[i]=d[P+i-1];
	}
	for(int i=1;i<=m;i++){
		d[i]=b[i];
		d[i+m]=b[i];
	}
	P=0;
	for(int i=1;i<=m;i++){
		if(b[(i-1)==0?m:i-1]==b[(i+1)>m?1:i+1]&&b[i]==1&&b[i]==b[(i+1)>m?1:i+1]){
			P=((i-1)==0?m:i-1);
		}
	}
	for(int i=1;i<=m;i++){
		b[i]=d[P+i-1];
	}
	int X=0;
	while(a[X+1]==b[X+1]){
		X++;
	}
	if(X==m){
		cout<<"Yes"<<endl<<endl;
		return ;
	}
	int l=X+1,sum=0;
	for(int i=X+1;i<=n;i++){
		sum^=a[i];
		if(sum==b[l]&&l<m){
			p[l]=i;
			l++;
			sum=0;
		}
	}
	p[m]=n;
	if((l==m&&sum==b[m])||(m==3&&sum==0)){
		p[X]=X;
		vector<int> ans;
		for(int i=X+1;i<=m;i++){
			if(dp[0][p[i]-p[i-1]]){
				int l=0,r=p[i]-p[i-1];
				while(!(l==2&&r==0)){
					ans.push_back(lstop[l][r]);
					int pl=lstl[l][r];
					r=lstr[l][r];
					l=pl;
				}
			}else{
				cout<<"No"<<endl;
				return ;
			}
		}
		for(int i=X+1;i<=m;i++){
			ans.push_back(1);
		}
		cout<<"Yes"<<endl;
		for(int i=0;i<n-m;i++){
			cout<<ans[i]<<" ";
		}
		cout<<endl;
	}else{
		cout<<"No"<<endl;
	}
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>C>>t;
//	C=7;
	init();
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
		}
		if(n==m){
			int flag=1;
			for(int i=1;i<=n;i++){
				if(a[i]!=b[i]){
					cout<<"No"<<endl;
					flag=0;
					break;
				}
			}
			if(flag){
				cout<<"Yes"<<endl<<endl;
			}
			continue;
		}
		if(0){
//			solve1();
		}else if(m==1){
			solve2();
		}else{
			solve3();
		}
	}
	return 0;
}

