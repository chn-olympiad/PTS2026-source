#include<bits/stdc++.h>
using namespace std;
using ll = long long;
const ll N=209,M=3005;
ll c,T,n,k;
string s,f[N],g[M],d;
bool ifans;
void dfs(ll i,ll len){
	if(ifans)return;
	if(i>=len){
		for(ll o=0;o+n<=len;++o){
			ifans=1;
			for(ll j=0;j<n;++j){
				if(d[o+j]!=s[j]){
					ifans=0;
					break;
				}
			}
			if(ifans)break;
		}
		if(ifans){
			string ss="";
			ll cnt=0;
			for(ll l=0;l<len;++l){
				ss="";
				for(ll r=l;r<len;++r){
					if(d[r]=='1')ss+="1";
					else ss+="0";
					if(ss<s)cnt++;
				}
			}
			if(cnt!=k)ifans=0;
		}
		return;
	}
	d[i]='0';
	dfs(i+1,len);
	if(ifans)return;
	d[i]='1';
	dfs(i+1,len);
}
void solveA(){
	ifans=0;
	d="11111111111111111111";
	ll len=n;
	for(ll i=n;i<=15;++i){
		len=i;
		dfs(0,i);
		if(ifans)break;
	}
	if(ifans){
		for(ll i=0;i<len;++i)cout<<d[i];
		cout<<"\n";
	}
	else{
		cout<<"Impossible\n";
	}
}
void solveB(){
	k-=(n*(n+1)/2-1);
	if(k<0){
		cout<<"Impossible\n";
		return;
	}
	if(k==0){
		cout<<s<<"\n";
		return;
	}
	f[1]="10";
	for(ll i=2;i<n;++i)f[i]=f[i-1]+"0";
	g[0]="";
	g[1]=f[1];
	for(ll i=2;i<=k;++i){
		g[i]=g[i-1]+f[1];
		for(ll j=2,num;j<n;++j){
			num=j*(j+1)/2;
			if(i>=num){
				if(g[i-num].size()+f[j].size()<g[i].size()){
					g[i]=g[i-num]+f[j];
				}
			}
			else{
				break;
			}
		}
	}
	string ans=s+g[k],ss=s;
	while(k>=n-1){
		k-=n-1;
		ss+="0";
		if(ss.size()+g[k].size()<ans.size()){
			ans=ss+g[k];
		}
	}
	cout<<ans<<"\n";
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n>>k;
		cin>>s;
		if(1<=c&&c<=3)solveA();
		else if(4<=c&&c<=6)solveB();
		else solveA();
	}
	return 0;
}
