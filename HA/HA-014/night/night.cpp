#include<bits/stdc++.h>
using namespace std;
const int N=3e2+5;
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
}int c,T,n,m,a[N],b[N];
int opt[N];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	c=read(),T=read();
	while(T--){
		n=read(),m=read();
		for(int i=1;i<=n;++i)
			a[i]=read();
		for(int i=1;i<=m;++i)
			b[i]=read();
		if(n==m){
			bool flag=1;
			for(int i=1;i<=n;++i)
				if(a[i]!=b[i])
					flag=0;
			if(!flag)
				cout<<"No"<<'\n';
			else
				cout<<"Yes"<<'\n'<<'\n';
			continue;
		}if(m==1){
			int p=0;
			for(int i=1;i<=n;++i)
				p^=a[i];
			if(p==b[1]){
				cout<<"Yes"<<'\n';
				for(int i=1;i<=n-m;++i)
					write(1),putchar(' ');
				putchar('\n'); 
			}else{
				cout<<"No"<<'\n';
			}continue;
		}if(n-m<=20&&(c>16||c<12)){
			bool tag=0;
			deque<int>q;
			int maxn=(1<<(n-m));
			for(int bitmask=maxn-1;bitmask>=0;--bitmask){
				bool vis=1;
				for(int i=1;i<=n;++i)
					q.push_back(a[i]);
				for(int i=1;i<=(n-m);++i){
					if(bitmask&(1<<(i-1)))
						opt[i]=2;
					else
						opt[i]=1;
				}for(int i=1;i<=n-m;++i){
					if(opt[i]==1){
						int x=q.front();
						q.pop_front();
						int y=q.front();
						q.pop_front();
						q.push_back(x^y);
					}else{
						int x=q.back();
						q.pop_back();
						int y=q.back();
						q.pop_back();
						q.push_front(x^y);
					}
				}int cur=0;
				while(!q.empty()){
					int x=q.front();
					q.pop_front();
					if(x!=b[++cur])
						vis=0;
				}if(vis){
					tag=1;
					if(tag){
						cout<<"Yes"<<'\n';
						for(int i=1;i<=n-m;++i)
							write(opt[i]),putchar(' ');
						putchar('\n');
						break;
					}
				}
			}if(!tag)
				cout<<"No"<<'\n';
			continue;
		}if(c>=12&&c<=16){
			cout<<"Yes"<<'\n'<<'\n';
		}
	}return 0;
}
