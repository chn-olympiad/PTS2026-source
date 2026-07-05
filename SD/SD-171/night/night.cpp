#include<bits/stdc++.h>
using namespace std;
int c,t,a[6000],n,m,x,y,w,b[6000];
stack<int>s1,s2;
void dfs(int x[6000],int len,int l,int r){
	if(len==m){
		for(int i=1;i<=m;i++)if(b[i]!=x[l+i-1])return;
		cout<<"Yes\n";
		while(!s1.empty())s2.push(s1.top()),s1.pop();
		while(!s2.empty())cout<<s2.top()<<' ',s2.pop();
		cout<<endl;
		w=1;
		return;
	}
	if(w==0){
		x[r+1]=x[l]^x[l+1];
		int v1=x[l],v2=x[l+1];
		x[l]=x[l+1]=0;
		s1.push(1);
		dfs(x,len-1,l+2,r+1);
		x[l]=v1,x[l+1]=v2;
		if(w==0)s1.pop();
		x[r+1]=0;
	}
	if(w==0){
		x[l-1]=x[r]^x[r-1];
		int v1=x[r],v2=x[r-1];
		x[r]=x[r-1]=0;
		s1.push(2);
		dfs(x,len-1,l-1,r-2);
		x[r]=v1,x[r-1]=v2;
		if(w==0)s1.pop();
		x[l-1]=0;
	}
}
signed main(){
	freopen("night.in","r",stdin);freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		if(m>1){
			w=0;
			while(!s1.empty())s1.pop();
			while(!s2.empty())s2.pop();
			memset(a,0,sizeof a);
			for(int i=1;i<=n;i++)cin>>a[i+200];
			for(int i=1;i<=m;i++)cin>>b[i];
			x=201,y=200+n;
			dfs(a,n,x,y);
			if(w==0)cout<<"No\n";
		}else{
			y=0;
			for(int i=1;i<=n;i++)cin>>x,y^=x;
			cin>>x;
			if(x==y){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)cout<<"1 ";
				cout<<endl;
			}else cout<<"No\n";
		}
	}
	return 0;
}
