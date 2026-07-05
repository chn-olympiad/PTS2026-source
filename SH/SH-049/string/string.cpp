#include<bits/stdc++.h>
int C,T;
std::string s;
int n,k,lim;
bool flag=0;
std::string t="000000000000000";
bool check(std::string ss,std::string tt){
	int nn=ss.size()-1,mm=lim;
	for(int i=1;i+nn-1<=mm;i++){
		bool f=1;
		for(int k=1,o=i;k<=nn;k++,o++){
			if(ss[k]!=tt[o]){
				f=0;
				break;
			}
		}
		if(f) return 1;
	}
	//std::cout<<ss<<" "<<tt<<"\n";
	return 0;
}
bool cmp(int l,int r){
	if(r-l+1<n){
		for(int i=l,j=1;i<=r;i++,j++){
			if(t[i]<s[j]) return 1;
			if(t[i]>s[j]) return 0;
		}
		return 1;
	}
	else{
		for(int i=l,j=1;j<=n;i++,j++){
			if(t[i]<s[j]) return 1;
			if(t[i]>s[j]) return 0;
		}
		return 0;
	}
}
void find(int u){
	if(u>lim){
		
		if(flag) return;
		if(!check(s,t)) return;
		int ans=0;
		for(int i=1;i<=lim;i++){
			for(int j=i;j<=lim;j++){
				if(cmp(i,j)) {
					ans++;
					if(ans>k) return;
				}
			}
		}
		if(ans==k){
			flag=1;
			for(int i=1;i<=lim;i++){
				std::cout<<t[i];
			}
			std::cout<<"\n";
			return;
		}
		return;
	}
	t[u]='0'; find(u+1);
	t[u]='1'; find(u+1);
}
void solve_easy(){
	for(int len=n;len<=15;len++){
		lim=len;
		find(1);
		if(flag)return;
	}
	std::cout<<"Impossible\n";
}
bool dp[2003][2003][2];
int f(int len){
	if(len<n) return len*(len+1)/2;
	return (n-1)*(len-n+1)+(n-1)*n/2;
}
void solve0(){
	return;
	dp[0][0][0]=1;
	bool ff=0;
	for(int i=1;i<=2000;i++){
		if(ff) break;
		for(int k=0;k<=2000;k++){
			if(ff) break;
			dp[i][k][0]=dp[i][k][1]=0;
			dp[i][k][0]|=dp[i-1][k][0];
			dp[i][k][1]|=dp[i-1][k-1][1];
		}
	}
}
void solve(){
	
	std::cin>>n>>k;
	std::cin>>s; s=" "+s;
	flag=0;
	if(C<=3){
		solve_easy();
	}
	else if(C<=6){
		solve0();
	}
//	std::cout<<check("k00","k1001");
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	std::cin>>C>>T;
	while(T--) solve();
}
