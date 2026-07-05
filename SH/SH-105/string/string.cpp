#include<bits/stdc++.h>
using namespace std;
int o,t,n,k,f,cnt,q,w,a[60],b[60],dp[2010][2];
char s[3010],ans[3010];
bool c(int m,int y,int z){
	if(m<n||y<q||z<w)
		return false;
	f=0,cnt=0;
	for(int i=0;i<m;++i){
		for(int j=0;j<n&&i+j<m;++j){
			if(s[j]<ans[i+j]){
				break;
			}
			else if(s[j]>ans[i+j]){
				cnt+=m-i-j;
				if(cnt>k)
					return false;
				break;
			}
			else{
				if(j!=n-1){
					cnt++;
				}
				else{
					f=1;
					break;
				}
			}
		}
	}
	if(cnt==k&&f==1){
		for(int i=0;i<m;++i)
			cout<<ans[i];
		cout<<"\n";
		return true;
	}
	return false;
}
bool dfs(int x,int y,int z){
	if(c(x,y,z))
		return true;
	if(x==15)
		return false;
	ans[x]='0';
	if(dfs(x+1,y+1,z))
		return true;
	ans[x]='1';
	if(dfs(x+1,y,z+1))
		return true;
	return false;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>o>>t;
	while(t--){
		cin>>n>>k;
		cin>>s;
		if(n<=1){
			q=0;
			w=0;
			for(int i=0;i<n;++i)
				if(s[i]=='1')
					w++;
				else
					q++;
			if(!dfs(0,0,0))
				cout<<"Impossible"<<"\n";
		}
		else{
			a[0]=0;
			b[0]=0;
			for(int i=1;i<=n;++i){
				a[i]=a[i-1]+i;
				b[i]=0;
			}
			q=a[n]-1;
			a[0]=n-1;
			if(q>k||(q<k&&n==1)){
				cout<<"Impossible"<<"\n";
				continue;
			}
			k-=q;
			cout<<s;
			dp[0][0]=0;
			for(int j=1;j<=k;++j)
				dp[j][0]=dp[j][1]=1e9;
			for(int i=0;i<=n;++i)
				for(int j=a[i];j<=k;++j){
					if(dp[j][0]>dp[j-a[i]][0]+i+1){
						dp[j][0]=dp[j-a[i]][0]+i+1;
						dp[j][1]=i;
					}
				}
			w=k;
			while(w!=0){
				b[dp[w][1]]++;
				w-=a[dp[w][1]];
			}
			for(int i=0;i<b[0];++i)
				cout<<0;
			for(int i=n;i>=1;--i){
				for(int j=1;j<=b[i];++j){
					cout<<1;
					for(int l=1;l<=i;++l)
						cout<<0;
				}
			}
			cout<<"\n";
		}
	}
	return 0;
}
