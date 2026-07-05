#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <queue>
#include <vector>
#define us unsigned short
using namespace std;
int read(){
	int x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
	return x*f;
}
const int N = 3005;
int n,k,c,T;
char s[N];
int ed[N],vl[N];
struct trie{
	int ch[N][2],tot;
	int fa[N];
	queue<int>q;
	void build(){
		for(int i=0;i<2;i++){
			if(ch[0][i]){
				q.push(ch[0][i]);
			}
		}
		while(!q.empty()){
			int u = q.front();
//			cout<<"U:"<<u<<" "<<ch[u][0]<<" "<<ch[u][1]<<"\n";
			q.pop();
			for(int i=0;i<2;i++){
				if(ch[u][i]){
					fa[ch[u][i]] = ch[fa[u]][i];
					q.push(ch[u][i]);
				}else{
					ch[u][i] = ch[fa[u]][i];
				}
			}
//			if(u==1&&ch[u][0]==1){
////				cout<<"Q:"<<q.size()<<"\n";
//				while(1);
//			}
		}
	}
}R;
vector<int>f[205][N][2];//钦定匹配到了 i 个位置，此时 k' = j 前缀合法状态为 l 0/1 表示是否完全匹配了一次
struct cc{
	unsigned short i,j,l,op,q;
};
vector<cc>g[205][N][2];
void prt(int i,int j,int op,int l){
	if(!i&&!j&&!op&&!l){
		return;
	}
	cc now = g[i][j][op][l];
	prt(now.i,now.j,now.op,now.l);
	if(now.q>3){
		now.q-=3;
		while(now.q--){
			cout<<0;
		}
		return;
	}
	cout<<now.q;
}
int tim[N];
bool chk(int l,int r){
	if(l==1&&r==n){
		return false;
	}
	int sz = r-l+1;
	for(int i=1;i<=sz;i++){
		if(s[l+i-1]<s[i]){
			return true;
		}
		if(s[l+i-1]>s[i]){
			return false;
		}
	}
	return true;
}
struct bb{
	int i,op,w;
	bool operator<(const bb&u)const{
		return w>u.w;
	}
};
priority_queue<bb>Q;
bool vis[N][2];
int fans[N],len,sta[N];
bool flg = 0;
int qry(int l,int m){
	int ans = 0;
	for(int r=l;r<=m;r++){
		int p = r-l+1;
		if(p>n){
			break;
		}
		if(s[p]-'0'>sta[r]){
			ans = m-l+1;
			break;
		}
		if(s[p]-'0'<sta[r]){
			break;
		}
		ans+=p!=n;
		flg|=p==n;
	}
	return ans;
}
void upd(int tp){
	int res = 0;
	flg = 0;
	for(int i=1;i<=tp;i++){
		res+=qry(i,tp);
	}
	if(flg&&res==k&&(len==-1||len>tp)){
		for(int i=1;i<=tp;i++){
			fans[i] = sta[i];
		}
		len = tp;
	}
}
void chk(int cs){
	if(cs>15){
		return;
	}
	sta[cs] = 0;
	upd(cs);
	chk(cs+1);
	sta[cs] = 1;
	upd(cs);
	chk(cs+1);
}
void init2(){
	len = -1;
	chk(1);
	if(len==-1){
		cout<<"Impossible\n";
	}else{
		for(int i=1;i<=len;i++){
			cout<<fans[i];
		}
		cout<<"\n";
	}
}
void init(){
	n = read();k = read();
	scanf("%s",s+1);
	if(c<=3){
		init2();
		return;
	} 
	for(int i=0;i<=R.tot;i++){
		R.ch[i][0] = R.ch[i][1] = R.fa[i] = 0;
	}
//	cout<<"???????\n";
	R.tot = 0;
	int p = 0;
	for(int i=1;i<=n;i++){
		int x = s[i]-'0';
		if(!R.ch[p][x]){
			R.ch[p][x] = ++R.tot;
		}
		p = R.ch[p][x];
		ed[i] = p;vl[p] = i;
	}
//	for(int i=1;i<=n;i++){
//		tim[i] = 0;
//		for(int j=1;j<=i;j++){
//			tim[i]+=chk(j,i);
//		}
//	}
	R.build();
//	cout<<"AAAAA\n";
	int inf = 1e9;
	for(int j=0;j<=k;j++){
		for(int i=0;i<=n;i++){
//			cout<<"I:"<<i<<" "<<vl[i]<<"\n";
			int sz = i==0?(k+2):(k/vl[i]+2);
			for(int l=0;l<sz;l++){
				f[i][j][0][l] = f[i][j][1][l] = inf;
			}
			
		}
	}
//	cout<<"??????\n";
	f[0][0][0][0] = 0;
	s[n+1] = s[1];
	for(int j=0;j<k;j++){
		for(int l=0;l<=k+1;l++){
			for(int pp=0;pp<=n;pp++){
				int i = ed[pp]; 
				int lim = (vl[i]==0)?(k+2):(k/vl[i]+2);
				lim--;
				if(l>lim){
					break;
				}
				for(int op=0;op<2;op++){
					vis[i][op] = 0;
					if(f[i][j][op][l]<inf){
						Q.push((bb){i,op,f[i][j][op][l]});
					}
				}
				while(!Q.empty()){
					int i = Q.top().i,op = Q.top().op;
					Q.pop();
					if(vis[i][op]){
						continue;
					}
					vis[i][op] = 1;
					for(int q=0;q<2;q++){
						int nxt = R.ch[i][q];
						int del = l;
						
						int L = l;
						if(vl[nxt]<=vl[i]&&vl[nxt]!=n){
							if(q==0){
								del+=vl[i]+1-(vl[i]==n);
								L+=vl[i]+1-(vl[i]==n);
							}else{
								del+=vl[nxt]-(vl[nxt]==n);
//									L+=tim[vl[i]];
//									del+=tim[vl[i]];
							}
						}else{
							del+=vl[nxt]-(vl[nxt]==n);
						}
						int J = del+j;
						int Op = op|(vl[nxt]==n);
						int w = f[i][j][op][l]+1;
						int Sz = (nxt==0)?(k+2):(k/vl[nxt]+2);
						L = min(L,k+1);
						
						if(s[1]=='1'&&q==0&&i!=0&&!nxt){
							for(int ll=1;ll<=k&&l*ll<=k;ll++){
								L = l+(vl[i])-(vl[i]==n)+ll;
								J = j+l*ll+ll*(ll+1)/2;
								L = min(L,k+1);
								int W = f[i][j][op][l]+ll;
								if(J<=k&&L<Sz&&f[nxt][J][Op][L]>W){
									f[nxt][J][Op][L] = W;
									g[nxt][J][Op][L] = (cc){(us)i,(us)j,(us)l,(us)op,(us)(3+ll)};
								}
							}
						}else{
							if(J==j&&L==l){
								if(w<f[nxt][J][Op][L]){
									f[nxt][J][Op][L] = w;
									g[nxt][J][Op][L] = (cc){(us)i,(us)j,(us)l,(us)op,(us)q};
									Q.push((bb){nxt,Op,w});
								}
								
							}else if(J<=k&&L<Sz&&w<f[nxt][J][Op][L]){
								f[nxt][J][Op][L] = w;
								g[nxt][J][Op][L] = (cc){(us)i,(us)j,(us)l,(us)op,(us)q};
							}
						}
//						if(i==1&&j==0&&l==0&&q==0){
//							cout<<"N:"<<nxt<<" "<<J<<" "<<Op<<" "<<L<<" "<<w<<" "<<del<<" "<<vl[i]<<"\n";
//						}
						
					}
				}
			}
		}
	}
	int ans = inf;
	for(int i=0;i<=n;i++){
		int sz = i==0?(k+2):(k/vl[i]+2);
		for(int l=0;l<sz;l++){
			ans = min(ans,f[i][k][1][l]);
		}
	}
//	cout<<"F:"<<f[0][3][0][3]<<"\n";
//	prt(0,3,0,3);
//	cout<<"\n";
	if(ans==inf){
		cout<<"Impossible\n";
	}else{
		for(int i=0;i<=n;i++){
			int sz = i==0?(k+2):(k/vl[i]+2);
			for(int l=0;l<sz;l++){
				if(f[i][k][1][l]==ans){
//					cout<<"I:"<<i<<" "<<l<<"\n"; 
					prt(i,k,1,l);
					cout<<'\n';
					return;
				}
//				ans = min(ans,f[i][k][1][l]);
			}
		}
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	c = read();T = read();
	n = 200;k=3000;
	if(c<=15){
		n = 50;
	}else if(c<=18){
		n = 150;
	}
	if(c<=12){
		k = 2000;
	}else if(c<=15){
		k = 500;
	}else if(c<=18){
		k = 2000;
	}
	if(!c){
		k = 3000;n = 200;
	}
	for(int j=0;j<=k;j++){
		for(int i=0;i<=n;i++){
			int sz = i==0?(k+2):(k/i+2);
			f[i][j][0].resize(sz+1);
			f[i][j][1].resize(sz+1);
			g[i][j][0].resize(sz+1);
			g[i][j][1].resize(sz+1);
		}
	}
	while(T--){
		init();
	}
	return 0;
}

