#include<bits/stdc++.h>
using namespace std;
const int N=222;
int c,t,n,k;
bool f;
char s[N],ans[N];
string d[N]={"","10","1010","100","10010","1001010","1000","100010","10001010","1000100","10000",
"1000010","10001000","10000100","1000010010","100000","10000010","1000001010","100000100",
"10000010010","1000010000","1000000","100000010","10000001010","1000000100","10000010000",
"1000001000010","10000001000","10000000","1000000010","100000001010","10000000100",
"1000000010010","100000001001010","100000001000","10000000100010","100000000","10000000010",
"1000000001010","100000000100","10000000010010","1000000001001010","1000000001000",
"10000000100000","1000000010000010","1000000000","100000000010","10000000001010","1000000000100",
"100000000010010","10000000001001010"};
int cmp(int l,int r){
	for(int i=0;i<n&&i<r-l;i++){
		if(s[i]!=ans[l+i])return s[i]<ans[l+i];
	}
	if(r-l!=n)return n<r-l;
	return 2;
}
bool work(int x,int len){
	bool f=0;
	if(x==len){
		int cnt=0;
		for(int l=0;l<x;l++){
			for(int r=l+1;r<=x;r++){
				int b=cmp(l,r);
				f|=(b==2),cnt+=(!b);
			}
		}
		if(f&&cnt==k){
			for(int i=0;i<x;i++)cout<<ans[i];
			cout<<"\n";
			return 1;
		}
		return 0;
	}
	ans[x]='0',f=work(x+1,len);
	if(f)return 1;
	ans[x]='1',f=work(x+1,len);
	return f;
}
int main(){
	freopen("string.in","r",stdin),freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>k>>s,f=0;
//		for(int i=0;i<=n;i++)ans[i]='0';
		for(int i=n;i<=15&&!f;i++)f|=work(0,i);
		if(!f&&(c==4||c==5||c==6)){
			if(k<n*(n+1)/2-1){
//				printf("%d ",n*(n+1)/2-1);
				cout<<"Impossible\n";
				continue;
			}
			k-=(n*(n+1)/2-1);
			for(int i=0;i<n;i++)cout<<"0";
			int minn=-1;
			for(int i=k%(n-1);i<=50;i+=n-1){
				if(minn<0||d[minn].length()-minn/(n-1)>d[i].length()-i/(n-1))minn=i;
			}
			for(int i=minn/(n-1);i<k/(n-1);i++)cout<<"0";
			cout<<d[minn]<<"\n";
		}
		else if(!f)cout<<"Impossible\n";
	}
	return 0;
}