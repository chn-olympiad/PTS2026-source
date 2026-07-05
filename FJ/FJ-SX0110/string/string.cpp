#include<bits/stdc++.h>
#define int long long
#define qwq ios::sync_with_stdio(0),cin.tie(0),cout.tie(0)
#define pii pair<int,int>
using namespace std;
const int N=5e3+10,mod=998244353;
int c,T,n,k,ad[N],len[N],a[N],F;
string s;
void dfs(int x,int len){
	if(F)return;
	if(x==len+1){
		bool flag=0;
		for(int i=1;i<=len-n+1;i++){
			bool fl=1;
			for(int j=0;j<n;j++){
				if(s[j]-'0'!=a[i+j]){
					fl=0;
					break;
				}
			}
			if(fl==1){
				flag=1;
				break;
			}
		}
		if(!flag)return;
		int sum=0;
		for(int l=1;l<=len;l++){
			for(int r=l;r<=len;r++){
				for(int t=1;t<=n;t++){
					if(l+t-1>r||a[l+t-1]<s[t-1]-'0'){
						sum++;
						
						goto nxt;
					}
					else if(a[l+t-1]>s[t-1]-'0')goto nxt;
				}
				nxt:;
			}
		}
	//	for(int i=1;i<=len;i++)cout<<a[i];
	//	cout<<":"<<sum<<"\n";
		if(sum==k){
			for(int i=1;i<=len;i++)cout<<a[i];
			cout<<"\n";
			F=1;
			return;
		}
		return;
	}
	a[x]=0;
	dfs(x+1,len);
	a[x]=1;
	dfs(x+1,len);
}
void solve(){
	F=0;
	for(int l=n;l<=15;l++){
		dfs(1,l);
		if(F)break;
	}
	if(!F)cout<<"Impossible\n";
}
void solve1(){
	if(k<(n+1)*n/2-1){
		cout<<"Impossible\n";
		return;
	}
	k=k-n*(n+1)/2+1;
	int p1=k/(n-1);
	string ans=s;
	if(k%(n-1)==0){
		cout<<s;
		for(int i=1;i<=p1;i++)cout<<"0";
		cout<<"\n";
		return;
	}
	cout<<s;
	while(k>=(n+1)*n/2){
		k-=(n-1);
		cout<<"0";
		p1--;
	}
	int minn=1145141919,mini=0;
	for(int i=0;k-i*(n-1)>=0;i++){
		if(i+len[k-i*(n-1)]<=minn){
			minn=i+len[k-i*(n-1)];
			mini=i;
		}
	}
	for(int i=1;i<=mini;i++){
		cout<<"0";
		k-=(n-1);
	}
	for(int i=n;i>=1&&k>0;i--){
		while(k>=ad[i]){
			k-=ad[i];
			cout<<"1";
			for(int j=1;j<=i;j++)cout<<"0";
		}
	}
	cout<<"\n";
	return;
}
int check(int len,string s){
	s=' '+s;
	int sum=0;
	for(int l=1;l<=len;l++){
		for(int r=l;r<=len;r++){
			for(int t=1;t<=len;t++){
				if(l+t-1>r||s[l+t-1]<s[t]){
					sum++;
					goto ntt;
				}
				else if(s[l+t-1]>s[t])goto ntt;
			}
			ntt:;
		}
	}
	return len*(len+1)/2-sum;
}
void solve2(){
	int sum=check(n,s);
	int c=0;
	for(int i=2;i<=n;i++){
		for(int t=1;t<=n;t++){
			if(i+t-1>n||s[i+t-2]<s[t-1]){
				c++;
				break;
			}
			else if(s[i+t-2]>s[t-1])break;
		}
	}
	c=n-c;
//	cout<<sum<<"\n";
	if(k<(n+1)*n/2-sum){
		cout<<"Impossible\n";
		return;
	}
	if(k==(n+1)*n/2-sum){
		cout<<s<<"\n";
		return;
	}
	int len;
	for(len=n;len<=80;len++){
		if(ad[len]>k)break;
	}
	int z=(ad[len]-sum-k)/c;
	for(int i=1;i<=len-n-z;i++)cout<<"0";
	cout<<s;
	for(int i=1;i<=z;i++)cout<<"0";
	cout<<"\n";
}
signed main(){
	qwq;
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	for(int i=1;i<=80;i++)ad[i]=i*(i+1)/2;
	for(int i=1;i<=3000;i++){
		int num=i,ans=0;
		for(int j=80;j>=1;j--){
			if(num>=ad[j]){
				ans+=num/ad[j]*(j+1);
				num-=num/ad[j]*ad[j];
			}
		}
		len[i]=ans;
	}
	while(T--){
		cin>>n>>k>>s;
		if(c<=3)solve();
		if(c>=4&&c<=6)solve1();
		else solve2();
	}
	return 0;
}
/*
38 000000000000000000000000000000000000001111111
18 000000000000000000
7
25+38=63
63*64/2=2016
1997










*/
