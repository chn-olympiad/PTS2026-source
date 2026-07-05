#include<bits/stdc++.h>
using namespace std;
int read(){
	int x=0;char c=getchar();
	while(c<48)c=getchar();
	while(c>47)x=(x<<1)+(x<<3)+(c^48),c=getchar();
	return x;
}
void write(int x){
	if(x>9)write(x/10);
	putchar(x%10|48);
}
int XXX=(freopen("industry.in","r",stdin),freopen("industry.out","w",stdout),0);
int cid=read(),n=read(),m;
basic_string<int>G[100005];
int len[20005],rk[20005];
basic_string<int>d[20005],son[20005];
bool cmp(int x,int y){
	if(len[x]^len[y])return len[x]<len[y];
	else return rk[x]<rk[y];
}
bool cmp2(int x,int y){
	int L=min(son[x].size(),son[y].size());
	for(int i=0;i<L;i++){
		int X=son[x][i],Y=son[y][i];
		if(len[X]^len[Y])return len[X]<len[Y];
		else if(rk[X]^rk[Y])return rk[X]<rk[Y];
	}
	return G[x].size()<G[y].size();
}
void bl_dfs(int x,int fa){
	len[x]=1;
	for(int t:G[x])if(t^fa){
		bl_dfs(t,x);
		son[x]+=t;
		len[x]=max(len[x],len[t]+1);
	}
	d[len[x]]+=x;
}
signed main(){
	for(int i=1;i<=n-1;i++){
		int x=read(),y=read();
		G[x]+=y;G[y]+=x;
	}
	m=read();
	if(cid==1){
		int x=0;
		for(int i=1;i<=n;i++)if(G[i].size()==n-1)x=i;
		for(int i=1;i<=m;i++){
			int s=read(),t=read(),os=read(),ot=read(),r=read();
			basic_string<int>S,T;
			S+=s;
			if(os){
				if(s!=t)S+=t;
				if(s!=x&&t!=x&&s!=t)S+=x;
			}
			T+=t;
			if(ot){
				if(s!=t)T+=s;
				if(s!=x&&t!=x&&s!=t)T+=x;
			}
			int ans=0;
			for(int s:S){
				for(int t:T){
					if(s==t)ans+=1<=r;
					else if(s==x||t==x)ans+=2<=r;
					else ans+=3<=r;
				}
			}
			write(ans);putchar(10);
		}
		return 0;
	}
//	if(cid<=8&&cid>=5){
		for(int T=1;T<=m;T++){
			int s=read(),t=read(),r=(read(),read(),read());
			for(int i=1;i<=n;i++)d[i].clear(),son[i].clear(),len[i]=rk[i]=0;
			bl_dfs(s,0);
			for(int L=1;L<=len[s];L++){
				for(int x:d[L])sort(begin(son[x]),end(son[x]),cmp);
				sort(begin(d[L]),end(d[L]),cmp2);
				rk[d[L][0]]=1;
				for(int i=1;i<d[L].size();i++){
					rk[d[L][i]]=cmp2(d[L][i-1],d[L][i])?i+1:rk[d[L][i-1]];
				}
			}
			int nowrk=1;
			for(int i=1;i<=n;i++)nowrk+=cmp(t,i);
			write(nowrk<=r);putchar(10);
		}
		return 0;
//	}
}
