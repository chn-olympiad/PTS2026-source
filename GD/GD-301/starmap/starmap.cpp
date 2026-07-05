#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
mt19937 rnd(chrono::system_clock().now().time_since_epoch().count());
int n,m,id,T,b[505][505],a[505],ans[505][505],an,an2;
void init(int c,int t){id=c,T=t;return;}
void report(int c);
void invert(vector<int>s);
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v)
{
	int pp=30000000/(p*max(k*k,n));
	while(pp--)
	{
		int now[505][505],now2[505];
		for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) b[i][j]=0;
		for(int i=0;i<m;i++){
			b[u[i]][v[i]]=b[v[i]][u[i]]=1;
		}
		int sum=m;
		now2[0]=sum;
		for(int i=1;i<=n;i++) a[i]=i;
		for(int j=1;j<=p;j++){//
			while(1)
			{
				shuffle(a+1,a+n+1,rnd);
				int gn[505],tot=0;
				for(int i=1;i<=k;i++){
					gn[++tot]=a[i];
				}
				int cnt=0;
				for(int i=1;i<=k;i++) for(int l=i+1;l<=k;l++) cnt+=b[gn[i]][gn[l]];
				if(cnt>(k*(k-1)/2)*4/5) continue;
				for(int i=1;i<=k;i++) for(int l=1;l<=k;l++) b[gn[i]][gn[l]]^=1;
				sum+=(k*(k-1)/2-cnt*2);
				now2[j]=sum;
				for(int i=1;i<=k;i++){
					now[j][i]=gn[i];
				}
				break;
			}
			if(sum==(n*(n-1)/2)) break;
		}
		int maxn=0,ji=0;
		for(int i=1;i<=p;i++){
			if(now2[i]>maxn) maxn=now2[i],ji=i;
		}
		if(maxn>an)
		{
			an=maxn,an2=ji;
			for(int i=1;i<=ji;i++){
				for(int j=1;j<=k;j++){
					ans[i][j]=now[i][j];
				}
			}
		}
		if(maxn==n*(n-1)/2) break;
	}
	report(an);
	for(int i=1;i<=an2;i++){
		vector<int>yan;
		for(int j=1;j<=k;j++){
			yan.emplace_back(ans[i][j]);
//			cout<<ans[i][j]<<" ";
		}
//		cout<<endl;
		invert(yan);
	}
	an=0,an2=0;
	for(int i=1;i<=500;i++) for(int j=1;j<=500;j++) ans[i][j]=0; 
}
//int main()
//{
//	int c,t;
//	cin>>c>>t;
//	init(c,t);
//	while(t--)
//	{
//		int n,m,k,p;
//		cin>>n>>m>>k>>p;
//		vector<int>u,v;
//		for(int i=1,x,y;i<=m;i++){
//			cin>>x>>y;
//			u.emplace_back(x),v.emplace_back(y);
//		}
//		starmap(n,m,k,p,u,v);
//	}
//	return 0;
//}
/*
0 2
4 2 2 20
1 2
2 3
6 1 3 20
1 2
*/

