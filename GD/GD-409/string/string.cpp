#include<bits/stdc++.h>
using namespace std;

const int N=205;

int n,k;
string s;

string calc(int x,int k){
	string res;
	for(int i=0;i<k;i++)res=(((x>>i)&1)?'1':'0')+res;
	return res;
}
bool check(string x,string y){
	int lx=x.size()-1,ly=y.size()-1,res=0;
	int flag=0;
	for(int i=0;i<=ly;i++){
		string now;
		for(int j=i;j<=ly;j++){
			now+=y[j];
			if(now<x)++res;
			if(now==x)flag=1;
		}
	}
	if(res==k)return flag;
	return 0;
}
void solveA(){
	cin>>n>>k>>s;
	for(int i=n;i<=15;i++){
		for(int j=0;j<(1<<i);j++){
			string t=calc(j,i);
			if(check(s,t)){
				cout<<t<<'\n';
				return;
			}
		}
	}
	cout<<"Impossible\n";
}
void solveB(){
	cin>>n>>k>>s;
	k-=n*(n-1)/2+n-1;
	if(k<0){
		cout<<"Impossible\n";
		return;
	}
	for(int i=1;i<=n;i++)cout<<0;
	for(;k>=n-1;k-=n-1)cout<<0;
	int len=n-1;
	while(k){
		while(k>=len*(len+1)/2){
			k-=len*(len+1)/2;
			cout<<1;
			for(int i=1;i<=len;i++)cout<<0;
		}
		len--;
	}
	cout<<'\n';
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int c,t;
	cin>>c>>t;
	while(t--){
		if(4<=c&&c<=6)solveB();
		else solveA();
	}
	return 0;
}
