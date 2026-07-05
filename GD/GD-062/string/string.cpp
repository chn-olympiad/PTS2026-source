#include <bits/stdc++.h>
#define maxn 3055
#define int long long
using namespace std;
int c,T,n,m;
string s;
void baoli(){
	for(int l=s.length();l<=15;l++){
		string t="0000000000000000";
		for(int i=0;i<(1<<l);i++){
			int sum=0;
			for(int k=0;k<l;k++) t[k]=((i>>k)&1)+'0';
			bool flag=0;
			for(int i=0;i<l;i++){
				string x="";
				for(int j=i;j<l;j++){
					x=x+t[j];
					if(x==s){
						flag=1;
						break;
					}
					if(x>s) break;
					if(t[j]<s[j-i]){
						sum+=l-j;
						break;
					}
					sum++;
				}
			}
			if(flag&&sum==m){
				cout<<t.substr(0,l)<<"\n";
				return;
			}
		}
	}
	cout<<"Impossible\n";
}
void sol1(){
	int len=s.length();
	for(int x=1;x<=3000;x++){
		int p=len+x;
		for(int l=0;l<=x;l++){
			int r=x-l;
			if(p*(p+1)/2-(1+r)==m){
				for(int i=1;i<=l;i++) cout<<"0";
				for(int i=1;i<=len;i++) cout<<"1";
				for(int i=1;i<=r;i++) cout<<"0";
				cout<<"\n";
				return;
			}
			if(p*(p+1)/2-(r+2)==m){
				for(int i=1;i<=l;i++) cout<<"0";
				for(int i=1;i<=len;i++) cout<<"1";
				for(int i=1;i<=r-1;i++) cout<<"0";
				cout<<"1\n";
				return;
			}
		}
	}
	cout<<"Impossible\n";
}
void sol2(){
	
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n>>m>>s;
		if(c>=7) sol1();
		else baoli();
	} 
	cout.flush();
	fclose(stdin);
	fclose(stdout);
} 
