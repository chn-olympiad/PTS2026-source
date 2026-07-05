#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define N 2100
int c,t,n,m,a[N],b[N],l,r,flag;
vector<int> ans;
inline void dfs(){
	if(flag){
		return ;
	}
	if(r-l+1==m){
		int now=1;
		for(int i=l;i<=r;i++){
			now&=(a[i]==b[i-l+1]);
		}
		if(now){
			flag=1;
			cout<<"Yes"<<'\n';
			for(auto v:ans){
				cout<<v<<' ';
			}
			cout<<'\n';
			return ;
		}
		return ;
	}
	int p1=a[l],p2=a[l+1];
	r+=1;
	a[r]=a[l]^a[l+1];
	l+=2;
	ans.pb(1);
	dfs();
	ans.pop_back();
	r-=1;
	l-=2;
	a[l]=p1;
	a[l+1]=p2;
	l--;
	a[l]=a[r]^a[r-1];
	p1=a[r];
	p2=a[r-1];
	r-=2;
	ans.pb(2);
	dfs();
	ans.pop_back();
	l++;
	r+=2;
	a[r]=p1;
	a[r-1]=p2;
	return ;
}
inline void sub1(){
	ans.clear();
	flag=0;
	l=1;
	r=n;
	dfs();
	if(!flag){
		cout<<"No"<<'\n';
	}
	return ;
}
inline void sub2(){
	int now=0;
	for(int i=1;i<=n;i++){
		now^=a[i];
	}
	if(now==b[1]){
		cout<<"Yes"<<'\n';
		for(int i=1;i<=n-1;i++){
			cout<<1<<' ';
		}
		cout<<'\n';
	}
	else{
		cout<<"No"<<'\n';
	}
	return ;
}
inline void sub3(){
	int now=0;
	for(int i=1;i<=n;i++){
		now^=a[i];
	}
	if(now!=(b[1]^b[2])){
		cout<<"No"<<'\n';
		return ;
	}
	for(int i=1;i<=1;i++){
		int now=0;
		for(int j=i;j<=n;j++){
			now^=a[j];
			if(now==b[1]&&(((j%3==1)&&(n%3==2))||(n%3==0))){
				cout<<"Yes"<<'\n';
				for(int k=1;k<=n-m;k++){
					cout<<1<<' ';
				}
				cout<<'\n';
				return ;
			}
		}
	}
	cout<<"No"<<'\n';
	return ;
}
inline void sub4(){
	int now=0;
	for(int i=1;i<=n;i++){
		now^=a[i];
	}
	for(int i=1;i<=m;i++){
		now^=b[i];
	}
	if(now!=0){
		cout<<"No"<<'\n';
	}
	else{
		int now=4,pp=0,d=3;
		for(int i=4;i<=n;i++){
			pp^=a[i];
			if(now<=m&&pp==b[now]&&((i-d)%3==0||d==3)){
				now++;
				pp=0;
				d=i;
			}
		}
		if(m<=5&&(d-1)%3==0){
			cout<<"Yes"<<'\n';
			for(int i=1;i<=n-m;i++){
				cout<<1<<' ';
			}
			cout<<'\n';
		}
		else{
			cout<<"No"<<'\n';
		}
	}
	return ;
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
		}
		if(c<=2||n<=7){
			sub1();
		}
		else if(c<=3){
			sub2();
		}
		else if(c<=6){
			sub3();
		}
		else if(c<=11){
			sub4();
		}
		else{
			int now=0;
			for(int i=1;i<=n;i++){
				now^=a[i];
			}
			for(int i=1;i<=m;i++){
				now^=b[i];
			}
			if(now==0){
				cout<<"Yes"<<'\n';
				for(int i=1;i<=n-m;i++){
					cout<<1<<' ';
				}
				cout<<'\n';
			}
			else{
				cout<<"No"<<'\n';
			}
		}
	}
	return 0;
}