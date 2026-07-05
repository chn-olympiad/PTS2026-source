#include<bits/stdc++.h>
using namespace std;
#define int long long
int n,m;
int C,T;
string s;
char c[1000005]; 

inline bool check(int tot){
	int cnt=0;
	int tag=0;
	for (int l=0;l<tot;l++){
		string cc="";
		for (int r=l;r<tot;r++){
			cc+=c[r];
			if (cc<s){
				cnt++;
			}
			if (cc==s){
				tag=1;
			}
		}
	}
	return tag && (cnt==m);
}

inline int dfs(int x){
	if (x>=n){
		if (check(x)){
			for(int i=0;i<x;i++){
				cout<<c[i];
			}
			cout<<"\n";
			return 1;
		}
	}
	if (x==15){
		return 0;
	}
	c[x]='0';
	if (dfs(x+1)){
		return 1; 
	}
	c[x]='1';
	if (dfs(x+1)){
		return 1;
	}
	return 0;
}

int ynt[100005];
int f[100005];
int dp[2005];
int fro[2005];
int to[2005];
inline void clear(){
	for (int i=1;i<=m;i++){
		to[i]=0;
		fro[i]=0;
	}
	return;
}
inline int get(int x){
	return lower_bound(f+1,f+2000,x)-f;
}
inline void solve0(){
	clear();
	if (ynt[n-1]>m){
		cout<<"Impossible\n";
		return;
	}
	
	for (int i=0;i<n;i++){
		f[i]=ynt[i];
		dp[i]=1e14;
	}
	f[1]=1;
	for (int i=n;i<=2000;i++){
		f[i]=ynt[i]-ynt[i-n+1];
		dp[i]=1e14;
	}
	dp[m]=0;
	for (int k=m;k>=0;k--){
		for (int i=0;k-f[i]>=0;i++){
			if (dp[k]+1+i<dp[k-f[i]]){
				dp[k-f[i]]=dp[k]+1+i;
				fro[k-f[i]]=k;
			}
		}
	}
	int p=0;
	while (p!=m){
		to[fro[p]]=p;
		p=fro[p];
	}
	p=m;
	while (p>0){
		for (int i=1;i<=dp[to[p]]-dp[p]-1;i++){
			cout<<0;
		}
		p=to[p];
		if(p) cout<<1;
	}
	cout<<"\n";
	return;
} 

inline void solve(){
	cin>>n>>m>>s;
	
	if (4<=C && C<=6){
		solve0();
		return;
	}
	if (!dfs(0)){
		cout<<"Impossible\n";
	}
	return;
}


signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	for (int i=1;i<=2000;i++){
		ynt[i]=(i+1)*i/2;
	}
	cin>>C>>T;
	while (T--){
		solve();
	}	
	
	
	
	return 0;
}
