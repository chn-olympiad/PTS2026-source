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
int cread(){
	char ch=getchar();
	while(ch<48||ch>57){
		ch=getchar();
	}
	return ch-48;
}
int s[201];
int nx[201];
int xg[201][2];
int gs[201];
int gs2[201];
int xz[201];
bitset<3001>dp[201][251][2];
int sg[201][251][2][3001];
bitset<3001>dy[201][251][2];
queue<int>q;
stack<int>ss;
void sc(const int a,const int b,const int c,const int d){
	if(sg[a][b][c][d]==-1)return;
	int e=sg[a][b][c][d];
	sc(e&255,(e>>8)&255,(e>>16)&1,e>>17);
	cout<<dy[a][b][c][d];
	return;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int a,b,c,d,e,f,g,h,i,j,hh;
	bool k;
	a=read();
	b=read();
	if(a<=20){
		while(b--){
			c=read();
			d=read();
			for(int v=1;v<=c;++v){
				s[v]=cread();
			}
			nx[1]=0;
			for(int v=2;v<=c;++v){
				e=nx[v-1];
				while(e&&s[e+1]!=s[v]){
					e=nx[e];
				}
				if(s[e+1]==s[v]){
					nx[v]=e+1;
				}
				else{
					nx[v]=0;
				}
			}
			for(int v=0;v<=c;++v){
				e=v;
				while(e==c||e&&s[e+1]!=0){
					e=nx[e];
				}
				if(s[e+1]==0)xg[v][0]=e+1;
				else xg[v][0]=0;
				e=v;
				while(e==c||e&&s[e+1]!=1){
					e=nx[e];
				}
				if(s[e+1]==1)xg[v][1]=e+1;
				else xg[v][1]=0;
				e=v;
				xz[v]=0;
				while(e){
					++xz[v];
					e=nx[e];
				}
			}
			for(int v=0;v<=c;++v){
				gs[v]=xz[v]-xz[xg[v][0]];
				if(v==c)--gs[v];
				++gs[v];
				gs2[v]=xz[v];
			}
			--gs2[c];
			dp[0][0][0].set(0);
			sg[0][0][0][0]=-1;
			q.push(0);
			k=0;
			while(!q.empty()){
				i=q.front();
				j=q.front();
				ss.push(i);
				q.pop();
				f=i&255;
				i=i>>8;
				g=i&255;
				i=i>>8;
				hh=i&1;
				i=i>>1;
				h=hh;
				if(!h&&xg[f][0]==c){
					h=1;
				}
				if(g+gs[f]<=250&&i+g+gs[f]+gs2[xg[f][0]]<=d&&!dp[xg[f][0]][g+gs[f]][h][i+g+gs[f]+gs2[xg[f][0]]]){
					dp[xg[f][0]][g+gs[f]][h].set(i+g+gs[f]+gs2[xg[f][0]]);
					sg[xg[f][0]][g+gs[f]][h][i+g+gs[f]+gs2[xg[f][0]]]=j;
					dy[xg[f][0]][g+gs[f]][h][i+g+gs[f]+gs2[xg[f][0]]]=0;
					q.push(xg[f][0]+(g+gs[f])*256+h*65536+(i+g+gs[f]+gs2[xg[f][0]])*131072);
					if(h&&i+g+gs[f]+gs2[xg[f][0]]==d){
						k=1;
						g=g+gs[f];
						i=i+g+gs2[xg[f][0]];
						f=xg[f][0];
						break;
					}
				}
				h=hh;
				if(!h&&xg[f][1]==c){
					h=1;
				}
				if(g<=250&&i+g+gs2[xg[f][1]]<=d&&!dp[xg[f][1]][g][h][i+g+gs2[xg[f][1]]]){
					dp[xg[f][1]][g][h].set(i+g+gs2[xg[f][1]]);
					sg[xg[f][1]][g][h][i+g+gs2[xg[f][1]]]=j;
					dy[xg[f][1]][g][h][i+g+gs2[xg[f][1]]]=1;
					q.push(xg[f][1]+(g)*256+h*65536+(i+g+gs2[xg[f][1]])*131072);
					if(h&&i+g+gs2[xg[f][1]]==d){
						k=1;
						g=g;
						i=i+g+gs2[xg[f][1]];
						f=xg[f][1];
						break;
					}
				}
			}
			if(k){
				sc(f,g,h,i);
				putchar('\n');
			}
			else puts("Impossible");
			while(!q.empty()){
				i=q.front();
				f=i&255;
				i=i>>8;
				g=i&255;
				i=i>>8;
				h=i&1;
				i=i>>1;
				dp[f][g][h].reset(i);
				q.pop();
			}
			while(!ss.empty()){
				i=ss.top();
				f=i&255;
				i=i>>8;
				g=i&255;
				i=i>>8;
				h=i&1;
				i=i>>1;
				dp[f][g][h].reset(i);
				ss.pop();
			}
		}
		return 0;
	}
	return 0;
}