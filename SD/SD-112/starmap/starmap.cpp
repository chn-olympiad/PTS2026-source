//#include"starmap.h"
//#include<iostream>
//#include<bitset>
//#include<cstring>
//#include<algorithm>
//#include<map>
//#define mod1 1000000007
//#define mod2 1000000009
//using namespace std;
//using ll=long long;
//using pll=pair<ll,ll>;
//const int N=19;
//bool ST;
//int ID,n,m,k,T;
//bitset<N>f[N];map<pll,int>mp;
//int st[1<<N],tot;
//void init(int c,int t){ID=c,T=t;}
//pll hsh(){
//	ll h1=0,h2=0;
//	for(int i=0;i<n;i++)
//		for(int j=0;j<n;j++)
//			h1=(h1*131+f[i][j]*5)%mod1,h2=(h2*1331+f[i][j]*7)%mod2;
//	return {h1,h2};
//}
//int ans;
//void dfs(int t){
//	if(t>min(T,500))return;
//	pll h=hsh();
//	if(mp.count(h)&&mp[h]<=t)return;
//	int res=0;
//	for(int i=0;i<n;i++)res+=f[i].count(); 
////	for(int i=0;i<n;i++){
////		for(int j=0;j<n;j++)
////			cout<<f[i][j]<<' ';
////		cout<<endl;
////	}
////	cout<<":"<<res<<endl<<"-=-=-=-="<<endl;
//	ans=max(ans,res);
//	mp[h]=t;
//	for(int k=1;k<=tot;k++){
//		int S=st[k];
//		for(int i=0;i<n;i++)if((S>>i)&1)
//			for(int j=0;j<n;j++)if((S>>j)&1)
//				if(i!=j)f[i][j]=f[i][j]^1;
//		dfs(t+1);
//		for(int i=0;i<n;i++)if((S>>i)&1)
//			for(int j=0;j<n;j++)if((S>>j)&1)
//				if(i!=j)f[i][j]=f[i][j]^1;
//	}
//}
//void starmap(int nN,int M,int K,int P,vector<int>U,vector<int>V){
//	n=nN,m=M,k=K,T=P;tot=0;mp.clear();ans=0;
//	for(int i=0;i<n;i++)f[i].reset();
//    for(int i=0;i<m;i++)f[U[i]-1][V[i]-1]=f[V[i]-1][U[i]-1]=1;
//    for(int S=0;S<1<<n;S++){
//    	if(__builtin_popcount(S)!=k)continue;
//    	st[++tot]=S;
//    	
//	}
//	dfs(1);
//	cout<<ans/2<<endl;
//}
//bool ED;
//int main(){
//	cerr<<(&ED-&ST)/1024.0/1024<<endl;
////	starmap(4,2,2,20,{1,2},{2,3});
//	starmap(8,1,4,500,{1},{2});
//	return 0;
//}

#include"starmap.h"
#include<iostream>
#include<bitset>
#include<cstring>
#include<algorithm>
#include<map>
#define mod1 1000000007
#define mod2 1000000009
using namespace std;
using ll=long long;
using pll=pair<ll,ll>;
const int N=9;
bool ST;
int ID,n,m,k,T;
bitset<N>f[N];map<pll,int>mp;
bool vis[1<<N];
int st[1<<N],tot;bitset<N>g[1<<N][N];
void init(int c,int t){ID=c,T=t;}
pll hsh(){
	ll h1=0,h2=0;
	for(int i=0;i<n;i++)
		for(int j=0;j<n;j++)
			h1=(h1*131+f[i][j]*5)%mod1,h2=(h2*1331+f[i][j]*7)%mod2;
	return {h1,h2};
}
int ans;
int s[N*N],len,a[N*N],top;
void dfs(int t){
	if(t>min(T,15))return;
	pll h=hsh();
	if(mp.count(h)&&mp[h]<=t)return;
	int res=0;
	for(int i=0;i<n;i++)res+=f[i].count();
	if(res>ans){
		ans=res,len=top;
		for(int i=1;i<=top;i++)s[i]=a[i];
	}
	if(ans-res>15)return;
	mp[h]=t;
	for(int i=1;i<=tot;i++){
		if(vis[i])continue;
		int S=st[i];a[++top]=S;vis[i]=1;
		for(int j=0;j<n;j++)if((S>>j)&1)
			f[j]^=g[i][j];
		dfs(t+1);top--;vis[i]=0;
		for(int j=0;j<n;j++)if((S>>j)&1)
			f[j]^=g[i][j];
	}
}
void starmap(int nN,int M,int K,int P,vector<int>U,vector<int>V){
	for(int i=0;i<n;i++)f[i].reset();
	for(int i=1;i<=tot;i++)for(int j=0;j<N;j++)g[i][j].reset();
	n=nN,m=M,k=K,T=P;tot=0;mp.clear();ans=0;len=0;
    for(int i=0;i<m;i++)f[U[i]-1][V[i]-1]=f[V[i]-1][U[i]-1]=1;
    for(int S=0;S<1<<n;S++){
    	if(__builtin_popcount(S)!=k)continue;
    	st[++tot]=S;
    	for(int i=0;i<n;i++)if((S>>i)&1)
    		for(int j=0;j<n;j++)if((S>>j)&1)
    			if(i!=j)g[tot][i][j]=1;
	}
	for(int i=1;i<=tot;i++)vis[i]=0;
	dfs(1);
//	cout<<ans/2<<'\n';
//	for(int i=1;i<=len;i++){
//		for(int j=0;j<n;j++)
//			if((s[i]>>j)&1)cout<<j+1<<' ';
//		cout<<'\n';
//	}
//	cout<<"-=-=-=-="<<endl;
	report(ans/2);
	for(int i=1;i<=len;i++){
		vector<int>v;v.clear();
		for(int j=0;j<n;j++)if((s[i]>>j)&1)v.push_back(j+1);
		invert(v);
	}
}
bool ED;
//int main(){
//	cerr<<(&ED-&ST)/1024.0/1024<<endl;
//	starmap(4,2,2,20,{1,2},{2,3});
//	starmap(6,1,3,20,{1},{2});
//	starmap(8,1,4,500,{1},{2});
//	return 0;
//}
