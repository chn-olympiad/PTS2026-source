#include<bits/stdc++.h>
using namespace std;
const int N=2e2+5;
int read(){
	int x=0,f=1;
	char c=getchar();
	while(!isdigit(c)){
		if(c=='-')
			f=-1;
		c=getchar();
	}while(isdigit(c)){
		x=(x<<1)+(x<<3)+(c^48),c=getchar();
	}return x*f;
}void write(int x){
	if(x<0)
		putchar('-'),x=-x;
	if(x<10)
		putchar(x+'0');
	else
		write(x/10),putchar(x%10+'0');
	return;
}int c,T,n,K;
char s[N],s1[N];
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	c=read(),T=read();
	while(T--){
		n=read(),K=read();
		cin>>(s+1);
		if(c>=1&&c<=3){
			bool tag=1;
			for(int len=n;len<=15;++len){	
				int maxn=(1<<len);
				for(int bitmask=0;bitmask<maxn;++bitmask){
					int cur=0;
					for(int i=1;i<=len;++i){
						if(bitmask&(1<<(i-1)))
							s1[i]='1';
						else
							s1[i]='0';
					}bool vis=0;
					for(int i=1;i<=len-n+1;++i){
						int j=i+n-1;
						bool used=1;
						for(int k=i;k<=j;++k){
							if(s1[k]!=s[k-i+1]){
								used=0;
								break;
							}
						}if(used){
							vis=1;
							break;
						}
					}if(!vis)
						continue;
					for(int i=1;i<=len;++i){
						for(int len1=1;len1<=len;++len1){
							int cnt=0;
							bool tag1=0;
							int j=i+len1-1;
							if(j>len)
								break;
							for(int k=i;k<=j;++k){
								if(s1[k]<s[k-i+1]){
									++cur;
									tag1=1;
									break;
								}else if(s1[k]>s[k-i+1]){
									tag1=1;
									break;
								}else
									++cnt;
							}if(cnt<n&&!tag1)
								++cur;
						}
					}if(cur==K){
						for(int i=1;i<=len;++i)
							cout<<s1[i];
						cout<<'\n';
						tag=0;
						break;
					}
				}if(!tag)
					break;
			}if(tag)
				cout<<"Impossible"<<'\n';
		}if(c>=4&&c<=6){
			int p=K/(n-1);
			int res=K-(p*(n-1));
			if(res==0){
				int q=n/2;
				for(int i=1;i<=p+q;++i)	
					cout<<'0';
			}else{
				if(p<n||res%2)
					cout<<"Impossible";
				else
					for(int i=1;i<=p+1;++i)
						cout<<0;
					K-=(p+1)*n;
					for(int i=1;i<=K;++i)
						cout<<"10";
			}cout<<'\n';
		}
	}return 0;
}
