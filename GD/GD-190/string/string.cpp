#include <bits/stdc++.h>
using namespace std;
const int N=3e3+5;
int type,t,n,k;
string ch;
bool check(int len,string s){
	int sum=0,p=0;
	for(int i=1;i<=len;i++){
		string str="";
		for(int j=i;j<=len;j++){
			str+=s[j];
			if(str==ch)p=1;
			if(str<ch)sum++;
			if(sum>k)return false;
		}
	}
	if(sum==k&&p)return true;
	return false;
}
int work(int l,int r){
	return (l+r)*(r-l+1)/2;
}
int calc(int p,int n){
	if(p<n)return work(1,p);
	return work(p-n+2,p);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin >>type>>t;
	while(t--){
		cin >>n>>k>>ch;
		if(type>=4&&type<=6){
			if(n==1||calc(n,n)>k){
				cout <<"Impossible\n";
				continue;
			}
			while(k){
				int i=1;
				while(calc(i+1,n)<=k)i++;
				k-=calc(i,n);
				for(int j=1;j<=i;j++)cout <<"0";
				if(k)cout <<"1";
			}
			cout <<"\n";
			continue;
		}
		bool flag=0;
		for(int len=n;len<=15;len++){
			for(int i=0;i<(1<<len);i++){
				string str=" ";
				for(int j=0;j<len;j++)str+=(char)(((i>>j)&1)+'0');
				if(check(len,str)){
					flag=1;
					str.erase(0,1);
					cout <<str<<"\n";
					break;
				}
			} 
			if(flag)break;
		}
		if(!flag)cout <<"Impossible\n";
	}
	return 0;
}

