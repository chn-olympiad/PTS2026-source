#include<bits/stdc++.h>
using namespace std;
long long c,t,n,k,dp[3010][6010],a[3010],used[3010];
char s[210],q[210],ans[210];
bool ok = 0;
inline void dfs(long long top,long long len){
	if(ok) return;
	if(top==len){
		bool ok2 = 0;
		long long sum = 0;
		string t = "";
		for(int i = 1;i<=top;i++){
			bool f = 1,f2 = 0;
			for(int j = i;j<=top;j++){
				if(f2) sum++;
				else{
					if(q[j]!=s[j-i+1]){
						f = 0;
						if(q[j]<s[j-i+1]) f2 = 1,sum++;
						else break;
					}
					else{
						if(j-i+1<n) sum++;
					} 
				}
				if(j-i+1==n) if(f) ok2 = 1;
			}
		}
		if(ok2&&sum==k){
			ok = 1;
			for(int i = 1;i<=len;i++) ans[i] = q[i];
		}
		return;
	}
	q[top+1] = '0';
	dfs(top+1,len);
	q[top+1] = '1';
	dfs(top+1,len);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%lld %lld",&c,&t);
	while(t--){
		scanf("%lld %lld",&n,&k);
		scanf("%s",s+1);
		ok = 0;
		for(int i = n;i<=15;i++){
			dfs(0,i);
			if(ok){
				for(int j = 1;j<=i;j++) cout<<ans[j];
				cout<<endl;
				break;
			}
		}
		if(ok) continue;
		if(c>=4&&c<=6){
			int top = 0;
			for(int i = 1;;i++){
				if(i>=n){
					if((2*i+2-n)*(n-1)/2>k) break;
					a[++top] = (2*i+2-n)*(n-1)/2;
				}
				else{
					if((i+1)*i/2>k) continue;
					a[++top] = (i+1)*i/2;
				}
			}
			for(int i = 0;i<=top;i++){
				used[i] = 0;
				for(int j = 0;j<=k;j++) dp[i][j] = 1e15;
			}
			dp[0][0] = 0;
			for(int i = 0;i<=top;i++){
				for(int j = 0;j<=k;j++){
					if(dp[i][j]==1e15) continue;
					dp[i+1][j] = min(dp[i+1][j],dp[i][j]);
					dp[i+1][j+a[i+1]] = min(dp[i+1][j+a[i+1]],dp[i][j]+i+2);
				}
			}	
		//	cout<<"aaaa "<<dp[top][k]<<endl;
			if(dp[top][k]<1e15){
				int p = top,k2 = k;
				while(p&&k2>0){
				//	cout<<p<<" "<<dp[p][k2]<<" "<<k2<<endl;
					if(k2>=a[p]&&dp[p-1][k2-a[p]]==dp[p][k2]-p-1) used[p] = 1,k2-=a[p],p--;
					else{
						if(dp[p-1][k2]==dp[p][k2]) p--;	
					}	
				}
				int len = 0,ok3 = 0;
				for(int i = top;i>=1;i--){
					if(used[i]){
						if(!ok3){
							if(i<n){
								cout<<"Impossible\n";
								break;
							}
						}
						ok3 = 1;
						for(int j = 1;j<=i;j++) ans[++len] = '0';
						ans[++len] = '1';
					}
				}
				if(len){
					for(int i = 1;i<len;i++) cout<<ans[i];
					cout<<endl;
				}
			}
			else{
				cout<<"Impossible\n";
			}	
		}else{
			cout<<"Impossible\n";
		}
	}
	return 0;
}
