#include<bits/stdc++.h>
using namespace std;
const int N=250;
int c,T,n,m;
bool flag;
string ans;
int a[N+5],b[N+5];
int pre[N+5];
bool f[N+5][N+5];
void solve1(){
	int sum=0;
	for(int i=1;i<=n;++i)
		sum^=a[i];
	if(sum!=b[1])
		cout<<"No\n";
	else{
		cout<<"Yes\n";
		for(int i=1;i<=n-1;++i)
			cout<<1<<' ';
		cout<<'\n';
	}
}
bool ok(int l,int r){
	for(int i=l;i<=r;++i)
		if(a[i]!=b[i-l+1])
			return false;
	return true;
}
void solve2(int l,int r,string sum){
	if(flag)
		return ;
	if(r-l+1==m){
		if(ok(l,r)){
			flag=true;
			ans=sum;
		}
		return ;
	}
	a[r+1]=a[l]^a[l+1];
	solve2(l+2,r+1,sum+"1 ");
	a[l-1]=a[r]^a[r-1];
	solve2(l-1,r-2,sum+"2 ");
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;++i)
			cin>>a[i];
		for(int i=1;i<=m;++i)
			cin>>b[i];
		if(m==1)
			solve1();
		else if(n<=16&&m<=16){
			for(int i=30;i<=30+n-1;++i)
				a[i]=a[i-30+1];
			flag=false;
			solve2(30,30+n-1,"");
			if(!flag)
				cout<<"No\n";
			else cout<<"Yes\n"<<ans<<'\n';
		}
	}
	return 0;
}

