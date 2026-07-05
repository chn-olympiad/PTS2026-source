#include<bits/stdc++.h>
using namespace std;
const int inf=1e9;
int c,T,n,k,ans,t[2005],b[205],l[205],dp[2005],ly,yl,lj[2005],vva[2005];
string s;
void check(int len){
	int sum=0,lp=0;
	for(int i=1;i<=len;i++){
		for(int j=i;j<=min(len,i+n-1);j++){
			if(b[j]==l[j-i+1]){
				if(j-i+1!=n)sum++;
				else lp=1;
				continue;
			}
			if(b[j]<l[j-i+1])sum+=len-j+1;
			break;
		}
	}
	if(sum==k&&lp==1){
		if(len<ans){
			ans=len;
			for(int i=1;i<=len;i++)t[i]=b[i];
		}
	}
	return;
}
void dfs(int x){
	check(x-1);
	if(x==16)return;
	b[x]=0;
	dfs(x+1);
	b[x]=1;
	dfs(x+1);
	b[x]=0;
	return;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n>>k>>s;
		if(c>=0&&c<=3){
			ans=inf;
			for(int i=1;i<=n;i++)b[i]=0,l[i]=s[i-1]-'0';
			dfs(1);
			if(ans!=inf){
				for(int i=1;i<=ans;i++)cout<<t[i];
				cout<<"\n";
			}else cout<<"Impossible\n";
		}else if(c>=4&&c<=6){
			if(n==1)cout<<"Impossible\n";
			else if(n*(n-1)>k)cout<<"Impossible\n";
			else{
				dp[0]=0;
				for(int i=1;i<=k;i++)dp[i]=inf,lj[i]=0,vva[i]=0;
				for(int i=1,lp=0;i<=k;i++){
					lp+=min(i,n-1);
					if(lp>k)break;
					for(int j=0;j<=k-lp+1;j++){
						if(dp[j+lp]>dp[j]+i+1){
							dp[j+lp]=dp[j]+i+1;
							lj[j+lp]=j;
							vva[j+lp]=i;
						}
					}
				}
				ans=inf;
				ly=0;
				for(int i=n,lp=n*(n-1)/2;i<=k;i++){
					lp+=n-1;
					if(lp>k)break;
					if(i+dp[k-lp]<ans)ans=i+dp[k-lp],ly=i,yl=k-lp;
				}
				for(int i=1;i<=ly;i++)cout<<"0";
				while(yl){
					cout<<"1";
					for(int i=1;i<=vva[yl];i++)cout<<"0";
					yl=lj[yl];
				}
				cout<<"\n";
			}
		}
	}
	return 0;
}
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100
*/
