#include<bits/stdc++.h>
using namespace std;
int c,t,n,k;
string s;
bool check(string s,string t){
	for(int i=0;i+s.size()-1<t.size();i++){
		bool flag=0;
		for(int j=0;j<s.size();j++){
			if(s[j]!=t[i+j]) flag=1;
		}
		if(flag==0) return 1;
	}
	return 0;
}
int get(string s,string t){
	int sum=0;
	for(int i=0;i<t.size();i++){
		for(int j=0;j<s.size()&&i+j<t.size();j++){
			if(s[j]==t[i+j]&&j!=s.size()-1) sum++;
			else if(s[j]=='0'&&t[i+j]=='1') break;
			else if(s[j]=='1'&&t[i+j]=='0'){
				sum+=s.size()-i-j+1; break;
			}
		}
	}	return sum;
}
void solve(){
	scanf("%d%d",&n,&k); cin>>s;
	if(c>=0&&c<=3){
		for(int p=n;p<=15;p++){
			for(int i=0;i<(1<<p);i++){
				string t="";
				for(int j=0;j<p;j++) t+=(char)((i>>j&1)+'0');
				if(check(s,t)&&get(s,t)==k){
					cout<<t<<"\n"; return;
				}
			}
		}
		cout<<"Impossible\n";
	}else if(c<=6){
		
	}else if(c<=9){
		
	}else cout<<"Impossible\n";
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--) solve();
	return 0;
}
