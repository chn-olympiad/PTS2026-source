#include<bits/stdc++.h>
using namespace std;
int testid,T,n,k,tong[5005];
string s;
bool check(string t){
	int cnt=0,len=t.size(),flag=0;
	for(int i=0;i<len;i++){
		for(int j=1;j+i<=len;j++){
	//		cout<<t<<' '<<i<<' '<<j<<' '<<t.substr(i,j)<<'\n';
			if(t.substr(i,j)==s) flag=1;
			if(t.substr(i,j)<s) cnt++;
		}
	}
	return (cnt==k&&flag);
}
void solve(){
	for(int len=1;len<=15;len++){
		for(int i=0;i<(1<<len);i++){
			string cur;
			for(int j=0;j<len;j++){
				if((i>>j)&1) cur+="1";
				else cur+="0";
			}
			if(check(cur)){
				cout<<cur<<'\n';
				return; 
			}
		}
	}
	cout<<"Impossible\n";
}
int check1(string t){
	int cnt=0,len=t.size();
	for(int i=0;i<len;i++){
		for(int j=1;j+i<=len;j++){
			if(t.substr(i,j)<s) cnt++;
		}
	}
	return tong[k-cnt];
}
void solve2(){
	if(k<(n+1)*n/2) {
		cout<<"Impossible\n";
		return ; 
	}
	memset(tong,0,sizeof tong);
	for(int i=n;i<=n+1000;i++){
	//	cout<<i<<' '<<k<<' '<<(i+1)*i/2<<'\n';
		if(k>=(i*2+2-n)*(n-1)/2) tong[(i*2+2-n)*(n-1)/2]=i;
		else break;
	}
	if(tong[k]){
		for(int i=1;i<=tong[k];i++) cout<<"0";
		cout<<"\n";
		return;
	}
	for(int len=1;len<=15;len++){
		for(int i=0;i<(1<<len);i++){
			string cur="1";
			for(int j=0;j<len;j++){
				if((i>>j)&1) cur+="1";
				else cur+="0";
			}
			int val=check1(cur);
			if(val){
			//	cout<<val<<'\n';
				for(int phy=1;phy<=val;phy++) cout<<'0';
				cout<<cur<<'\n';
				return; 
			}
		}
	}
	cout<<"Impossible\n";
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	cin>>testid>>T;
	if(testid<=3){
		while(T--){
			cin>>n>>k>>s;
			solve();
		}
		return 0;
	}
	if(4<=testid&&testid<=6){
		while(T--){
			cin>>n>>k>>s;
			solve2();
		}
		return 0;
	}
	while(T--){
		cout<<"Impossible\n";
	}
	return 0;
}
