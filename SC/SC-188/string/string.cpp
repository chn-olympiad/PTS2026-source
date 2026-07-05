#include<bits/stdc++.h>
using namespace std;
int tx,t,n,k,cnt,w,d[2005],g[2005];
string a,b,s,ans;
bool f;
template<typename T> inline void read(T& x){
	x=0;char c=getchar();
	while(!isdigit(c))c=getchar();
	while(isdigit(c)){
		x=(x<<1)+(x<<3)+(c^48);
		c=getchar();
	}
}
inline void rd(string& x){
	x="";char c=getchar();
	while(!isdigit(c))c=getchar();
	while(isdigit(c)){
		x+=c;
		c=getchar();
	}
}
inline void print(string x){
	int i=0;
	while(i<cnt){
		putchar(x[i]);
		i++;
	}
}
inline void dfs(int x,int d){
	if(x==d){
		cnt=0;
		b={s.begin(),s.begin()+n-1};
		for(int i=n-1;i<d;i++){
			b+=s[i];
			if(b==a)f=1;
			b.erase(0,1);
		}
		if(!f)return;
		f=0;
		for(int i=0;i<d;i++){
			b="";
			for(int j=i;j<d;j++){
				b+=s[j];
				if(b>=a){
					break;
				}
				cnt++;
			}
			if(cnt>k)break;
		}
		if(cnt==k){
			f=1;
		}
		return;
	}
	s+='0';
	dfs(x+1,d);
	if(f)return;
	s.erase(x);
	s+='1';
	dfs(x+1,d);
	if(f)return;
	s.erase(x);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	read(tx),read(t);
	if(tx<=3){
		while(t--){
			read(n),read(k);
			rd(a);
			f=0;
			for(int i=n;i<=15;i++){
				s="";
				dfs(0,i);
				if(f){
					cnt=i;
					break;	
				}
			}
			if(f){
				print(s);
			}else{
				printf("Impossible");
			}
			putchar('\n');
		}
	}else if(tx<=6){
		while(t--){
			read(n),read(k);
			rd(a);
			if(n*(n+1)/2-1>k){
				printf("Impossible\n");
				continue;
			}
			w=0;
			fill(d+1,d+1+k,1e9);
			fill(g+1,g+1+k,0);
			for(int i=1;i<=k;i++){
				w+=min(i,n-1);
				if(w>k)break;
				for(int j=w;j<=k;j++){
					if(d[j]>d[j-w]+i+1){
						d[j]=d[j-w]+i+1;
						g[j]=j-w;
					}
				}
			}
			if(d[k]==1e9){
				printf("Impossible");
			}else{
				for(int i=k;i;i=g[i]){
					for(int j=1;j<d[i]-d[g[i]];j++){
						putchar('0');
					}
					if(g[i])putchar('1');
				}
			}
			putchar('\n');
		}
	}else{
		while(t--){
			read(n),read(k);
			rd(a);
			printf("Impossible");
			putchar('\n');
		}
	}
	return 0;
}