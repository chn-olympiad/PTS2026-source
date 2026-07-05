#include<bits/stdc++.h>
using namespace std;
const int N=205;
int n,k;
string s;
int count(string t){
	int cnt=0;
	for(unsigned l=0;l<t.size();l++)
		for(unsigned r=l;r<t.size()&&r-l+1<=(unsigned)n;r++){
			if(t[r]>s[r-l])
				break;
			if(t[r]==s[r-l]&&r-l+1<(unsigned)n)
				cnt++;
			if(t[r]<s[r-l]){
				cnt+=t.size()-r;
				break;
			}
		}
	return cnt;
}
void solve1(){
	cout<<"Impossible"<<endl;
	return;
}
void solve0(){
	k-=(n-1)*(n+2)/2;
	if(k<0||n==1)
		solve1();
	else{
		while(k>=n-1)
			s.push_back('0'),k-=n-1;
		while(k){
			s.push_back('1');
			int c=0;
			while(k>=(c+1)*(c+2)/2)
				c++,s.push_back('0');
			k-=c*(c+1)/2;
		}
		cout<<s<<"\n";
	}
	return;
}
void solve(){
	cin>>n>>k>>s;
	bool f0=1;
	for(int i=0;i<n;i++)
		if(s[i]!='0')
			f0=0;
	if(f0)
		solve0();
	else if(n<=15)
		solve1();
	else
		solve1();
	return;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	int C,T;cin>>C>>T;
	while(T--)
		solve();
	return 0;
}
