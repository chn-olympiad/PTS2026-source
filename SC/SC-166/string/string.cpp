#include<bits/stdc++.h> 
#define int long long
using namespace std;
int c,t,n,k,flag_all1,flag_all0;
int w[1000002],p[1000002],tot,dp[2005][2],plc[2005][2],rec[2005][2],mxdep;
bool pos[2005][2],arr[2002],flc;
string s;
inline bool check(){ // 满足两个条件即可。
	bool fax=0;
	int fish=0; 
	for(int i=1; i<=mxdep-n+1; i++){
		bool now=1;
		for(int j=1; j<=n; j++){
			if(s[j]-'0'!=arr[i+j-1]){
				now=0;
				break;
			}
		}
		fax|=now;
		if(fax) break;
	}
	if(!fax) return false;
	for(int i=1; i<=mxdep; i++){ // 枚举长度 
		for(int j=1; j+i-1<=mxdep; j++){ // 枚举起点 
			int S=1; // 默认认为字符串相等 
			for(int dd=1; dd<=min(i,n); dd++){ // 枚举下标 
				if(s[dd]-'0'>arr[j+dd-1]){
					S=2;
					break;
				}else if(s[dd]-'0'<arr[j+dd-1]){
					S=3;
					break;
				}
			}
			if(S==1 and i<n) fish++;
			if(S==2) fish++;
			if(fish>k) return false;
		}
	}
	if(fish!=k) return false;
	return true;
}
inline void iddfs(int step){
	if(flc) return;
	if(step==mxdep+1){
		if(check()){
			flc=1;
			for(int i=1; i<step; i++) cout<<arr[i];
			cout<<"\n";
		}
		return; 
	}
	arr[step]=0;
	iddfs(step+1);
	arr[step]=1;
	iddfs(step+1);
	return;
}
inline void solve(){
	cin>>n>>k>>s;
	s="F"+s;
	flag_all1=flag_all0=1; 
	for(int i=1; i<=n; i++){
		if(s[i]=='0') flag_all1=0;
		else if(s[i]=='1') flag_all0=0;
	}
	if(flag_all0){
		if(n*(n+1)/2>k) cout<<"Impossible\n";
		else{
			tot=0;
			for(int i=n; ; i++){
				w[i]=(2*i-n+2)*(n-1)/2;
				if(w[i]>k) break;
				p[i]=i+1;
				tot=i;
			} 
			for(int i=1; i<n; i++){
				w[i]=i*(i+1)/2;
				p[i]=i+1;
			}
			for(int i=0; i<=k; i++) dp[i][0]=dp[i][1]=2e17;
			dp[0][0]=0;
			for(int i=1; i<=k; i++){
				for(int j=1; j<=tot; j++){
					if(w[j]>i) continue;
					if(j<n){
						if(dp[i][0]>dp[i-w[j]][0]+p[j]){
							dp[i][0]=dp[i-w[j]][0]+p[j];
							plc[i][0]=w[j];
							rec[i][0]=p[j];
							pos[i][0]=0;
						}
						if(dp[i][1]>dp[i-w[j]][1]+p[j]){
							dp[i][1]=dp[i-w[j]][1]+p[j];
							plc[i][1]=w[j];
							rec[i][1]=p[j];
							pos[i][1]=1;
						}
					}else{
						if(dp[i][1]>dp[i-w[j]][0]+p[j]){
							dp[i][1]=dp[i-w[j]][0]+p[j];
							plc[i][1]=w[j];
							rec[i][1]=p[j];
							pos[i][1]=0;
						}
						if(dp[i][1]>dp[i-w[j]][1]+p[j]){
							dp[i][1]=dp[i-w[j]][1]+p[j];
							plc[i][1]=w[j];
							rec[i][1]=p[j];
							pos[i][1]=1;
						}
					}
				}
			}
			int posa=k, posb=1;
			if(dp[k][1]==2e17) cout<<"Impossible\n";
			else{
				while(posa>0){
					while(--rec[posa][posb]) cout<<"0";
					int tt=plc[posa][posb];
					posb=pos[posa][posb];
					posa-=tt;
					if(posa>0) cout<<"1";
				} 
			}
			cout<<"\n"; 
		}
		return;
	}else{
		flc=0;
		for(mxdep=n; mxdep<=15; mxdep++) iddfs(1);
		if(!flc) cout<<"Impossible\n";
		return;
	}
	return;
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	cin>>c>>t;
	while(t--) solve();
	return 0;
}

/*
0 1
1 1
1
*/