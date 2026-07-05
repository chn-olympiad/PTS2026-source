#include<bits/stdc++.h>
using namespace std;
#define int long long
#define psb push_back
const int N=1e6+10,inf=1e15;
int C,T,n,k,c[N],f[N],dp[N];
string s,a[20][20];
bool chk(string t){
	int m=t.size();
	int f=0,cnt=0;
	for(int i=0;i<m;++i) for(int j=i;j<m;++j){
		a[i][j]=a[i][j-1]+t[j];
		f|=(a[i][j]==s),cnt+=(a[i][j]<s);
	}
	return (f&&cnt==k);
}
void cal(){
	for(int i=n;i<=15;++i) for(int j=0;j<1<<i;++j){
		string t;
		for(int k=0;k<i;++k) t=t+char('0'+(j>>k&1));
		if(chk(t)) return cout<<t<<'\n',void();
	}
	cout<<"Impossible\n";
}
void cal2(){
	if(n==1){
		if(k) return cout<<"Impossible\n",void();
		return cout<<"0\n",void();
	}
	int m=n-1;
	for(int i=1;i<n;++i) c[i]=i*(i+1)/2;
	for(int i=n;c[i-1]<=k;++i) c[i]=c[i-1]+n-1,m=i;
	for(int i=1;i<=k;++i){
		dp[i]=inf;
		for(int j=1;j<m&&c[j]<=i;++j)
			if(dp[i-c[j]]+j+1<dp[i]) dp[i]=dp[i-c[j]]+j+1,f[i]=j;
	}
	int mn=inf,p;
	for(int i=n;i<m;++i)
		if(i+dp[k-c[i]]<mn) mn=i+dp[k-c[i]],p=i;
	if(mn>1e9) return cout<<"Impossible\n",void();
	for(int i=1;i<=p;++i) cout<<0;
	k-=c[p];
	while(k){
		cout<<1;
		for(int i=1;i<=f[k];++i) cout<<0;
		k-=c[f[k]];
	}
	cout<<'\n';
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0); cin.tie(0),cout.tie(0);
	cin>>C>>T;
	if(C<=3){
		while(T--) cin>>n>>k>>s,cal();
	}
	else{
		while(T--) cin>>n>>k>>s,cal2();
	}
	return 0;
}
