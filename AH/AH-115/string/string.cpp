#include<bits/stdc++.h>
#define rep(i,l,r) for(int i=(l);i<=(r);i++)
#define per(i,r,l) for(int i=(r);i>=(l);i--)
#define all(vc) vc.begin(),vc.end()
#define SZ(vc) (int)(vc.size())
#define pb push_back
#define ll long long
#define fi first
#define se second
using namespace std;
int c,T;
const int N=2005,M=1e6+5;
int n,k;
string s;
int a[M],tot;
int f[N][N][2];
int getv(){
	int res=0;
	rep(i,1,tot){
		rep(j,i,min(tot,i+n-1)){
			if(a[j]^(s[j-i+1]-'0')){
				if(a[j]<(s[j-i+1]-'0'))res+=tot-j+1;
				break;
			}
			if(j-i+1<n)++res;
		}
	}
	return res;
}
void simplecase(){
	rep(L,0,15-n)rep(l,0,L-n)rep(r,L-n-l,L-n-l)rep(x,0,(1<<l)-1)rep(y,0,(1<<r)-1){
		tot=0;
		rep(i,0,l-1)a[++tot]=(x>>i&1);
		rep(i,1,n)a[++tot]=s[i]-'0';
		rep(i,0,r-1)a[++tot]=(y>>i&1);
		if(getv()==k){
			rep(i,1,tot)cout<<a[i];
			cout<<'\n';
			return;
		}
	}
	cout<<"Impossible\n";
}
vector<int>res;
void work(int i,int j,int k){
	if(!i||!j)return;
	if(f[i][j][k]==f[i-1][j][k])work(i-1,j,k);
	else{
		res.pb(i);
		if(f[i][j][k]==f[i][j-a[i]][0]+i+1)work(i,j-a[i],0);
		else work(i,j-a[i],1);
	}
}
void all0case(){
	if(n==1){
		cout<<"Impossible\n";
		return;
	}
	int u=1;
	rep(i,1,k){
		int s=0;
		rep(j,1,n-1)s+=max(0,i-j+1);
		a[i]=s;
		if(a[i]<=k)u=i;
	}
	rep(i,0,u)rep(j,0,k)f[i][j][0]=f[i][j][1]=1e9;
	f[0][0][0]=0;
	rep(i,1,u)rep(j,0,k){
		f[i][j][0]=f[i-1][j][0];
		f[i][j][1]=f[i-1][j][1];
		if(j>=a[i]){
			f[i][j][i>=n]=min(f[i][j][i>=n],min(f[i][j-a[i]][0],f[i][j-a[i]][1])+i+1);
		}
	}
	if(f[u][k][1]==1000000000)cout<<"Impossible\n";
	else {
		res.clear(),work(u,k,1);
		rep(i,0,SZ(res)-2){
			rep(j,1,res[i])cout<<0;
			cout<<1;
		}
		rep(j,1,res[SZ(res)-1])cout<<0;
		cout<<'\n';
	}
}
void brutecase(){
	rep(L,0,19)rep(l,0,L-n)rep(r,L-n-l,L-n-l)rep(x,0,(1<<l)-1)rep(y,0,(1<<r)-1){
		tot=0;
		rep(i,0,l-1)a[++tot]=(x>>i&1);
		rep(i,1,n)a[++tot]=s[i]-'0';
		rep(i,0,r-1)a[++tot]=(y>>i&1);
		if(getv()==k){
			rep(i,1,tot)cout<<a[i];
			cout<<'\n';
			return;
		}
	}
	cout<<"Impossible\n";
}
void solve(){
	cin>>n>>k>>s; s=' '+s;
	if(c<=3) simplecase();
	else if(c<=6)all0case();
	else brutecase();
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	while(T--)solve();
	return 0;
}
