#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define ve vector
#define pb push_back
#define p_q priority_queue
#define fi first
#define se second
#define lowbit ((x)&(-(x)))
#define endl '\n'
using namespace std;
namespace cute_fzj_kuai_ruarua{
	int cid,T;
	int n,len,k;
	string s;
	int a[55];
	stack<int>st;
	int dp[2005][55],lst[2005][55],lstt[2005][55];
	string ans;
	bool deng(int l){
		for(int i=0;i<n;i++){
			if(s[i]-'0'!=a[l+i]) return 0;
		}
		return 1;
	}
	bool check1(){
		for(int i=1;i+n-1<=len;i++){
			if(deng(i)) return 1;
		}
		return 0;
	}
	bool check2(){
		int cnt=0;
		for(int l=1;l<=len;l++){
			string now="";
			for(int r=l;r<=len;r++){
				now=now+char(a[r]+'0');
				if(now<s) cnt++;
			}
		}	
		return cnt==k;
	}
	void dfs(int x){
		if(x==len+1){
			if(check1()&&check2()){
				string now="";
				for(int i=1;i<=len;i++) now=now+char(a[i]+48);
				ans=min(ans,now);
			}
			return ;
		}
		a[x]=0;
		dfs(x+1);
		a[x]=1;
		dfs(x+1);
	}
	void solve(){
		cin>>n>>k>>s;
		if(cid<=3){
			ans="1111111111111111111111111111111111111111111111111111";
			for(int i=n;i<=15;i++){
				len=i;
				dfs(1);
				if(ans!="1111111111111111111111111111111111111111111111111111"){
					cout<<ans<<endl;
					return ;
				}
			}
			if(ans=="1111111111111111111111111111111111111111111111111111"){
				cout<<"Impossible\n";
				return ;
			}else cout<<ans<<endl;
			return ;
		}
		if(cid<=6){
			int cnt=0;
			for(int l=1;l<=n;l++){
				for(int r=l;r<=n;r++){
					if(r-l+1!=n) cnt++;
				}
			}
			if(cnt>k){
				cout<<"Impossible\n";
				return ;
			}
			if(cnt==k){
				cout<<s<<endl;
				return ;
			}
			memset(dp,0x3f,sizeof dp);
			memset(lst,0,sizeof lst);
			memset(lstt,0,sizeof lstt);
			dp[cnt][n-1]=n;
			for(int i=cnt+1;i<=k;i++){
				if(dp[i-(n-1)][n-1]+1<dp[i][n-1]){
					dp[i][n-1]=dp[i-(n-1)][n-1]+1;
					lst[i][n-1]=i-(n-1);
					lstt[i][n-1]=n-1;
				}
				for(int j=1;j<n;j++){
					if(dp[i-j][j-1]+1<dp[i][j]){
						dp[i][j]=dp[i-j][j-1]+1;
						lst[i][j]=i-j;
						lstt[i][j]=j-1;
					}
				}
				for(int j=1;j<n;j++){
					if(i>=j*(j-1)/2+j){
						for(int k=1;k<n;k++){
							if(dp[i-j*(j-1)/2-j][k]+1+j<dp[i][j]){
								dp[i][j]=dp[i-j*(j-1)/2-j][k]+1+j;
								lst[i][j]=i-j*(j-1)/2-j;
								lstt[i][j]=k;
							}
						}
					}
				}
			}
			int now1=k;
			int now2=0;
			for(int i=1;i<n;i++){
				if(dp[k][i]<dp[k][now2]) now2=i;
			}
			while(now1!=cnt){
				if(dp[now1][now2]==dp[lst[now1][now2]][lstt[now1][now2]]+1){
					st.push(0);
				}else{
					int k=dp[now1][now2]-dp[lst[now1][now2]][lstt[now1][now2]];
					for(int i=1;i<k;i++){
						st.push(0);
					}
					st.push(1);
				}
				int _=lst[now1][now2];
				int __=lstt[now1][now2];
				now1=_;
				now2=__;
			}
			cout<<s;
			while(st.size()){
				cout<<st.top();
				st.pop();
			}
			cout<<endl;
			return ;
		}
		cout<<"Impossible\n";
	}
	void main(){
		cin>>cid>>T;
		while(T--) solve();
	}
}
using namespace cute_fzj_kuai_ruarua;
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cute_fzj_kuai_ruarua::main();
	return 0;
}
