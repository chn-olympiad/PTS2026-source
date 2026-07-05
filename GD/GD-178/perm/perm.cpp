#include "perm.h"

using namespace std;

const int N=3e4+5;

int p[N],pre[N],suf[N],fa[N];

void init(int c,int t){

}

int nxt(int x){
	while (x^fa[x])
		x=fa[x]=fa[fa[x]];
	return x;
}

void use(int x){
	fa[x]=nxt(x+1);
}

vector<int> perm(int n){
	for (int i=0;i<n;i++)
		p[i]=pre[i]=suf[i]=-1;
	int o=0;
	while (o<n){
		suf[o]=query(o,n-1);
		if (suf[o]<=1)
			break;
		o++;
	}
	pre[n-1]=suf[0];
	if (o==n)
		p[0]=n-1;
	else if (suf[o]==1){
		int q=n-2;
		while (q>=o){
			pre[q]=query(0,q);
			if (!pre[q])
				break;
			q--;
		}
		if (q>=o){
			p[0]=q+1;
			for (int i=o+1;i<=q+1;i++)
				suf[i]=1;
		}
		else
			p[0]=o;
	}
	else
		p[0]=o-1,pre[o-1]=1;
	for (int i=p[0]+1;i<n;i++)
		if (!~pre[i])
			pre[i]=query(0,i);
	for (int i=p[0]-1;~i;i--)
		if (!~suf[i])
			suf[i]=query(i,n-1);
	for (int i=p[0]+1;i<n;i++)
		if (pre[i]^pre[i-1])
			p[pre[i-1]]=i;
	for (int i=p[0]-1;~i;i--)
		if (suf[i]^suf[i+1])
			p[suf[i+1]]=i;
	vector<int> ans(n);
	int l=p[0];
	for (int i=0;i<=n;i++)
		fa[i]=i;
	use(l);
	for (int i=1;i<n;i++)
		if (~p[i])
			ans[p[i]]=i,use(p[i]),l=min(l,p[i]);
		else{
			int pos=nxt(l);
			ans[pos]=i,use(pos);
		}
	return ans;
}
