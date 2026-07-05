#include<bits/stdc++.h>
#define int long long
using namespace std;
const int maxn=2e3;
int n,k;string S;
int test_id,test;
int A[maxn+5],B[maxn+5];
string get(int*A,int lef,int rig){
	string S="";
	for(int i=lef;i<=rig;i++)S+=(char)(A[i]+'0');
	return S;
}
int calc(int n,int len){
	if(n<len)return n*(n+1)/2;
	int res=(len-1)*len/2;
	return res+(n-len+1)*(len-1);
}
int dp[maxn+5],from[maxn+5],vis[maxn+5];
void solve(){
	cin>>n>>k>>S;
	for(int i=1;i<=n;i++)A[i]=(S[i-1]=='0');
	if(test_id<=3){//该回来
		for(int len=n;len<=15;len++){
			for(int Sta=0;Sta<(1<<len);Sta++){
				for(int i=1;i<=len;i++)B[i]=((Sta>>i-1)&1);
				int cnt=0,P=0;
				for(int l=1;l<=len;l++)for(int r=l;r<=len;r++){
					string T=get(B,l,r);
					if(T<S)cnt++;
					if(!P)P=(S==T);
				}
				if(P&&cnt==k){
					for(int i=1;i<=len;i++)cout<<B[i];
					cout<<"\n";
					return;
				}
			}
		}
		cout<<"Impossible\n";
	}else if(test_id<=6){
		if(calc(n,n)>k)cout<<"Impossible\n";
		else if(calc(n,n)==k)cout<<S<<"\n";
		else{
			memset(dp,0x3f,sizeof dp);
			memset(vis,0,sizeof vis);
#define pii pair<int,int>
			priority_queue <pii,vector<pii>,greater<pii>> Q;
			for(int i=n;calc(i,n)<=k;i++)dp[calc(i,n)]=0,from[calc(i,n)]=i,Q.push({dp[calc(i,n)],calc(i,n)});
			while(!Q.empty()){
				auto[dist,now]=Q.top();Q.pop();
				if(vis[now])continue;
				vis[now]=1;
				for(int i=1;now+calc(i,n)<=k;i++){
					int to=now+calc(i,n);
					if(dp[to]<=dp[now]+i+1)continue;
					dp[to]=dp[now]+i+1;from[to]=i;
					Q.push({dp[to],to});
				}
			}
			int P=0;
			for(int now=k;now;now-=calc(from[now],n)){
				if(P)cout<<"1";
				P=1;
				for(int i=1;i<=from[now];i++)cout<<"0";
			}
			cout<<"\n";
		}
	}
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>test_id>>test;
	while(test--)solve();
	return 0;
}
//Hero Theme
//