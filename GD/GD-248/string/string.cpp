#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
string ans,s;
int k;
int check(string a){
	int n=a.size();
	a=" "+a;
	int cnt=0;
	for(int l=1;l<=n;l++){
		for(int r=l;r<=n;r++){
//			cout<<a.substr(l,r-l+1)<<" "<<s<<'\n';
			if(a.substr(l,r-l+1)<s)cnt++;
		}
	}
	return cnt;
}
bool dfs(string now,int x){
//	cout<<now<<" "<<check(now)<<'\n';
	if(check(now)==k){
		ans=now;
		return 1;
	}
	if(check(now)>k)return 0;
	if(x==0)return 0;
	if(dfs(now+'0',x-1))return 1;
	if(dfs(now+'1',x-1))return 1;
	if(dfs('0'+now,x-1))return 1;
	if(dfs('1'+now,x-1))return 1;
	return 0;
}
int f[3010],dp[3010];
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	int C,t,n;
	cin>>C;
	cin>>t;
	while(t--){
		cin>>n>>k;
		cin>>s;
		s=s;
		if(s=="0"){
			cout<<"Impossible\n";
			continue;
		}
		if(C<=3){
			int fl=0;
			for(int l=0;l<=15-n;l++){
				if(dfs(s,l)){
					fl=1,cout<<ans<<'\n';
					break;
				}
			} 
			
			if(!fl) cout<<"Impossible\n";
		}
		else if(C<=6){
			f[0]=0;
			for(int i=1;i<=3000;i++){
				f[i]=f[i-1]+(i<n?i:n-1);
			}
//			cout<<f[n]<<" "<<k<<'\n';
			if(f[n]>k){
				cout<<"Impossible\n";
				continue;
			}
			dp[0]=1;
			for(int i=1;i<=k;i++){
				dp[i]=1e9;
				for(int j=1;j<=3000&&i-f[j]>=0;j++){
					dp[i]=min(dp[i],dp[i-f[j]]+j+1);
				}
			}
//			cout<<6;
			int now=k;
			vector<int> v;
			while(now){
				for(int i=1;i<=3000;i++){
					if(now-f[i]>=0&&dp[now]==dp[now-f[i]]+i+1){
						v.push_back(i);
						now-=f[i];
					}
				}
//				cout<<now<<'\n';
			}
			for(int i=0;i<v.size()-1;i++){
				for(int j=0;j<v[i];j++)cout<<'0';
				cout<<'1';
			}
			for(int j=0;j<v[v.size()-1];j++)cout<<'0';
			cout<<'\n';
			
		}
		else if(C<=9){
			f[0]=0;
			for(int i=1;i<=3000;i++){
				f[i]=f[i-1]+(i<n?i:n-1);
			}
			if(f[n]>k){
				cout<<"Impossible\n";
				continue;
			} 
			int l=1e9,r=1e9,z=0;
			for(int p=n;p<=3000&&l==1e9&&r==1e9;p++){
				for(int i=0;i<=3000;i++){
					for(int j=0;j<=3000&&i*j+i*p+j*(n-1)+i*(i+1)/2+j*(j+1)/2+f[p]<=k;j++){
//						if(i==47&&j==8)cout<<p+1<<" "<<i<<" "<<j<<" "<<i*j+i*(p+1)+j*(n-1)+i*(i+1)/2+j*(j+1)/2+f[p+1]<<'\n';
						if(i*j+i*p+j*(n-1)+i*(i+1)/2+j*(j+1)/2+f[p]==k){
	//						cout<<i<<" "<<j<<'\n';
							if(i+j+p<l+r+z){
								l=i,r=j;z=p;
								break;
							}
						}
					}
				}
			}
//			cout<<l<<" "<<r<<" "<<z<<'\n';
			if(l==1e9&&r==1e9)cout<<"Impossible\n";
			else{
				for(int i=1;i<=l;i++)cout<<'0';
				for(int i=1;i<=z;i++)cout<<'1';
				for(int i=1;i<=r;i++)cout<<'0'; 
				cout<<'\n';
			}
		}
		else{
			cout<<"Impossible\n";
		}
	}
	return 0;
}
/*
6 1
3 9
000

fc D:\GD-248\string\string.out D:\GD-248\string\string2.ans
*/
