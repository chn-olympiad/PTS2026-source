#include <bits/stdc++.h>

using namespace std;

#define int long long
//#define ll long long 
#define pii pair<int,int>
#define fi first
#define se second
#define pb emplace_back
#define piii pair<int,pair<int,int>> 

const int N=110,M=2110,mod=998244353;

bool *BE;

int n,k,B,siz,c,t;

string s,ans;

int check(string c){
	int n=c.size(),B1=0,B2=0;
//	string p[300];
	for(int i=0;i<n;i++){
		string o="";
		for(int j=i;j<n;j++){
			o+=c[j];
//			p[++id]=o;
			if(o==s)B1=1;
			if(o<s)B2++;
		}
	}
	if(B1==1&&B2==k)return 1;
	return 0;
}

void dfs(int len,string c){
	if(check(c)){
		if(siz>len-1)
		siz=len-1,ans=c;
		return ;
	};
	if(len==16){
		return ;
	}
	dfs(len+1,c+'0');
	dfs(len+1,c+'1');
}

void solve1(){
	B=1;string o="";
	ans="";siz=1e9;
	dfs(1,o);
	if(siz==1e9){
		cout<<"Impossible\n";
	}
	else{
		cout<<ans<<"\n";
	}
}

int dp[M];

pii pr[M];

void solve2(){
	if(n*(n+1)/2-1>k){
		cout<<"Impossible\n";
	}
	else{
		string o="";
		for(int i=1;i<=n;i++)
		o+='0';
		int k1=k-n*(n+1)/2+1;
		while(k1>=(n-1)&&k1>=100){
			o+='0';
			k1=k1-(n-1);
		}
		memset(dp,0x1f,sizeof dp);
//		memste(pr,0,sizeof pr);
		for(int i=0;i<=200;i++)
		pr[i]={0,0};
		dp[0]=0;//放i个，补了j 
//		for(int i=0;i<=100;i++){
			for(int j=0;j<=100;j++){
				for(int k=0;k<=100;k++){
					if(dp[j]<=1e9){
						int val=min(n-1,k);
						val=val*(val+1)/2;
						if(k-n+1>0)
						val=val+(k-n+1)*(n-1);
						if(val+j<=100){
							if(dp[j+val]>dp[j]+k+1)
							dp[j+val]=dp[j]+k+1,pr[j+val]={j,k};
						}
					}
				}
			}
		int mn=1e9,kk=k1,num=0,nu=0;
		if(num+dp[k1]<mn)mn=num+dp[k1],kk=k1;
		while(k1>=(n-1)){
			num++;k1=k1-(n-1);
			if(num+dp[k1]<mn)
			mn=num+dp[k1],kk=k1,nu=num;
		}
		for(int i=1;i<=nu;i++)
		o+='0';
		int pp=kk;
		while(pp){
			o+='1';
			int u=pr[pp].fi,ci=pr[pp].se;
			for(int i=1;i<=ci;i++)
			o+='0';
			pp=u;
		}
		cout<<o<<"\n";
	}
}

//int dp1[N][N][M];
//
//pii pr[N][N][M];
//
//int get(int i,int j,int k){
//	return i+j*1000+k*1000000;
//}
//
//void solve3(){
//	if(n*(n+1)/2-1>k){
//		cout<<"Impossible\n";
//	}
//	else{
//		string o="";
//		dp[0][0][0]=1;//放i个，有j个0，个数k
//		for(int i=0;i<=100;i++){
//			for(int j=0;j<=100;j++){
//				for(int k1=0;k1<=2000;k1++){
//					if(dp[i-1][j][k1]){
//						//放0/1 都有 j 贡献 然后还有 min(n-1,i+1)贡献
//						if(k1+j+min(n-1,i+1)<=k){
//							dp[i][j][k1+j+min(n-1,i+1)]=1;
//							dp[i][j+1][k1+j+min(n-1,i+1)]=1;
//							pr[i][j][k1+j+min(n-1,i+1)]={get(i,j,k1,)}
//						} 
//					} 
//				}
//			}
//		int mn=1e9,kk=k1,num=0,nu=0;
//		if(num+dp[k1]<mn)mn=num+dp[k1],kk=k1;
//		while(k1>=(n-1)){
//			num++;k1=k1-(n-1);
//			if(num+dp[k1]<mn)
//			mn=num+dp[k1],kk=k1,nu=num;
//		}
//		for(int i=1;i<=nu;i++)
//		o+='0';
//		int pp=kk;
//		while(pp){
//			o+='1';
//			int u=pr[pp].fi,ci=pr[pp].se;
//			for(int i=1;i<=ci;i++)
//			o+='0';
//			pp=u;
//		}
//		cout<<o<<"\n";
//	}
//}

bool *ED;

signed main(){
//	cerr<<abs(&ED-&BE)/1024.0/1024.0;
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>k;
		cin>>s;
		if(c<=3){
			solve1();
			continue;
		}
		if(c>=4&&c<=6){
			solve2();
			continue;
		}
//		if(c>=7&&c<=9){
//			solve3();
//			continue;
//		}
	}
	return 0;
}
