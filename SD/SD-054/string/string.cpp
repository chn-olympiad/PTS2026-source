#include<bits/stdc++.h>
using namespace std;
const int N=10006;
int cas,T;
int n,k;
int s[N];
int t[N],l;
int a[N],b[N],la,lb,ans[N],tag;
bool check(){
	for(int i=1;i<=min(la,lb);i++){
		if(a[i]>b[i])return false;
		if(a[i]<b[i])return true;
	}
	if(la<lb)return true;
	else return false;
}
void dfs(int now){
	if(now==l+1){
		bool f=0;
		for(int i=1;i<=l-n+1;i++){
			bool ff=1;
			for(int j=i;j<=l;j++){
				if(t[j]!=s[j-i+1]){
					ff=0;
					break;
				}
			}
			f|=ff;
		}
		if(!f)return;
		int cnt=0;
		for(int i=1;i<=l;i++){
			la=0;
			for(int j=i;j<=l;j++){
				a[++la]=t[j];
				if(check())cnt++;
			}
		}
		if(cnt==k){
			for(int i=1;i<=l;i++)ans[i]=t[i];
			tag=1;
			return;
		}
		return;
	}
	t[now]=1;
	dfs(now+1);
	t[now]=0;
	dfs(now+1);
}
#define ll long long
ll sum[N];
int dp[N],pre[N];
void solve2(){
	memset(sum,0,sizeof sum);
	for(int i=1;i<=10000;i++){
		for(int j=max(1,i-n+2);j<=i;j++)sum[i]+=j;
	}
	if(sum[n]>k){
		cout<<"Impossible\n";
		return;
	}
	memset(dp,0x3f,sizeof dp);
	memset(pre,0,sizeof pre);
	dp[0]=0;
	for(int i=1;i<=2000;i++){
		for(int j=1;j<=k;j++){
			if(sum[i]<=j){
				if(dp[j]>dp[j-sum[i]]+(i+1)){
					pre[j]=i;
					dp[j]=dp[j-sum[i]]+(i+1);
				}
			}
		}
	}
	string ans="";
	while(k){
		int r=pre[k];
		for(int j=1;j<=r;j++){
			ans+='0';
		}
		k=k-sum[r];
		if(k==0)break;
		ans+='1';
	} 
	cout<<ans<<'\n';
}
void solve(){
	cin>>n>>k;
	char ch;
	for(int i=1;i<=n;i++){
		cin>>ch;
		s[i]=ch-'0';
		b[i]=s[i];
	} 
	if(4<=cas&&cas<=6){
		solve2();
		return;
	}
	lb=n;
	for(int i=n;i<=15;i++){
		l=i;
		dfs(1);
		if(tag){
			for(int j=1;j<=i;j++)cout<<ans[j];
			cout<<'\n';
			return;
		}
	}
	cout<<"Impossible\n";
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>cas>>T;
	while(T--){
		tag=0;
		solve();
	}
	return 0;
}
/*
参加省选的人有三类。
第一类是本身就很强，NOIP还打得很好的选手，他们不用担心，几乎可以直接进队。
第二类是本身很强，但NOIP没发挥好。他们希望在省选逆风翻盘。
第三类是像我一样，本身没什么实力，也不期望进队，纯粹过来玩的选手。
祝愿第一类选手直接进队，第二类逆风翻盘，第三类玩的开心。
*/ 
