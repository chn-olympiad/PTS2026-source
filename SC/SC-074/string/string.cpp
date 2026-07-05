#include<bits/stdc++.h>
using namespace std;
//#define int long long
#define pi pair<int,int>
#define ull unsigned long long
const int N=210;
const int M=3010;
const int inf=1e9;
int c;
int ans=inf;
string s;
string ANS;
int kkk;
void chk(string v){
	int n=v.size();
	int cnt=0;
	for(int i=1;i<=n;i++){
		string tmp="";
		for(int j=i;j<=n;j++){
			tmp+=v[j-1];
			if(tmp<s)cnt++;
		}
	}
	if(cnt==kkk){
		if(n<=ans)ANS=v,ans=n;
	}
}
void dfs(int pl,string S,bool rv){
	chk(S);
	if(pl>=16)return;
//	else{
		string S1,S2;
		if(!rv){
			S1='0'+S;
			dfs(pl+1,S1,0);
			S2='1'+S;
			dfs(pl+1,S2,0);
			dfs(pl,S,1);
		}
		else {
			S1=S+'0';
			dfs(pl+1,S1,1);
			S2=S+'1';
			dfs(pl+1,S2,1);
		}
//	}
}
int ID(){
	if(c>=1&&c<=3)return 1;
	else if(c>=4&&c<=6)return 2;
	else if(c>=7&&c<=9)return 3;
	else if(c>=10&&c<=12)return 4;
	else return -1;
}
int dp[M],pre[M];
void work(){
	int n,k;
	cin>>n>>k>>s;
	kkk=k;
	if(ID()==1){
		if(s.size()==1){//TO Slow!!
			if(s=="0"){
				if(k==0)cout<<"0\n";
				else if(k>=1)cout<<"Impossible\n";
				return;
			}
			else if(s=="1"&&k<=8){
				if(k==0)cout<<"1\n";
				else if(k==1)cout<<"10\n";
				else if(k==2)cout<<"01\n";
				else if(k==3)cout<<"100\n";
				else if(k==4)cout<<"010\n";
				else if(k==5)cout<<"001\n";
				else if(k==6)cout<<"1000\n";
				else if(k==7)cout<<"0011\n";
				else if(k==8)cout<<"0010\n";
				return;
			}
		}
		ans=inf;
		dfs(s.size(),s,0);
		if(ans==inf){cout<<"Impossible\n";return;}
		cout<<ANS<<"\n";
		return;
	}
	else if(ID()==2){
		k-=((n-1)*n/2);
		if(k==0&&n==1){
			cout<<"0\n";return;
		}
		if(k<=0){
			cout<<"Impossible\n";return;
		}
		memset(dp,0x3f,sizeof dp);
		memset(pre,-1,sizeof pre);
		dp[0]=0;
		for(int i=1;i<=k;i++){
			for(int j=1;j<=n-1;j++){
				int c,t;
				if(j==n-1)c=1,t=(n-1);
				else c=j+1,t=j*(j+1)/2;
				if(i>=t){
					if(dp[i-t]+c<=dp[i])dp[i]=dp[i-t]+c,pre[i]=j;
				}
			}
		}
		if(dp[k]>11451419){
			cout<<"Impossible\n";return;
		}
		int now=k,cnt=0;
		string ans="";
		while(now){
			if(pre[now]==-1){
				cout<<"Impossible\n";return;
			}
			if(pre[now]==n-1)cnt++;
			else {
				ans.push_back('1');
				for(int i=1;i<=pre[now];i++)ans.push_back('0');
				k-=pre[now]*(pre[now]+1)/2;
			}
			now-=pre[now];
		}
		for(int i=1;i<=n-1+k/(n-1);i++)cout<<"0";
		cout<<ans<<"\n";
		return;
	}
	else if(ID()==3){
		k-=((n-1)*n/2);
		if(k==0&&n==1){
			cout<<"0\n";return;
		}
		if(k<=0){
			cout<<"Impossible\n";return;
		}
		memset(dp,0x3f,sizeof dp);
		memset(pre,-1,sizeof pre);
		dp[0]=0;
		for(int i=1;i<=k;i++){
			for(int j=1;j<=n-1;j++){
				int c,t;
				if(j==n-1)c=1,t=(n-1);
				else c=j+1,t=j*(j+1)/2;
				if(i>=t){
					if(dp[i-t]+c<=dp[i])dp[i]=dp[i-t]+c,pre[i]=j;
				}
			}
		}
		if(dp[k]>11451419){
			cout<<"Impossible\n";return;
		}
		int now=k,cnt=0;
		string ans="";
		while(now){
			if(pre[now]==-1){
				cout<<"Impossible\n";return;
			}
			if(pre[now]==n-1)cnt++;
			else {
				ans.push_back('1');
				for(int i=1;i<=pre[now];i++)ans.push_back('0');
				k-=pre[now]*(pre[now]+1)/2;
			}
			now-=pre[now];
		}
		for(int i=1;i<=n-1+k/(n-1);i++)cout<<"0";
		cout<<ans<<"\n";
		return;
	}
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int t;
	cin>>c>>t;
	while(t--)work();
	return 0;
}