#include<bits/stdc++.h>
using namespace std;
int read(){
	int x=0,f=1;
	char ch=getchar();
	while(ch<48||ch>57){
		if(ch=='-'){
			f=-f;
		}
		ch=getchar();
	}
	while(ch>=48&&ch<=57){
		x=x*10+ch-48;
		ch=getchar();
	}
	return x*f;
}
int fa[100001];
vector<int>ct[100001];
int bz[100001][20];
int sd[100001];
bool dx[2001][2001];
void dfs1(const int w,const int f){
	fa[w]=f;
	for(int v:ct[w]){
		if(v!=f){
			dfs1(v,w);
		}
	}
	return;
}
void dfs2(const int w,const int f){
	bz[w][0]=f;
	for(int v=1;v<20;++v){
		bz[w][v]=bz[bz[w][v-1]][v-1];
	}
	sd[w]=sd[f]+1;
	for(int v:ct[w]){
		if(v!=f){
			dfs2(v,w);
		}
	}
	return;
}
vector<int>ct2[2001];
vector<int>jg;
bool bj(const int a,const int b){
	for(int v=0;v<min(ct2[a].size(),ct2[b].size());++v){
		if(dx[ct2[a][v]][ct2[b][v]]){
			return true;
		}
		if(dx[ct2[b][v]][ct2[a][v]])return false;
	}
	if(ct2[a].size()>ct2[b].size()){
		return true;
	}
	return false;
}
bool ff1(const int a,const int b){
	return dx[a][b];
}
void dfs3(const int w){
	for(int v:ct2[w]){
		dfs3(v);
	}
	sort(ct2[w].begin(),ct2[w].end(),ff1);
	for(int v:jg){
		dx[v][w]=bj(v,w);
		dx[w][v]=bj(w,v);
	}
	jg.push_back(w);
	return;
}
void dfs4(const int w,const int f){
	sd[w]=sd[f]+1;
	ct2[w].clear();
	for(int v:ct[w]){
		if(v!=f){
			ct2[w].push_back(v);
			dfs4(v,w);
		}
	}
	return;
}
int qjl(int a,int b){
	if(sd[a]<sd[b])swap(a,b);
	int c=sd[a]-sd[b]+1;
	for(int v=0;sd[a]^sd[b];++v){
		if(sd[a]-sd[b]&(1<<v))a=bz[a][v];
	}
	for(int v=19;v>=0;--v){
		if(bz[a][v]!=bz[b][v]){
			a=bz[a][v];
			b=bz[b][v];
			c=c+(1<<v+1);
		}
	}
	while(a!=b){
		a=bz[a][0];
		b=bz[b][0];
		c=c+2;
	}
	return c;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int a,b,c,d,e,f,g,h,i,j;
	a=read();
	b=read();
	for(int v=1;v<b;++v){
		c=read();
		d=read();
		ct[c].push_back(d);
		ct[d].push_back(c);
	}
	if(a==1){
		for(int v=1;v<=b;++v){
			if(ct[v].size()==b-1){
				c=v;
				break;
			}
		}
		dfs1(c,0);
		d=read();
		while(d--){
			e=read();
			f=read();
			g=read();
			h=read();
			i=read();
			if(e==f){
				puts("1");
				continue;
			}
			if(e==f){
				j=1;
			}
			else if(e==c||f==c){
				j=2;
			}
			else{
				j=3;
			}
			if(i>2){
				if(g&&h){
					cout<<j*j<<'\n';
				}
				else if(g||h){
					cout<<j<<'\n';
				}
				else{
					puts("1");
				}
				continue;
			}
			if(i==1){
				if(g&&h){
					cout<<j<<'\n';
				}
				else if(g||h){
					puts("1");
				}
				else{
					puts("0");
				}
				continue;
			}
			if(f==c)swap(e,f);
			if(e==c){
				if(g&&h){
					cout<<j*j<<'\n';
				}
				else if(g||h){
					cout<<j<<'\n';
				}
				else{
					puts("1");
				}
				continue;
			}
			if(g&&h){
				puts("7");
			}
			else if(g||h){
				puts("2");
			}
			else{
				puts("0");
			}
		}
		return 0;
	}
	if(a==2){
		dfs2(1,0);
		c=read();
		while(c--){
			e=read();
			f=read();
			g=read();
			h=read();
			i=read();
			if(e==f){
				puts("1");
				continue;
			}
			if(g&&h){
				cout<<qjl(e,f)<<'\n';
			}
			else if(g||h){
				puts("1");
			}
			else{
				puts("0");
			}
		}
		return 0;
	}
	if(5<=a&&a<=8){
		c=read();
		while(c--){
			e=read();
			f=read();
			g=read();
			h=read();
			i=read();
			if(e==f){
				puts("1");
				continue;
			}
			jg.clear();
			dfs4(e,0);
			for(int v=1;v<=b;++v){
				for(int var=1;var<=b;++var){
					dx[v][var]=0;
				}
			}
			dfs3(e);
			d=1;
			for(int v=1;v<=b;++v){
				if(dx[v][f]){
					++d;
				}
			}
			if(d<=i){
				puts("1");
			}
			else{
				puts("0");
			}
		}
	}
	return 0;
}