//SN-1017 张之奇 西安铁一中学 
#include <bits/stdc++.h>
using namespace std;

const int maxn=5005;

int n,k,c;
string s;

int check(int sta,int len){
	string staa="";
	int cnt=0,flag=0;
	for (int i=len;i>=1;i--)	staa+=(((sta&(1<<(i-1)))!=0)+'0');
	for (int l=0;l<len;l++){
		string temp="";
		for (int r=l;r<len;r++){
			temp+=staa[r];
			if (temp<s)	cnt++;
			if (temp==s)	flag=1;
		}
	}
	if (flag&&cnt==k)	return 1;
	return 0;
}

void solve(){
	cin>>n>>k;
	cin>>s;
	if (1<=c&&c<=3){
		int Min=0;
		for (int len=1;len<=15;len++)
		for (int sta=0;sta<(1<<len);sta++){
			if (check(sta,len)){
				for (int i=1;i<=len;i++){
					if (sta&(1<<(i-1)))	cout<<1;
					else	cout<<0;
				}
				cout<<"\n";
				return ;
			}
		}
		cout<<"Impossible\n";
	}
	else if (4<=c&&c<=6){
		long long l=1,r=1e5,ans=0;
		while (l<=r){
			long long mid=(l+r)>>1;
			if ((mid-n+1)*n+n*(n-1)/2>=k)	ans=mid,r=mid-1;
			else	l=mid+1;
		}
		for (int i=1;i<=ans;i++)	cout<<0;
		cout<<"\n";
	}
}

int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int T;for (cin>>c>>T;T--;)
	solve();
	return 0;
}
