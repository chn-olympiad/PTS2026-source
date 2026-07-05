#include<bits/stdc++.h>
using namespace std;
const int N=340;
int n,m,a[N],b[N];
int dq[N*2],l,r,fla;
vector<int>opt;
void dfs(int len){
	if(fla)return ;
	if(len==m){
		int ck=1;
		for(int i=l;i<=r;i++){
			if(dq[i]!=b[i-l+1])ck=0;
		}
		if(ck){
			fla=1;
			cout<<"Yes\n";
			for(auto e:opt)cout<<e<<" ";
			cout<<"\n";
		}
		return ;
	}
	int p1=dq[l],p2=dq[l+1],b1=dq[r],b2=dq[r-1],ps=(dq[l]^dq[l+1]),bs=(dq[r-1]^dq[r]);
	opt.push_back(1);
	l+=2,dq[++r]=ps;
	dfs(len-1);
	opt.pop_back();
	l-=2,r--,dq[l]=p1,dq[l+1]=p2; 
	if(fla)return ;
	opt.push_back(2);
	r-=2,dq[--l]=bs;
	dfs(len-1);
	opt.pop_back();
	l++,r+=2,dq[r]=b1,dq[r-1]=b2; 
}
void sol(){
	fla=0;
	cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=m;i++)cin>>b[i];
	if(m==1){
		int s1=0,s2=0;
		for(int i=1;i<=n;i++)s1^=a[i];
		for(int i=1;i<=m;i++)s2^=b[i];
		if(s1==s2){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++){
				cout<<1<<" ";
			}
			cout<<"\n";
		}
		else {
			cout<<"No\n";
		}
	}
	else{
		l=100,r=n+100-1;
		opt.clear();
		for(int i=1;i<=n;i++)dq[i+l-1]=a[i];
		dfs(n);
		if(fla==0)cout<<"No\n";
	}
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,_;
	cin>>c>>_;
	while(_--){
		sol();
	}
	return 0;
}
