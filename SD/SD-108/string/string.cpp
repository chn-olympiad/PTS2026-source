#include<bits/stdc++.h>
using namespace std;
const int N = 205;
const int K = 3e3+5;
string ch,s;
int k;
int dp[K],ptr[K],sol[K];
bool dfs(int now,int tp){
	if(now>tp){
		bool flag = false;
		int cnt = 0;
		for(int i=0;i<tp;i++){
			for(int j=i;j<tp;j++){
				auto sub = ch.substr(i,j-i+1);
				if(sub<s) cnt++;
				else if(sub==s) flag = true;
			}
		}
		return flag&&cnt==k;
	}
	ch.push_back('0');
	if(dfs(now+1,tp)) return true;
	ch.back() = '1';
	if(dfs(now+1,tp)) return true;
	ch.pop_back();
	return false;
}
//int cntsub(string s,string t){
//	int cnt = 0;
//	for(int i=0;i<t.size();i++){
//		for(int j=i;j<t.size();j++){
//			auto sub = t.substr(i,j-i+1);
//			if(sub<s) cnt++;
//		}
//	}
//	return cnt;
//}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin.tie(nullptr)->sync_with_stdio(false);
	int c,t;
	cin>>c>>t;
	while(t--){
		int n;
		cin>>n>>k;
		cin>>s;
		bool flag = true;
		for(auto& i : s){
			if(i!='0'){
				flag = false;
				break;
			}
		}
		int cnt = 0;
		for(int i=1;i<=n;i++){
			for(int j=i;j<=n;j++){
				if(s.substr(i-1,j-i+1)<s) cnt++;
			}
		}
		if(cnt>=k){
			if(cnt==k) cout<<s<<'\n';
			else cout<<"Impossible\n";
			continue;
		}
		if(flag){
			if(n==1) cout<<"Impossible\n";
			dp[1] = 2;
			ptr[1] = 0;
			for(int i=2;i<=k;i++){
				dp[i] = 1e9;
				for(int j=1;j*(j+1)/2<=i&&j<=n-1;j++){
					if(j+1+dp[i-j*(j+1)/2]<dp[i]){
						dp[i] = j+1+dp[i-j*(j+1)/2];
						ptr[i] = i-j*(j+1)/2;
						sol[i] = j;
					}
				}
			}
			cout<<s;
			int nk = k-cnt,mn = 0;
			for(int i=1;k-cnt-i*(n-1)>=0;i++){
				if(dp[nk]+mn>dp[k-cnt-i*(n-1)]+i){
					nk = k-cnt-i*(n-1);
					mn = i;
				}
			}
			for(int i=1;i<=mn;i++) cout<<'0';
			for(;nk!=0;nk=ptr[nk]){
				cout<<'1';
				for(int i=1;i<=sol[nk];i++) cout<<'0';
			}
			cout<<'\n';
			continue;
		}
		if(1<=c&&c<=3){
			flag = true;
			for(int i=n+1;i<=15;i++){
				ch = "";
				if(dfs(1,i)){
					cout<<ch<<'\n';
					flag = false;
					break;
				}
			}
			if(flag) cout<<"Impossible\n";
			continue;
		}
		flag = true;
		for(auto& i : s){
			if(i!='1'){
				flag = false;
				break;
			}
		}
		if(flag){
//			cout<<"ST\n";
			bool p = false;
			int mni = 1e8,mnj = 1e8,mnl = 1e8;
			for(int i=0;(n*2+i+1)*i/2<=k-cnt;i++){
				for(int j=0;(n*2+i*2-3+j)*j/2+(n*2+i+1)*i/2<=k-cnt;j++){
					int l = 0;
					while((n*2+i*2+l-1)*l/2+(n*2+i*2-3+j)*j/2+(n*2+i+1)*i/2<=k-cnt+1) l++;
					l--;
//					
//					
//					cout<<i<<' '<<j<<' '<<l<<' '<<(n*2+i*2+l)*l/2+(n*2+i*2-3+j)*j/2+(n*2+i+1)*i/2+cnt<<'\n';
//					string t;
//					for(int r=1;r<=i;r++) t.push_back('0');
//				t+=s;
//				for(int i=1;i<=j;i++) t.push_back('1');
//				for(int i=1;i<=l;i++) t.push_back('0');
//					cout<<cntsub(s,t)<<'\n';
//					
//					
					if((n*2+i*2+l-1)*l/2+(n*2+i*2-3+j)*j/2+(n*2+i+1)*i/2==k-cnt){
						if(mni+mnj+mnl>i+j+l){
							p=false,mni=i,mnj=j,mnl=l;
							flag = false;
						}
					}
					else if((n*2+i*2+l-1)*l/2+(n*2+i*2-3+j)*j/2+(n*2+i+1)*i/2==k-cnt+1&&l>n){
						if(mni+mnj+mnl>i+j+l){
							p=true,mni=i,mnj=j,mnl=l;
							flag = false;
						}
					}
				}
			}
			if(flag) cout<<"Impossible\n";
			else{
				for(int i=1;i<=mni;i++) cout<<'0';
				cout<<s;
				for(int i=1;i<=mnj;i++) cout<<'1';
				if(p) mnl-=n;
				for(int i=1;i<=mnl;i++) cout<<'0';
				if(p) cout<<s;
				cout<<'\n';
			}
			continue;
		}
//		flag = true;
//		bool vo = false;
//		int cntzo = 0;
//		for(int i=0;i<n;i++){
//			if(s[i]=='0') cntzo++;
//			if(s[i]=='1') vo = true;
//			if(s[i]=='0'&&vo){
//				flag = false;
//				break;
//			}
//		}
//		if(flag){
//			
//		}
		cout<<"Impossible\n";
	}
}
