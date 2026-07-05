#include<bits/stdc++.h>
using namespace std;
#define gc getchar
typedef long long ll;
typedef __int128 lll;
bool __(char ch){return ch>='0'&&ch<='9';}
template<class T> inline void read(T &x){
	x=0;bool sgn=0;char ch=gc();
	while(!__(ch)&&ch!=EOF)sgn|=(ch=='-'),ch=gc();
	while(__(ch))x=(x*10)+(ch^48),ch=gc();
	if(sgn==1)x=-x;
}
template<class T,class ...T1> inline void read(T &x,T1 &...x1){
	read(x);
	read(x1...);
}
int n,k;
int c,t;
char ch[20];
string s;
void solve(){
	read(n,k);
	cin>>s;
	if(c>=4&&c<=6){
		if(n*(n+1)/2>k){
			puts("Impossible");
			return;
		}
		int ck=0;
		for(int i=n;;i++){
			if(i*(i+1)/2>k){ck=i-1;break;}
		}
		vector<int>vec;vec.clear();
		k-=ck*(ck+1)/2;
		vec.push_back(ck);
		while(k>0){
			for(int i=1;;i++){
				if(i*(i+1)/2>k){ck=i-1;break;}
			}
			k-=ck*(ck+1)/2;
			vec.push_back(ck);
		}
		for(int i=0;i<vec.size();i++){
			for(int i=1;i<=t;i++)cout<<0;
			if(i!=vec.size())cout<<1;
		}
		cout<<endl;
		return;
	}
	if(n==1&&s[0]=='0'){
		if(k==0)cout<<0<<endl;
		else cout<<"Impossible"<<endl;
		return;
	}
	ll ans=0;
	for(int i=n-1;i>=0;i--)ans=ans*2+s[i]-'0';
	for(int c=n;c<=15;c++){
		int cck=0;
		int cc=0;
		for(int i=0;i<(1<<c);i++){
			for(int j=c-1;j>=0;j--){
				if(((i>>j)&1)==1)ch[j]='1';
				else ch[j]='0';
			}
			int ck=0;
		//	if(ck==1)cout<<i<<endl;
			int cnt=0;
			for(int j=0;j<c;j++){
				for(int k=j;k<c;k++){
					string s1="";
					for(int cc=k;cc>=j;cc--){
						s1+=ch[cc];
					}
					if(s1<s)cnt++;
					if(s1==s)ck=1;
				}
			}
			if(cnt==k&&ck==1){cck=1;break;}
			if(cnt<=k)cc=1;
		}
		if(cck==1){
			for(int j=c-1;j>=0;j--)cout<<ch[j];
			cout<<endl;
			return;
		}
		if(cc==0)break;
	}
	cout<<"Impossible"<<endl;
	return;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	read(c,t);
	while(t--)solve();
	return 0;
}

