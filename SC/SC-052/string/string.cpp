#include<bits/stdc++.h>
#define ll long long
using namespace std;
string s;
ll n,k;
bool chk1(string x){
	for(ll i=0;(ll)(i+s.size())-1<x.size();i++){
		bool br=0;
		for(ll j=0;j<s.size();j++){
			if(s[j]!=x[i+j]){
				br=1;
				break;
			}
		}
		if(!br) return 1;
	}
	return 0;
}
bool chk2(string x){
	ll cnt=0;
	for(ll i=0;i<x.size();i++){
		for(ll j=i;j<x.size();j++){
			bool br=0;
			for(ll k=0;k<min(j-i+1,(ll)(s.size()));k++){
				if(x[i+k]<s[k]){
					br=1;
					cnt++;
					break;
				}
				if(x[i+k]>s[k]){
					br=1;
					break;
				}
			}
			if(!br){
				if(j-i+1<s.size()){
					cnt++;
				}
			}
		}
	}
	return (cnt==k);
}
string pt;
string ans;
ll mdp=1000000;
void sub1dfs(ll dep){
	if(pt.size()&&chk1(pt)&&chk2(pt)){
		if(dep<mdp){
			mdp=dep;
			ans=pt;
		}
		return;
	}
	if(dep==15){
		return;
	}
	pt=pt+'1';
	sub1dfs(dep+1);
	pt[dep]='0';
	sub1dfs(dep+1);
	pt.erase(dep,1);
}
ll t,c;
void sub1(){
	cin>>n>>k>>s;
	mdp=100000000;
	pt="";
	sub1dfs(0);
	if(mdp>100){
		cout<<"Impossible\n";
	}
	else{
		cout<<ans<<"\n";
	}
}
ll dp[2005];
ll fbk[2005];
ll val[2005];
void sub2(){//s只有1个0你要特判掉 
	memset(dp,0x3f,sizeof(dp));
	memset(fbk,0,sizeof(fbk));
	memset(val,0,sizeof(val));
	cin>>n>>k>>s;
	if(s=="0"){
		cout<<"Impossible\n";
		return;
	}
	for(ll i=1;i<=k;i++){
		for(ll j=1;j<=min(n-1,i);j++){
			val[i]+=i-j+1;
		}
		if(i>=n&&val[i]<=k){
			dp[val[i]]=i+1;
			fbk[val[i]]=i;
		}
	}
	for(ll i=1;i<=k;i++){
		for(ll j=0;j+val[i]<=k;j++){
			if(dp[j+val[i]]>dp[j]+(i+1)){
				dp[j+val[i]]=dp[j]+(i+1);
				fbk[j+val[i]]=i;
			}
		}
	}
	if(dp[k]>=1000000){
		cout<<"Impossible\n";
		return; 
	}
	string out="";
	ll tm=k;
	while(tm){
		if(tm!=k){
			out+='1';
		}
		for(ll j=0;j<fbk[tm];j++){
			out+='0';
		}
		tm-=val[fbk[tm]];
	}
	cout<<out<<"\n";
}
int main(){
//	ios::sync_with_stdio(0);
//	cin.tie(0);
//	cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	if(c<=3){
		while(t--) sub1();
	}
	else{
		while(t--) sub2();
	}
	return 0;
}