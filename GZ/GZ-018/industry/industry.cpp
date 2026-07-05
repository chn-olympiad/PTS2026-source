//GZ-018 遵义市第四中学 刘林志远 

#include <iostream>
#include <cctype>
#include <cstdio>

using ll=long long;

ll fr() {
	ll x=0,f=1;
	char c=getchar();
	while(!isdigit(c)) {
		if(c=='-') f=-1;
		c=getchar();
	}
	while(isdigit(c)) {
		x=(x<<3)+(x<<1)+(c^48);
		c=getchar();
	}
	return x*f;
}

constexpr int maxn=1e5+100;

int head[maxn],tot;

struct edge{
	int v,nxt;
}e[maxn];

int d[maxn];

void ade(int u,int v) {
	e[++tot]={v,head[u]};
	head[u]=tot;
	d[v]++;
}

int rt;

int get(int x,int y,int r) {
	if(x==rt) return (x==y?(r==n):1);
	return (x==y)?(r==n)?((y==rt)?(r>=n-1):1);
}

int main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c=fr();
	int n=fr();
	for(int i = 1; i < n; i++) {
		int u=fr(),v=fr();
		ade(u,v);
		ade(v,u); 
	}
	int m=fr();
	if(c==1) {
		for(int i = 1; i <= n; i++) {
			if(d[i]==n-1) rt=i;
		}	
	}
	while(m--) {
		std::vector<int> path;
		int s=fr(),t=fr(),ox=fr(),oy=fr(),r=fr();
		int ans=0;
		if(ox) {
			if(oy) {
				if(s!=rt&&t!=rt) {
					ans+=get(s,t)+get(s,rt)+get(s,s)
					+get(rt,t)+get(rt,s)+get(rt,rt)+get(t,rt)+get(t,s)+
					get(t,t); 
				}
				else if((s==rt||t==rt)&&s!=t) {
					ans+=get(s,t)+get(s,s)+get(t,s)+
					get(t,t); 
				}
				else ans+=get(rt,rt);
			}
		}
		printf("%d\n",ans);
	}
	return 0;
}
