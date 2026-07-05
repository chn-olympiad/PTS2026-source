#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
inline int read(){
	char c=getchar();int ret=0,j=1;
	while(c>'9' or c<'0'){
		if(c=='-')j=-1;
		c=getchar();
	}
	while(c>='0' and c<='9'){
		ret=(ret<<1)+(ret<<3)+c-'0';
		c=getchar();
	}
	return ret*j;
}
inline void write(ll x){
	if(x<0)putchar('-'),x=-x;
	if(x>9)write(x/10);
	putchar('0'+x%10);
}
int C,T,n,k;
string str;
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>C>>T;
	if(C<=3){//保证正确 
		while(T--){
			cin>>n>>k>>str;
			if(k<n-1){
				puts("Impossible");
				continue;
			} 
			bool fd=0;
			for(int i=1;n+i<=15 and !fd;++i){//新增多少字符 
				for(int l=0;l<=i and !fd;++l){//左边新增多少 
					int r=i-l;
					for(int a=0;a<(1<<l) and !fd;++a){//左边新增的内容 
						for(int b=0;b<(1<<r);++b){//右边新增的内容 
							string s;
							int ans=0;
							for(int x=0;x<l;++x)
								if(a&(1<<x))s+='0';
								else s+='1';
							s+=str;
							for(int x=0;x<r;++x)
								if(b&(1<<x))s+='0';
								else s+='1';
							cout<<s<<'\n';
							for(int x=0;x<n+i;++x){
								for(int y=0;x+y<n+i and y<n;++y){
									if(s[x+y]<str[y]){
										ans+=(n+i-x-y);
										break;
									}else if(s[x+y]>str[y])break;
									else if(y!=n-1)++ans;
								}
								if(ans>k)break;
							}
							if(ans==k){
								cout<<s<<'\n';
								fd=1;break;
							}
						}
					}
				}
			}
			if(!fd)puts("Impossible");
		}
	}else if(C<=6){//保证正确 
		while(T--){
			cin>>n>>k>>str;--n;
			if(!n or (k+n*(n-1)/2)%n!=0)puts("Impossible");
			else{
				for(int i=1;i<=(k+n*(n-1)/2)/n;++i)
					putchar('0');
				putchar(10);
			}
		}
	}
	else{
		while(T--){
			bool fd=0;
			cin>>n>>k>>str;
			for(int i=1;i<=n and !fd;++i){
				for(int l=0;l<=i and !fd;++l){
					for(int ll=0;ll<=l and !fd;++ll){
						int r=i-l;
						for(int rr=0;rr<=r;++rr){
							string s;
							int ans=0;
							for(int x=0;x<ll;++x)s+='0';
							for(int x=ll;x<l;++x)s+='1';
							s+=str;
							for(int x=0;x<rr;++x)s+='0';
							for(int x=rr;x<r;++x)s+='1';
							for(int x=0;x<n+i;++x){
								for(int y=0;x+y<n+i and y<n;++y){
									if(s[x+y]<str[y]){
										ans+=(n+i-x-y);
										break;
									}else if(s[x+y]>str[y])break;
									else if(y!=n-1)++ans;
								}
								if(ans>k)break;
							}
							if(ans==k){
								cout<<s<<'\n';
								fd=1;break;
							}
						}
					}
				}
			}
			if(!fd)puts("Impossible");
		}
	}
//	else{
//		while(T--){
//			cin>>n>>k>>str;
//			if(k<n-1){
//				puts("Impossible");
//				continue;
//			} 
//			bool fd=0;
//			for(int i=1;i<=max(k/n,12) and !fd;++i){//新增多少字符 
//				for(int l=0;l<=i and !fd;++l){//左边新增多少 
//					int r=i-l;
//					for(int a=0;a<(1<<l) and !fd;++a){//左边新增的内容 
//						for(int b=0;b<(1<<r);++b){//右边新增的内容 
//							string s;
//							int ans=0;
//							for(int x=0;x<l;++x)
//								if(a&(1<<x))s+='0';
//								else s+='1';
//							s+=str;
//							for(int x=0;x<r;++x)
//								if(b&(1<<x))s+='0';
//								else s+='1';
//							for(int x=0;x<n+i;++x){
//								for(int y=0;x+y<n+i and y<n;++y){
//									if(s[x+y]<str[y]){
//										ans+=(n+i-x-y);
//										break;
//									}else if(s[x+y]>str[y])break;
//									else if(y!=n-1)++ans;
//								}
//								if(ans>k)break;
//							}
//							if(ans==k){
//								cout<<s<<'\n';
//								fd=1;break;
//							}
//						}
//					}
//				}
//			}
//			if(!fd)puts("Impossible");
//		}
//	}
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

111111111111111111111111111111
*/