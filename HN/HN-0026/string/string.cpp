#include<bits/stdc++.h>
using namespace std;
bool Mbe;
int cid,T;
int n,k;
string s;

void solve1(){
	bool flag=0;
	string ans;
	for(int m=1;m<=15;m++){
		for(int mask=0;mask<(1<<m);mask++){
			string t;
			for(int i=0;i<m;i++){
				if(mask>>i&1) t+='0';
				else t=t+'1';
			}

			bool ok=0;
			for(int i=0;i+n-1<m;i++){
				string u;
				for(int j=i;j<=i+n-1;j++)
					u+=t[j];
				if(u==s) ok=1;
			}

			if(!ok) continue;

			int cnt=0;
			for(int i=0;i<m;i++){
				string u;
				for(int j=i;j<m;j++){
					u+=t[j];
					if(u<s) cnt++;
				}
			}

			if(cnt==k){
				if(!flag){
					flag=1;
					ans=t;
				}
				else ans=min(ans,t);
			}
		}
	}

	if(!flag){
		cout<<"Impossible"<<endl;
	}
	else{
		cout<<ans<<endl;
	}
}

bool f[2005][55][2005][2];
void print2(int x,int y,int z,int flg){
	if(x==0){
		cout<<endl;
		return ;
	}
	int i=x-1;
	for(int j=0;j<=n;j++){
		for(int l=0;l<=k;l++){
			for(int op=0;op<2;op++){
				if(!f[i][j][l][op]) continue;
				if(y==0&&z==l&&flg==op){
					cout<<1;
					return print2(i,j,l,op);
				}
				int pre=min(j+1,n);
				if(l+min(pre,n-1)<=k){
					if(y==pre&&z==l+min(pre,n-1)&&flg==(op|(pre==n))){
						cout<<0;
						return print2(i,j,l,op);
					}
				}
			}
		}
	}
}
void solve2(){
	memset(f,0,sizeof(f));
	f[0][0][0][0]=1;
	for(int i=0;i<k;i++){
		for(int j=0;j<=n;j++){
			for(int l=0;l<=k;l++){
				for(int op=0;op<2;op++){
					if(!f[i][j][l][op]) continue;
					f[i+1][0][l][op]=1;
					int pre=min(j+1,n);
					if(l+min(pre,n-1)<=k)
						f[i+1][pre][l+min(pre,n-1)][op|(pre==n)]=1;
				}
			}
		}
	}
	for(int i=1;i<=k;i++){
		for(int j=0;j<=n;j++){
			if(f[i][j][k][1]){
				print2(i,j,k,1);
				return ;
			}
		}
	}
	cout<<"Impossible"<<endl;
}

void print3(int x,int y,int z,int flg){
	if(x==0){
		cout<<endl;
		return ;
	}
	int i=x-1;
	for(int j=0;j<=n;j++){
		for(int l=0;l<=k;l++){
			for(int op=0;op<2;op++){
				if(!f[i][j][l][op]) continue;
				if(l+i+1<=k){
					if(y==0&&z==l+i+1&&flg==op){
						cout<<0;
						return print3(i,j,l,op);
					}
				}
				int pre=min(j+1,n);
				if(pre==n){
					if(l+n-1<=k){
						if(y==pre&&z==l+n-1&&flg==1){
							cout<<1;
							return print3(i,j,l,op);
						}
					}
				}
				else{
					if(l+i+1<=k){
						if(y==pre&&z==l+i+1&&flg==op){
							cout<<1;
							return print3(i,j,l,op);
						}
					}
				}
			}
		}
	}
}
void solve3(){
	memset(f,0,sizeof(f));
	f[0][0][0][0]=1;
	for(int i=0;i<k;i++){
		for(int j=0;j<=n;j++){
			for(int l=0;l<=k;l++){
				for(int op=0;op<2;op++){
					if(!f[i][j][l][op]) continue;
					if(l+i+1<=k)
						f[i+1][0][l+i+1][op]=1;
					int pre=min(j+1,n);
					if(pre==n){
						if(l+n-1<=k)
							f[i+1][pre][l+n-1][1]=1;
					}
					else{
						if(l+i+1<=k)
							f[i+1][pre][l+i+1][op]=1;
					}
				}
			}
		}
	}
	for(int i=1;i<=k;i++){
		for(int j=0;j<=n;j++){
			if(f[i][j][k][1]){
				print3(i,j,k,1);
				return ;
			}
		}
	}
	cout<<"Impossible"<<endl;
}

const int N=2005;
int P,Q;
struct node{
	int x,y,z,flg;
	node(int a=0,int b=0,int c=0,int d=0){
		x=a,y=b,z=c,flg=d;
	}
};
node ins(node pre,int v){
	if(v==0) pre.x++;
	else{
		if(pre.x){
			pre.x=0;
			pre.y=1;
		}
		else pre.y++;
	}
	if(pre.x<=P){
		if(pre.y>Q) pre.y=Q;
	}
	else{
		pre.x=P+1;
		pre.y=0;
	}
	return pre;
}
vector<node> dp[N];
bool vis[55][55][2005][2];

void print4(int i,node x){
	if(i==0){
		cout<<endl;
		return ;
	}
	i--;
	for(auto pre:dp[i]){
		for(int j=0;j<2;j++){
			node now=ins(pre,j);
			if(now.x<P){
				now.z+=now.x;
			}
			else if(now.x==P){
				if(now.y<Q) now.z+=i+1;
				else{
					now.z+=n-1;
					now.flg=1;
				}
			}
			else now.z+=i+1;

			if(now.x==x.x&&now.y==x.y&&now.z==x.z&&now.flg==x.flg){
				cout<<j;
				return print4(i,pre);
			}
		}
	}
}
void solve4(){
	P=0,Q=0;
	for(int i=0;i<n;i++){
		if(s[i]=='0') P++;
		else Q++;
	}
	dp[0].clear();
	dp[0].push_back(node(0,0,0,0));
	for(int i=0;i<=k;i++){
		for(auto x:dp[i])
			vis[x.x][x.y][x.z][x.flg]=0;
		dp[i+1].clear();
		
		for(auto x:dp[i]){
			if(x.z==k&&x.flg==1){
				print4(i,x);
				return ;
			}
		}
		
		for(auto pre:dp[i]){
			for(int j=0;j<2;j++){
				node now=ins(pre,j);
				if(now.x<P){
					now.z+=now.x;
				}
				else if(now.x==P){
					if(now.y<Q) now.z+=i+1;
					else{
						now.z+=n-1;
						now.flg=1;
					}
				}
				else now.z+=i+1;

				if(now.z<=k&&!vis[now.x][now.y][now.z][now.flg]){
					dp[i+1].push_back(now);
					vis[now.x][now.y][now.z][now.flg]=1;
				}
			}
		}
	}
	cout<<"Impossible"<<endl;
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>cid>>T;
	while(T--){
		cin>>n>>k;
		cin>>s;
		
		if(cid<=3){
			solve1();
		}
		else if(cid<=6){
			solve2();
		}
		else if(cid<=9){
			solve3();
		}
		else{
			solve4();
		}
	}
	return 0;
}