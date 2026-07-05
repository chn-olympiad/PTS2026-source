#include <bits/stdc++.h>
using namespace std;
const int N=255;
int c,T,n,m,a[N],b[N],tmp[2*N];
bool flag;
bool check(int x){
	for(int i=1;i<=n;i++)tmp[i+n]=a[i];
	int L=1+n,R=n+n;
	for(int i=1;i<=(n-m);i++){
		if(x&1){
			tmp[L-1]=tmp[R]^tmp[R-1];
			L--; R-=2;
		}else{
			tmp[R+1]=tmp[L]^tmp[L+1];
			L+=2; R++;
		}
		if(x)x>>=1;
	}
	bool f=1;
	for(int i=L;i<=R;i++){
		if(tmp[i]!=b[i-L+1])f=0;
	}
	return f;
}
void solve1(){
	int ans;
	for(int i=0;i<(1<<(n-m));i++){
		if(check(i)){
			flag=1;
			ans=i;
		}
	}
	if(flag){
		cout<<"Yes"<<'\n';
		for(int i=1;i<=(n-m);i++){
			if(ans&1){
				cout<<2<<' ';
			}else{
				cout<<1<<' ';
			}
			if(ans)ans>>=1;
		}
		cout<<'\n';
	}
	else cout<<"No"<<'\n';
	return ;
}
void solve2(){
	int sum=0;
	for(int i=1;i<=n;i++){
		sum^=a[i];
	}
	if(sum==b[1]){
		cout<<"Yes"<<'\n';
		for(int i=1;i<n;i++)cout<<1<<' ';
		cout<<'\n';
	}
	else cout<<"No"<<'\n';
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--){
		flag=0;
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(c==1||c==2||c==0){
			solve1();
		}
		else if(c==3){
			solve2();
		}
		else{
			cout<<"No"<<'\n';
		}
	}
	return 0;
}
