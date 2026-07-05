
#include<bits/stdc++.h>
#include "starmap"
#define ll long long
#define endl '\n'
using namespace std;
const int maxn=3e3+10;
const int maxm=1e2+10;
int id[maxn][maxn],tot,a[maxn];
vector<int> e[maxn],pr[maxn];
int ans[maxn],mxx,cnt;
void init(int c,int t){
	return;
}
/*
inline void report(int x){
	cout<<"!"<<x<<endl;
}
inline void invert(vector<int> s){
	return;
}*/
inline void sol1(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
	double st=clock();srand(time(NULL));
	bitset<160> se,cur;
	for(int i=0;i<m;i++){
		int x=u[i],y=v[i];
		se[id[x][y]]=1;
	}
	for(int i=1;i<=n;i++) a[i]=i;
	cur=se;
	while(clock()-st<5.5e5){
		cur=se;
		int mx=m;
		for(int r=0;r<p;r++){
			random_shuffle(a+1,a+1+n);
			e[r].clear();
			for(int i=1;i<=k;i++){
				e[r].emplace_back(a[i]);
				for(int j=i+1;j<=k;j++)
					cur[id[a[i]][a[j]]]=!cur[id[a[i]][a[j]]];
			}
			ans[r]=cur.count();
			mx=max(mx,ans[r]);
		}
		if(mx>mxx){
			mxx=mx;
			if(mx==m) continue;
			cnt=0;
			for(int r=0;r<p;r++){
				pr[r]=e[r];cnt++;
				if(ans[r]==mx) break;
			}
		}
	}
}
inline void sol2(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
	double st=clock();srand(time(NULL));
	bitset<2499> se,cur;
	for(int i=0;i<m;i++){
		int x=u[i],y=v[i];
		se[id[x][y]]=1;
	}
	for(int i=1;i<=n;i++) a[i]=i;
	cur=se;
	while(clock()-st<5.5e5){
		cur=se;
		int mx=m;
		for(int r=0;r<p;r++){
			random_shuffle(a+1,a+1+n);
			e[r].clear();
			for(int i=1;i<=k;i++){
				e[r].emplace_back(a[i]);
				for(int j=i+1;j<=k;j++)
					cur[id[a[i]][a[j]]]=!cur[id[a[i]][a[j]]];
			}
			ans[r]=cur.count();
			mx=max(mx,ans[r]);
		}
		if(mx>mxx){
			mxx=mx;
			if(mx==m) continue;
			cnt=0;
			for(int r=0;r<p;r++){
				pr[r]=e[r];cnt++;
				if(ans[r]==mx) break;
			}
		}
	}
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
	tot=0;mxx=0;
	for(int i=1;i<=n;i++)
		for(int j=i+1;j<=n;j++)
			id[i][j]=id[j][i]=tot++;
	if(n<20) sol1(n,m,k,p,u,v);
	else sol2(n,m,k,p,u,v);
	report(mxx);
	for(int i=0;i<cnt;i++)
		invert(pr[i]);
	return;
}
