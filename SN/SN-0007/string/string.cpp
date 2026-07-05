#include<bits/stdc++.h>
using namespace std;
const int N=2e3+10; 
int c,t,n,k;
string s;
char a[N];
bool check(string s,string t){
	for(int i=0;i<min(s.size(),t.size());i++){
		if(s[i]<t[i])return 0;
		if(t[i]<s[i])return 1;
	}
	return t.size()<s.size();
}
int fl;
void dfs(int x,int m){
	if(fl)return;
	if(x==m){
		int ret=0,fl2=0;
		for(int l=0;l<m;l++){
			string s1;
			for(int r=l;r<m;r++){
				s1+=a[r];
				if(s1==s)fl2=1;
				ret+=check(s,s1);
				if(ret>k)return;
			}
		}
		if(ret==k&&fl2){
			for(int j=0;j<m;j++)cout<<a[j];
			cout<<"\n";
			fl=1;
			return;
		}
		return;
	}
	a[x]='0';
	dfs(x+1,m);
	a[x]='1';
	dfs(x+1,m);
}
int g[N],f[N],pre[N];
void dfs2(int x){
	if(!x){
		return;
	}
	int p=pre[x];
	dfs2(x-g[p-1]);
	for(int i=1;i<p;i++)cout<<0;
	cout<<1;
}
void solve(){
	cin>>n>>k;
	cin>>s;
	if(c<=3){
		fl=0;
		for(int i=1;i<=15;i++)dfs(0,i);
		if(!fl){
			cout<<"Impossible\n";
		}
		return;
	}
	if(c<=6){
		memset(f,0x3f,sizeof(f));
		for(int i=1;i<=k;i++){
			if(i>=n-1)g[i]=n*(n-1)/2+(i-n+1)*(n-1);
			else g[i]=i*(i+1)/2;
		}
		f[0]=0;
		for(int i=k;i>=1;i--){
			for(int j=k;j>=max(g[i-1],n*(n-1)/2);j--){
				if(f[j]>f[j-g[i-1]]+i){
					f[j]=f[j-g[i-1]]+i;
					pre[j]=i;
				}
			}
		}
		if(f[k]>1e6)cout<<"Impossible\n";
		else{
			int p=pre[k];
			dfs2(k-g[p-1]);
			for(int i=1;i<p;i++)cout<<0;
			cout<<"\n";
		}
		return;
	}
//	if(c<=9){
//		for(int i=1;i<=N-10;i++){
//			if(i<n)g[i]=0;
//			else{
//				int w=n-i+1;
//				g[i]=w*(w+1)/2;
//			}
//		}
//		for(int i=k;i>=1;i--){
//			for(int j=k;j>=max(g[i-1],g[n]);j--){
//				if(f[j]>f[j-g[i-1]]+i){
//					f[j]=f[j-g[i-1]]+i;
//					pre[j]=i;
//				}
//			}
//		}
//		for(int len=n;len<=2*k;len++){
//			int sum=len*(len+1)/2;
//			int d=sum-k;
//			if(d>N-10){
//				cout<<"Impossible\n";
//				return;
//			}
//			if(f[d]<1e6){
//				
//			}
//		}
//	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>c>>t;
	while(t--)solve();
	return 0;
}
