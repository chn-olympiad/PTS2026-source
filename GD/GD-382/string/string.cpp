# include<bits/stdc++.h>
using namespace std;
int son[305][2],fail[305],T,n,k,AT,ipt[305],O0,O1,ans[305],min_len,out[305],c;//≈®Àı∞ÊACAM 
string a;
char zf;
void dfs(int x){
	int cnt=0,bz=0;
	for(int i = 1;i<x;i++){
		for(int j = i;j<x;j++){
			if(ans[j]>ipt[j-i+1])break;
			if(ans[j]<ipt[j-i+1]){cnt+=x-j;break;}
			if(j-i+1==n){bz=1;break;}
			cnt++; 
		}
	}
	if(cnt==k&&bz&&x<min_len){
		min_len=x;
		for(int i = 1;i<x;i++)out[i]=ans[i];
	}
	if(x==17)return;
	ans[x]=0,dfs(x+1),ans[x]=1,dfs(x+1);
}
int val[2005],dp[2005],pre[2005];
void ot(int x){
	if(!x)return;
	ot(x-val[pre[x]]);
	for(int i=1;i<=pre[x];i++)cout<<0;
	if(x<k)cout<<1;
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n>>k,AT=fail[1]=0,O0=O1=1,min_len=0x7fffffff;
		for(int i=1;i<=n;i++)cin>>zf,ipt[i]=zf-'0',O0&=ipt[0]==0,O1&=ipt[i]==1;
		if(O0){
			if(n==1||n*(n+1)/2-1>k){cout<<"Impossible\n";continue;}
			memset(dp,127/3,sizeof(dp)),memset(pre,0,sizeof(pre));
			for(int i = 1;i<=k&&val[i-1]<=k;i++)val[i]=val[i-1]+min(n-1,i);
			for(int i = n;i<=k&&val[i]<=k;i++)if(dp[val[i]]>i)dp[val[i]]=i,pre[val[i]]=i;
			for(int i = 1;i<=k;i++)if(val[i]&&val[i]<=k){
				for(int j=val[i];j<=k;j++)if(dp[j]>dp[j-val[i]]+i+1)dp[j]=dp[j-val[i]]+i+1,pre[j]=i;
			}
			ot(k);
			cout<<"\n";
			continue;
		}
		dfs(1);
		if(min_len==0x7fffffff){cout<<"Impossible\n";continue;}
		for(int i = 1;i<min_len;i++)cout<<out[i];
		cout<<"\n";
	}
}
