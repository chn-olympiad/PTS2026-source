#include<bits/stdc++.h>
using namespace std;
const int N=3010;
int C,T,n,k;
string s;
void subtask1(){
	for(int len=1;len<=15;len++)//test
	  for(int S=0;S<(1<<len);S++){
		int cnt=0,fl=0;
		string t="";
		for(int i=0;i<len;i++) t+=(char)(((S>>i)&1)+'0');
		for(int i=0;i<=len-n;i++){
			int flag=1;
			for(int j=i;j<i+n;j++)
			  if(t[j]!=s[j-i]){flag=0;break;}
			if(flag){fl=1;break;}
		}
		if(!fl) continue;
		for(int i=0;i<len;i++){
			int j=i;
			while(j<len&&j-i<n&&s[j-i]==t[j]) j++;
			if(j-i>=n) cnt+=j-i-1;
			else if(j>=len) cnt+=j-i;
			else if(s[j-i]<t[j]) cnt+=j-i;
			else cnt+=len-i;
		}
		//cout<<len<<" "<<t<<" "<<cnt<<endl;
		if(cnt==k){cout<<t;return ;}
	  }
	cout<<"Impossible";
} 
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>C>>T;
	while(T--){
		cin>>n>>k>>s;
		if(C<=3) subtask1();
		printf("\n");
	}
	return 0;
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
