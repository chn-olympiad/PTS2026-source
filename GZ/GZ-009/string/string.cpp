//GZ-009  贵阳市第一中学 甘梓辰 
#include<bits/stdc++.h>
#define int long long
using namespace std;
int n,k,c,t;
char s[10005];
void solve1(){
	char s0[20];
	for(int len=n;len<=15;len++){
		for(int i=0;i<(1<<len);i++){
			for(int j=0;j<len;j++){
				s0[j+1]=((i>>j)&1)+'0';
			}
			int flag=1;
			for(int l=1;l+n-1<=len;l++){
				int flg=1;
				for(int p=0;p<n;p++){
					if(s0[l+p]!=s[p+1]){
						flg=0;
						break;
					}
				}
				if(flg){
					flag=0;
					break;
				}
			}
			if(flag){
				continue;
			}
			int cnt=0;
			for(int l=1;l<=len;l++){
				for(int r=l;r<=len;r++){
					int flag=1;
					for(int p=1;p<=r-l+1;p++){
						if(s[p]>s0[l+p-1]){
							break;
						}else if(s[p]<s0[l+p-1]){
							flag=0;
							break;
						}
						if(p>=n){
							flag=0;
							break;
						}
					}
					cnt+=flag;
				}
			}
			if(cnt==k){
				for(int i=1;i<=len;i++){
					cout<<s0[i];
				}cout<<endl;
				return ;
			}
		}
	}
	cout<<"Impossible"<<endl;
	return ;
}
int dp[3005];
int lstid[3005],lstv[3005];
void solve2(){
	k-=(n+2)*(n-1)/2;
	if(k<0){
		cout<<"Impossible"<<endl;
		return ;
	}
	memset(dp,0x3f,sizeof dp);
	dp[0]=0;
	for(int i=1;i<n;i++){
		int x=i*(i+1)/2;
		for(int j=0;j+x<=k;j++){
			if(dp[j]+i+1<dp[j+x]){
				dp[j+x]=dp[j]+i+1;
				lstid[j+x]=j;
				lstv[j+x]=i;
			}
		} 
	}
	int mn=1e9,cnt=0;
	for(int i=0;i*(n-1)<=k;i++){
		if(mn>i+dp[k-i*(n-1)]){
			mn=i+dp[k-i*(n-1)];
			cnt=i;
		}
	}
	if(mn==1e9){
		cout<<"Impossible"<<endl;
		return ;
	}
	vector<int> ans;
	ans.push_back(cnt+n);
	int p=k-cnt*(n-1);
	while(p){
		ans.push_back(lstv[p]);
		p=lstid[p];
	}
	for(int i=0;i<ans[0];i++){
		cout<<0;
	}
	for(int i=1;i<ans.size();i++){
		cout<<1;
		for(int j=0;j<ans[i];j++){
			cout<<0;
		}
	}
	cout<<endl;
}
void solve3(){
	memset(dp,0,sizeof dp);
	dp[0]=1;
	if(n==1){
		for(int i=1;i<=k;i++){
			for(int j=k;j>i;j--){
				if(!dp[j]&&dp[j-i]){
					lstid[j]=i;
					dp[j]=1;
				}
			}
			if(i*(i+1)/2==k){
				continue;
			}
			if(dp[k]){
				for(int j=1;j<=i;j++){
					s[j]='0';
				}
				int p=k;
				while(p){
					s[lstid[p]]='1';
					p-=lstid[p];
				}
				for(int j=1;j<=i;j++){
					cout<<s[j];
				}cout<<endl;
				return ;
			}
		}
	}
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
//	c=4;
	while(t--){
		cin>>n>>k>>(s+1);
		if(c<=3){
			solve1();
		}else if(c<=6){
			solve2();
		}else{
			solve3();
		} 
	}
	return 0;
}

