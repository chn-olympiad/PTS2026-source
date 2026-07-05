#include<bits/stdc++.h>
using namespace std;
long long c,t,n,k,a[100050],flag,b[100050],ans[100050],minn1;
char s[100050];
void dfs(int cen1){
	if(cen1>16) return;
	if(cen1>n){
		int cen=cen1-1;
		int flag2=0;
		for(int i=1;i<=cen-n+1;i++){
			flag2=1;
			for(int j=i;j<=i+n-1;j++){
				if(a[j-i+1]!=b[j]){
					flag2=0; break;
				}
			}
			if(flag2==1) break;
		}
		if(flag2==1) {
			int cnt1=0;
			for(int i=1;i<=cen;i++){
				flag2=0;
				for(int j=i;j<=cen;j++){
					int cs=i+n-1; flag2=0;
					for(int s=i;s<=min(j,cs);s++){
						if(b[s]<a[s-i+1]){
							flag2=1; cnt1++; break;
						} 
						if(b[s]>a[s-i+1]){
							flag2=1; break;
						}
					}
					if(!flag2){
						if(j-i+1<n) cnt1++;
					}
				}
			}
			if(cnt1==k){
				if(cen<minn1){
				minn1=cen; for(int i=1;i<=cen;i++) ans[i]=b[i];
				}
			}
		}
	}
	b[cen1]=0; dfs(cen1+1);
	b[cen1]=1; dfs(cen1+1);
}
void solve1(){
	minn1=998244353; flag=0; dfs(1);
	if(minn1==998244353) cout<<"impossible"<<endl;
	else{
		for(int i=1;i<=minn1;i++) cout<<ans[i];
		cout<<endl;
	}
}
void solve2(){
	int flag=0;
	for(int len=n;len<=k;len++){
		long long ans=0;
		for(int i=len;i>=len+2-n;i--) ans+=i;
		if(ans==k){
			flag=1; for(int i=1;i<=len;i++) cout<<0;
			cout<<endl;  return;
		}
	}
	if(!flag) cout<<"impossible"<<endl;
	return;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){ 
		cin>>n>>k; int cnt0=0; int cnt1=0; 
		for(int i=1;i<=n;i++) cin>>s[i];
		for(int i=1;i<=n;i++) a[i]=s[i]-'0';
		for(int i=1;i<=n;i++) if(a[i]==0) cnt0++;
		for(int i=1;i<=n;i++) if(a[i]==1) cnt1++;
		if (cnt0==n) solve2();
		else if(n<=15) solve1();
	}
	return 0;
}
