#include<bits/stdc++.h>
#define F(i,x,y) for (int i=(x);i<=(y);i++)
#define R(i,x,y) for (int i=(x);i>=(y);i--)
using namespace std;

const int K=2001;
int n,k;
bitset<K> dp[2100][2600];
int tr[2600][2],cnt,cnt2,dep[2600],tag[2600],val[2600];
int s[55];
int walk (int t[55],int len) {
	int cur=1;
	F(i,1,len) {
		if (cur>cnt) return cur;
		cur=tr[cur][t[i]];
	}
	return cur;
}
int t0[55],t1[55],nxt[2600][2];
void dfs (int x,int l,int t) {
	tag[x]=t;
	if (1<l&&l<=n&&tag[x]!=2) ++val[x];
	nxt[x][0]=walk (t0,l);
	nxt[x][1]=walk (t1,l);
//	cout<<x<<": ";
//	F(i,2,l) cout<<t0[i];
//	cout<<"T"<<tag[x]<<":"<<val[x];
//	cout<<"\n";
	if (tr[x][0]) {
		t0[l+1]=t1[l+1]=0;
		val[tr[x][0]]=val[x];
		if (t) dfs (tr[x][0],l+1,t);
		else if (s[l]) dfs (tr[x][0],l+1,1);
		else dfs (tr[x][0],l+1,0);
	}
	if (tr[x][1]) {
		val[tr[x][1]]=val[x];
		t0[l+1]=t1[l+1]=1;
		if (t) dfs (tr[x][1],l+1,t);
		else if (s[l]) dfs (tr[x][1],l+1,0);
		else dfs (tr[x][1],l+1,2);
	}
}
void solve () {
	cin>>n>>k;
	char ch;
	F(i,1,n) {
		cin>>ch;
		s[i]=ch-48;
	}
	cnt=1;
	F(l,1,n) {
		int cur=1;
		F(r,l,n) {
			if (!tr[cur][s[r]]) {
				tr[cur][s[r]]=++cnt;
				dep[cnt]=dep[cur]+1;
			}
			cur=tr[cur][s[r]];
		}
	}
	cnt2=cnt;
	F(i,1,cnt) {
		if (!tr[i][0]) {
			tr[i][0]=++cnt2;
			dep[cnt2]=dep[i]+1;
		}
		if (!tr[i][1]) {
			tr[i][1]=++cnt2;
			dep[cnt2]=dep[i]+1;
		}
	}
	t0[1]=0; t1[1]=1;
	dfs (1,1,0);
	dp[0][1][0]=1;
	int a1=-1,b1=0,c1=0;
	F(i,1,n+k) {
		F(j,1,cnt2) { 
			int s0=nxt[j][0],s1=nxt[j][1];
			if (tag[s0]==1) dp[i][s0]|=dp[i-1][j]<<i;
			else if (val[s0]) dp[i][s0]|=(dp[i-1][j]<<val[s0]);
			else dp[i][s0]|=dp[i-1][j];
			if (tag[s1]==1) dp[i][s1]|=dp[i-1][j]<<i;
			else if (val[s1]) dp[i][s1]|=(dp[i-1][j]<<val[s1]);
			else dp[i][s1]|=dp[i-1][j];
		}
		F(j,1,cnt2) {
			if (dp[i][j][k]) {
				a1=i;
				b1=j;
				c1=k;
				break;
			}
		}
		if (a1!=-1) break; 
	}
	if (a1==-1) {
		cout<<"Impossible\n";
		return;
	}
// 	cout<<"ENDING POSITION "<<a1<<" "<<b1<<" "<<c1<<"\n";
	R(i,a1-1,0) {
		F(j,1,cnt2) {
			int s0=nxt[j][0];
			if (tag[s0]==1) {
				if (s0==b1&&c1-i-1>=0&&dp[i][j][c1-i-1]) {
					b1=j;
					c1-=i+1;
					cout<<0;
					break;
				}
			}
			else {
				if (s0==b1&&c1-val[s0]>=0&&dp[i][j][c1-val[s0]]) {
					b1=j;
					c1-=val[s0];
					cout<<0;
					break;
				}
			} 
			int s1=nxt[j][1];
			if (tag[s1]==1) {
				if (s1==b1&&c1-i-1>=0&&dp[i][j][c1-i-1]) {
					b1=j;
					c1-=i+1;
					cout<<1;
					break;
				}
			}
			else {
				if (s1==b1&&c1-val[s1]>=0&&dp[i][j][c1-val[s1]]) {
					b1=j;
					c1-=val[s1];
					cout<<1;
					break;
				}
			} 
		}
	}
	cout<<"\n";
}
void cleanup () {
	F(i,1,cnt2) {
		tr[i][0]=tr[i][1]=dep[i]=tag[i]=val[i]=0;
	}
	F(i,0,n+k) {
		F(j,1,cnt2) dp[i][j]=0;
	}	
	cnt2=0;
	cnt=1;
}
int main () {
	freopen ("string.in","r",stdin);
	freopen ("string.out","w",stdout);
	int testid,testcases;
	cin>>testid>>testcases;
	while (testcases--) {
		solve ();
		cleanup ();
	}
	return 0;
}