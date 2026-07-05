#include<bits/stdc++.h>
using namespace std;
const int N=250;
int C,T;
int n,k;
string s;
int num[20];
bool dfs(int x,int d){
	if(x>d){
		vector<int> vec;
		int cnt=0;
		int has=0;
		for(int l=1;l<=d;l++){
			for(int r=l;r<=d;r++){
				int flag=0;
				for(int k=l;k<=r;k++){
					if(num[k]>s[k-l+1]-'0'){
						flag=-1;
						break;
					}
					else if(num[k]<s[k-l+1]-'0'){
						flag=1;
						break;
					}
				}
				if(flag==1) cnt++;
				else if(flag==0 && r-l+1<n) cnt++;
				else if(flag==0 && r-l+1==n) has=1;
			}
		}
//		cout<<cnt<<endl;
		if(cnt==k && has==1){
			for(int i=1;i<=d;i++) cout<<num[i];
			cout<<'\n';
			return true;
		}
		return false;
	}
	num[x]=0;
	if(dfs(x+1,d)) return true;
	num[x]=1;
	return dfs(x+1,d);
}
inline void baoli1(){
	for(int i=n;i<=15;i++){
		if(dfs(1,i)) return;
	}
	cout<<"Impossible\n";
}
inline void baoli2(){
	if(k<=n*(n+1)/2){
		cout<<"Impossible\n";
		return;
	}
	for(int i=1;i<=n;i++) cout<<"0";
	int rk=n*(n+1)/2;
	for(int i=1;;i++){
		if(rk+(n-1)>k+1) break;
		cout<<"0";
		rk+=n-1;
	}
	while(rk<k+1){
		cout<<"1";
		for(int i=1;i<n;i++){
			if(rk+i*(i+1)/2>k+1){
				rk+=i*(i-1)/2;
				break;
			}
			cout<<"0";
		}
		for(int i=1;;i++){
			if(rk+(n-1)>k+1) break;
			cout<<"0";
			rk+=n-1;
		}
	}
	cout<<'\n';
}
inline void baoli3(){
	cout<<"Impossible\n";
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>C>>T;
	while(T--){
		cin>>n>>k>>s;
		s=" "+s;
		if(C<=3) baoli1();
		else if(C<=6) baoli2();
//		else if(C<=9) baoli3(); 
		else cout<<"Impossible\n";
	}
	return 0;
}
