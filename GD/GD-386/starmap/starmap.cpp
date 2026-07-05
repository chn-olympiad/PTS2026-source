#include<iostream>
#include<vector>
#include<bitset>
#include "starmap.h"
#define vb vector<bitset<M> >
using namespace std;
const int M=205,N=80005;
void report(int c);
vb solve1(int n,int k);
vb solve2(int n,int k);
vb solve3(int n,int k);
vb solveou(int n,int k);
vb solveji(int n,int k);
vb solve1(int n,int k){
	if(n-k==2){
		vb ans;
		bitset<M> b;
		for(int i=0;i<n;i++)b[i]=1;
		if(k%4==2){
			b[2]=b[3]=0;
			ans.push_back(b);
			b[2]=b[3]=1;
		}
		b[1]=0;
		for(int i=3;i<n;i++){
			b[i]=0;
			ans.push_back(b);
			b[i]=1;b[i-1]=0;
			ans.push_back(b);
			b[i-1]=1;
		}
		return ans;
	}
	vb ans=solve1(n-1,k);
	bitset<M> b=ans.back();
	b[n-2]=0;b[n-1]=1;
	ans.push_back(b);
	return ans;
}
vb solve2(int n,int k){
	if(n-k==2){
		vb ans;
		bitset<M> b;
		for(int i=0;i<n;i++)b[i]=1;
		b[0]=0;
		for(int i=3;i<n;i++){
			b[i]=0;
			ans.push_back(b);
			b[i]=1,b[i-1]=0;
			ans.push_back(b);
			b[i-1]=1;
		}
		b[1]=0;
		if(k%4==2)ans.push_back(b);
		return ans;
	}
	vb ans=solve2(n-1,k);
	bitset<M> b=ans.back();
	b[n-2]=0,b[n-1]=1;
	ans.push_back(b);
	return ans;
}
vb solve3(int n,int k){
	vb ans=solveji(n-1,k-1);
	for(int i=0;i<(int)ans.size();i++){
		ans[i]<<=1;ans[i][0]=1;
	}
	return ans;
}
vb solveou(int n,int k){
	vb ans,ans1;
	ans1=solve1(n,k);
	for(int i=0;i<(int)ans1.size();i++)ans.push_back(ans1[i]);
	ans1=solve2(n,k);
	for(int i=0;i<(int)ans1.size();i++)ans.push_back(ans1[i]);
	ans1=solve3(n,k);
	for(int i=0;i<(int)ans1.size();i++)ans.push_back(ans1[i]);
	return ans;
}
vb solveji(int n,int k){
	if(k==1){
		vb ans;ans.clear();
		return ans;
	}
	vb ans=solveou(n-1,k-1);
	for(int i=0;i<(int)ans.size();i++){
		ans[i]<<=1;
		ans[i][0]=1;
	}
	return ans;
}
vb solve(int n,int k){
	if(k%2==0)return solveou(n,k);
	return solveji(n,k);
}
bitset<N> f[N];
bitset<N> w[N];
bitset<M> P[N];
void calc(int n,int k){
	vb ans=solve(n,k);
	int now=n*(n-1)/2;
	for(int i=ans.size()-1;i>=0;i--){
		now--;
		bitset<M> c=ans[i];
		bitset<N> k;
		for(int j=0;j<n;j++)k[j]=c[j];
		bitset<N> d;
		int sum=0;
		for(int j=0;j<n;j++){
			if(ans[i][j]){
				d|=(k<<sum);
				c>>=1;
			}
			sum+=(n-j);
		}
		P[now]=ans[i];
		w[now][now]=1;
		for(int j=n*(n-1)/2-1;j>now;j--){
			if(d[j])d^=f[j],w[now]^=w[j];
		}
		f[now]=d;
	}
}
void init(int c,int t){
	return;
}
int id[M][M],st[N],top;
bitset<N> g;
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	bitset<N> b;
	for(int i=0,o=0;i<n;i++){
		for(int j=i+1;j<n;j++){
			id[i][j]=o;
			o++;
		}
	}
	for(int i=0;i<m;i++){
		int U=u[i],V=v[i];
		if(U>V)swap(U,V);
		U--,V--;
		b[id[U][V]]=1;
	}
	calc(n,k);
	g.reset();
	for(int i=n*(n-1)/2-1;i>=0;i--){
		if(!b[i])b^=f[i],g^=w[i];
	}
	int ans=0;
	for(int i=0;i<n*(n-1)/2;i++)ans+=b[i];
	report(ans);
	for(int i=0;i<n*(n-1)/2;i++){
		if(g[i]){
			vector<int> cev;
			for(int j=0;j<n;j++){
				if(P[i][j])cev.push_back(j);
			}
			invert(cev);
		}
	}
}
