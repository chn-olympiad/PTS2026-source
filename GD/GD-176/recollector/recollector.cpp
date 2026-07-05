//#include<bits/stdc++.h>
//#define ll long long
//using namespace std;
//int c,t,n,x,y,i;
//double s[5005],l[5005],f[5005],p[5005][5005],dp[5005][5005];
//vector<int>v[5005];
//ll ksm(ll a,ll b){
//	ll r=1;
//	while(b){
//		if(b&1)r=r*a%998244353; 
//		a=a*a%998244353;
//		b>>=1;
//	}
//	return r;
//}
//void dfs(int x,int y){
//	s[x]=l[x]=1;
//	f[x]=0;
//	double c=0,g=0;
//	int i,k;
//	for(auto i:v[x]){
//		if(i==y)continue;
//		dfs(i,x);
//		c+=l[i];
//		s[x]+=s[i];
//		g+=f[i];
//	}
//	for(auto i:v[x])if(i!=y)l[x]+=l[i]*l[i]/c;
//	if(v[x].size()==1&&v[x][0]==y){
//		dp[x][1]=1;
//		p[x][1]=1;
//		return;
//	}
//	for(i=1;i<=s[x];i++){
//		double q=1;
//		p[x][i]=0;
//		for(auto j:v[x]){
//			if(j==y)continue;
//			double rp=0;
//			for(k=1;k<i;k++)rp+=p[j][k];
//			p[x][i]*=rp;
//		}
//		for(auto j:v[x]){
//			if(j==y)continue;
//			int rp=0;
//			for(k=1;k<i;k++)rp+=p[j][k];
//			if(rp==0)break;
//			p[x][i]+=q/rp*p[j][i-1];
//			dp[x][i]+=(g-f[j]+dp[j][i-1]*p[j][i-1]+s[x]-s[j])*(i-1)/(c-l[j]+i-1);
//		}
//		f[x]+=dp[x][i]*p[x][i];
//	}
//}
//int main(){
//	cin.tie(0)->sync_with_stdio(0);
//	cin>>c>>t;
//	while(t--){
//		cin>>n;
//		for(i=1;i<=n;i++)v[i].clear();
//		for(i=n;--i;){
//			cin>>x>>y;
//			v[x].push_back(y);
//			v[y].push_back(x);
//		}
//		dfs(1,0);
//		cout<<f[1]<<'\n';
//	}
//}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
/*
dp[x][f][g]=
dp[x][f][g]=dp[x][f][g-g']+sum(dp[i][f-1][g']-s[i]*(f-1)/g*g)
*/
#include<bits/stdc++.h>
#define ll long long
using namespace std;
int c,t,n,x,y,i,s[5005],l[5005],f[5005];
vector<int>v[5005];
ll ksm(ll a,ll b){
	ll r=1;
	while(b){
		if(b&1)r=r*a%998244353; 
		a=a*a%998244353;
		b>>=1;
	}
	return r;
}
void dfs(int x,int y){
	s[x]=l[x]=1;
	int c=0;
	for(auto i:v[x]){
		if(i==y)continue;
		dfs(i,x);
		s[x]+=s[i];
		c+=l[i];
	}
	f[x]=s[x];
	for(auto i:v[x]){
		if(i==y)continue;
		l[x]+=l[i]*l[i]%998244353*ksm(c,998244351)%998244353;
		f[x]+=(f[i]-s[i]*l[i]%998244353*ksm(c,998244351))%998244353;
	}
	l[x]%=998244353;
	f[x]=(f[x]%998244353+998244353)%998244353;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	cin>>c>>t;
	while(t--){
		cin>>n;
		for(i=1;i<=n;i++)v[i].clear();
		for(i=n;--i;){
			cin>>x>>y;
			v[x].push_back(y);
			v[y].push_back(x);
		}
		dfs(1,0);
		cout<<f[1]<<'\n';
	}
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
/*
dp[x][f][g]=
dp[x][f][g]=dp[x][f][g-g']+sum(dp[i][f-1][g']-s[i]*(f-1)/g*g)
*/
