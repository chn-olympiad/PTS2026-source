#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-') f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9') x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
	return x*f;
}
bool mbs;
const int maxn=1e5+20;
int n,c,q,cnt[maxn];
vector<int> e[maxn];
vector<int> X,Y;
namespace subtask1{
	int rt=0;
	inline int check(int x,int y,int r){
		if(x==rt){
			if(x==y) return 1<=r;
			else return 2<=r;
		}
		else{
			if(x==y) return 1<=r;
			else if(y==rt) return 2<=r;
			else return 3<=r;
		}
	}
	inline void run(){
		int s,t,o_1,o_2,r;
		for(int i=1;i<=n;i++) if(cnt[i]==n-1) rt=i;
		q=read();
		while(q--){
			s=read(),t=read(),o_1=read(),o_2=read(),r=read();
			X.clear(),Y.clear();
			if(o_1){
				X.push_back(s),X.push_back(t);
				if(s!=rt&&t!=rt) X.push_back(rt);
			}
			else X.push_back(s);
			if(o_2){
				Y.push_back(s),Y.push_back(t);
				if(s!=rt&&t!=rt) Y.push_back(rt);
			}
			else Y.push_back(t);
			int res=0;
			for(auto now1:X) for(auto now2:Y) res+=check(now1,now2,r);
			printf("%d\n",res);
		}
	}
}
bool mbt;
int main(){
//	cerr<<(&mbs-&mbt)/1024.0/1024.0<<endl;
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	c=read(),n=read();int u,v;
	for(int i=1;i<n;i++) u=read(),v=read(),e[u].push_back(v),e[v].push_back(u),cnt[u]++,cnt[v]++;
	if(c==1) subtask1::run();
	return 0;
}
