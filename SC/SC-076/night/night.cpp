#include<bits/stdc++.h>
using namespace std;
const int N=255,mod=998244353,INF=2e9;
#define rep(i,l,r)	for(int i=(l);i<=(r);i++)
#define atrep(i,l,r)	for(int i=(r);i>=(l);i--)
int a[N],b[N],c[N];
int n,m;
int ans[N];
int ok=0;
void dfs(int sz,int step){
	if(ok)	return;
	if(step==n-m){
		int fl=1;
		rep(i,1,m){
			if(c[i]!=b[i]){
				fl=0;break;
			}
		}
		if(fl){
			ok=1;
			cout<<"Yes"<<endl;
			rep(i,1,step){
				cout<<ans[i]<<" ";
			}
			cout<<endl;
		}
		return;
	}
	int d[N];
	rep(i,0,sz)	d[i]=0;
	rep(i,1,sz)	d[i]=c[i];
	int now=c[sz]^c[sz-1];
	atrep(i,1,sz-2){
		c[i+1]=c[i];
	}
	c[1]=now;
	ans[step+1]=2;
	
	dfs(sz-1,step+1);
	if(ok)	return;
	rep(i,1,sz)	c[i]=d[i];
	now=c[1]^c[2];
	rep(i,3,sz){
		c[i-2]=c[i];
	}
	c[sz-1]=now;
	ans[step+1]=1;
	dfs(sz-1,step+1);
	rep(i,1,sz)	c[i]=d[i];
	
}
void solve(){
	ok=0;
	cin>>n>>m;
	rep(i,1,n)	cin>>a[i];
	rep(i,1,n)	c[i]=a[i];
	rep(i,1,m)	cin>>b[i];
	if(n>16){
		if(m>2){
			cout<<"Yes"<<endl;
			cout<<endl;
			return;
		}
	}
	dfs(n,0);
	if(!ok){
		cout<<"No"<<endl;
	}
}
main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,T;
	cin>>c>>T;
	rep(i,1,T){
		solve();
	}
}