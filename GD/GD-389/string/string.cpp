#include<bits/stdc++.h>
#define int long long
using namespace std;
int n,k,dp[4000005],pr[4000005],f[2005];
bool g[155][155][2005];
string s,ans;
void dfs(int l,string t){
	if (l>=ans.size() || l>15){
		return ;
	}
	int ct=0,fl=0;
	for (int i=0;i<t.size();i++){
		string nw="";
		for (int j=i;j<t.size();j++){
			nw+=t[j];
			if (nw<s){
				ct++;
			}
			if (nw==s){
				fl=1;
			}
		}
	}
	if (ct==k && fl){
		if (l<ans.size()){
			ans=t;	
		}
		return ;
	}
	dfs(l+1,t+"0");
	dfs(l+1,t+"1");
}
void add(int x){
	if (!x){
		return ;
	}
	ans+="1";
	for (int i=0;i<pr[x];i++){
		ans+="0";
	}
	add(x-pr[x]*(pr[x]+1)/2);
}
int ck(string t){
	int ct=0;
	for (int i=0;i<t.size();i++){
		string k;
		for (int j=i;j<t.size();j++){
			k+=t[j];
			if (k<s){
				ct++;	
			}
		}
	}
	return ct==k;
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int id,_;
	cin>>id>>_;
	if (id<=3){
		while (_--){
			cin>>n>>k>>s;
			ans="91919191919191919191919191";
			dfs(0,"");
			if (ans.size()>15){
				cout<<"Impossible"<<endl;
			}else{
				cout<<ans<<endl;
			}
		}
	}else if (id<=6){
		while (_--){
			cin>>n>>k>>s;
			ans=s;
			int ct=n,sm=s.size()*(s.size()+1)/2-1,mi=91919191,p=0;
			if (sm>k || n==1){
				cout<<"Impossible"<<endl;
				continue;
			}
			memset(dp,0x3f,sizeof(dp));
			dp[0]=0;
			for (int i=1;i<=k;i++){
				for (int j=1;j*(j+1)/2<=i && j<n;j++){
					if (dp[i-j*(j+1)/2]+j+1<dp[i]){
						dp[i]=dp[i-j*(j+1)/2]+j+1;
						pr[i]=j;
					}
				}
			}
			for (int i=0;i*(n-1)<=k-sm;i++){
				if (i+dp[k-sm-i*(n-1)]<mi){
					p=i,mi=i+dp[k-sm-i*(n-1)];
				}
			}
			for (int i=0;i<p;i++){
				ans+="0";
			}
//			cout<<k-sm-p*(n-1)<<endl;
			add(k-sm-p*(n-1));
			cout<<ans<<endl;
		}
	}else{
		while (_--){
			cin>>n>>k>>s;
			int ct=n,sm=s.size()*(s.size()+1)/2-1,mi=91919191,ss=0;
			ans=s;
			if (sm>k){
				cout<<"Impossible"<<endl;
				continue;
			}
//			cout<<ck("000000000000000000000000000000000000000000000001111111100000000")<<" "<<ans<<endl;
			string fa="919191919191919191919191991919191919191919191919191919191919191919191991919191919191919191919191919919191919191919191919191991919191919191919191919191919191919191919191991919191919191919191919191919";
			for (int i=0;i<=60;i++){
				string nw;
				for (int j=0;j<=i;j++){
					nw=nw+"0";
				}
				nw+=ans;
				if (nw.size()>fa.size()){
					continue;
				}
				if (ck(nw)){
					if (nw.size()<fa.size()){
						fa=nw;
					}
				}
//				cout<<nw<<endl;
				for (int j=1;j<=11;j++){
					if (nw.size()+j>=fa.size()){
						break;
					}
					for (int k=0;k<(1<<j);k++){
						string pj;
						for (int m=0;m<j;m++){
							pj+=((k & (1<<m))?"1":"0");
						}
						if (nw.size()+pj.size()>=fa.size()){
							break;
						}
//						cout<<pj<<endl;
						if (ck(nw+pj)){
							fa=nw+pj;
						}
					}
				}
			}
			if (fa.size()>150){
				cout<<"Impossible"<<endl;
			}else{
				cout<<fa<<endl;
			}
		}
	}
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
